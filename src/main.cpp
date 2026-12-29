#include <Arduino.h>
#include <ctime>

#include "led_driver.h"
#include "schedule.h"
#include "solar.h"
#include "wifi_ota.h"

namespace {

constexpr uint32_t kControlTickMs = 100;
constexpr float kFallbackBrightness = 70.0f;
constexpr float kFallbackKelvin = 3800.0f;

AppConfig gConfig;
ControllerContext gContext;

int gCachedYday = -1;
uint32_t gCachedConfigVersion = 0;
SolarTimes gTodaySolar = {450, 950};
uint32_t gLastControlMs = 0;

}  // namespace

void setup() {
  Serial.begin(115200);
  delay(200);

  ledDriverBegin();
  initStorageAndLoadConfig(gConfig);

  gContext.config = &gConfig;
  gContext.manualMode = false;
  gContext.manualBrightness = 50.0f;
  gContext.manualKelvin = 4500.0f;
  gContext.configVersion = 1;

  wifiOtaBegin(gContext);
}

void loop() {
  wifiOtaHandle();

  const uint32_t nowMs = millis();
  if (nowMs - gLastControlMs >= kControlTickMs) {
    gLastControlMs = nowMs;

    if (gContext.manualMode) {
      ledDriverSetTarget(gContext.manualBrightness, gContext.manualKelvin,
                         gConfig.warmK, gConfig.coolK, gConfig.maxPowerPct, true);
    } else {
      struct tm nowTm = {};
      if (getCurrentLocalTime(nowTm)) {
        if (nowTm.tm_yday != gCachedYday || gContext.configVersion != gCachedConfigVersion) {
          const int year = nowTm.tm_year + 1900;
          const int month = nowTm.tm_mon + 1;
          const int day = nowTm.tm_mday;
          const int utcOffset = getUtcOffsetMinutesForDate(year, month, day);
          gTodaySolar = calculateSolarTimes(year, month, day, gConfig.lat, gConfig.lon, utcOffset);
          gCachedYday = nowTm.tm_yday;
          gCachedConfigVersion = gContext.configVersion;
        }

        const float minuteOfDay = static_cast<float>(nowTm.tm_hour * 60 + nowTm.tm_min) +
                                  static_cast<float>(nowTm.tm_sec) / 60.0f;
        const LightTarget target = evaluateSchedule(gConfig, minuteOfDay, gTodaySolar);
        ledDriverSetTarget(target.brightness, target.kelvin,
                           gConfig.warmK, gConfig.coolK, gConfig.maxPowerPct, false);
      } else {
        ledDriverSetTarget(kFallbackBrightness, kFallbackKelvin,
                           gConfig.warmK, gConfig.coolK, gConfig.maxPowerPct, false);
      }
    }
  }

  ledDriverUpdate();
}
