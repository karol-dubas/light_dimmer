#include "led_driver.h"

#include <Arduino.h>
#include <cmath>

namespace {

constexpr int kWarmPwmPin = 23;       // D23
constexpr int kCoolPwmPin = 22;       // D22
constexpr int kWarmChannel = 0;
constexpr int kCoolChannel = 1;
constexpr int kPwmFreqHz = 20000;     // Ultrasonic, flicker-free
constexpr int kPwmResolutionBits = 11;
constexpr int kMaxDuty = (1 << kPwmResolutionBits) - 1;  // 2047
constexpr float kGamma = 2.2f;

constexpr uint32_t kUpdateIntervalMs = 15;
constexpr float kScheduleRampMs = 1200.0f;

float curBrightness = 0.0f;
float curKelvin = 4000.0f;
float targetBrightness = 0.0f;
float targetKelvin = 4000.0f;
uint16_t activeWarmK = 2700;
uint16_t activeCoolK = 6000;
uint8_t activeMaxPowerPct = 100;

uint16_t lastWarmDuty = 0;
uint16_t lastCoolDuty = 0;
uint32_t lastUpdateMs = 0;

float clampF(float v, float lo, float hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

void applyPwmOutput() {
  const float b = clampF(curBrightness / 100.0f, 0.0f, 1.0f);
  const float kSpan = static_cast<float>(activeCoolK > activeWarmK ? activeCoolK - activeWarmK : 1);
  const float t = clampF((curKelvin - static_cast<float>(activeWarmK)) / kSpan, 0.0f, 1.0f);

  const float maxPower = clampF(static_cast<float>(activeMaxPowerPct) / 100.0f, 0.1f, 1.0f);
  const float linearPower = (b <= 0.0f) ? 0.0f : std::pow(b, kGamma) * maxPower;

  const float warmPower = linearPower * (1.0f - t);
  const float coolPower = linearPower * t;

  int warmDuty = static_cast<int>(std::lround(warmPower * kMaxDuty));
  int coolDuty = static_cast<int>(std::lround(coolPower * kMaxDuty));

  // Keep a minimal 1-step pulse when brightness > 0 and channel share is non-zero
  if (b > 0.0f) {
    if (warmPower > 0.0001f && warmDuty == 0) warmDuty = 1;
    if (coolPower > 0.0001f && coolDuty == 0) coolDuty = 1;
  }

  warmDuty = static_cast<int>(clampF(static_cast<float>(warmDuty), 0.0f, static_cast<float>(kMaxDuty)));
  coolDuty = static_cast<int>(clampF(static_cast<float>(coolDuty), 0.0f, static_cast<float>(kMaxDuty)));

  lastWarmDuty = static_cast<uint16_t>(warmDuty);
  lastCoolDuty = static_cast<uint16_t>(coolDuty);

  ledcWrite(kWarmChannel, lastWarmDuty);
  ledcWrite(kCoolChannel, lastCoolDuty);
}

}  // namespace

void ledDriverBegin() {
  double warmFreq = ledcSetup(kWarmChannel, kPwmFreqHz, kPwmResolutionBits);
  double coolFreq = ledcSetup(kCoolChannel, kPwmFreqHz, kPwmResolutionBits);
  ledcAttachPin(kWarmPwmPin, kWarmChannel);
  ledcAttachPin(kCoolPwmPin, kCoolChannel);
  applyPwmOutput();

  Serial.printf("LED driver ready: Warm GPIO%d (%.0f Hz, %d-bit), Cool GPIO%d (%.0f Hz, %d-bit)\n",
                kWarmPwmPin, warmFreq, kPwmResolutionBits,
                kCoolPwmPin, coolFreq, kPwmResolutionBits);
}

void ledDriverSetTarget(float brightnessPct, float kelvin,
                        uint16_t warmK, uint16_t coolK,
                        uint8_t maxPowerPct, bool immediate) {
  activeWarmK = warmK;
  activeCoolK = coolK > warmK ? coolK : static_cast<uint16_t>(warmK + 100);
  activeMaxPowerPct = maxPowerPct < 10 ? 10 : (maxPowerPct > 100 ? 100 : maxPowerPct);

  targetBrightness = clampF(brightnessPct, 0.0f, 100.0f);
  targetKelvin = clampF(kelvin, static_cast<float>(activeWarmK), static_cast<float>(activeCoolK));

  if (immediate) {
    curBrightness = targetBrightness;
    curKelvin = targetKelvin;
    applyPwmOutput();
    lastUpdateMs = millis();
  }
}

void ledDriverUpdate() {
  const uint32_t now = millis();
  const uint32_t dtMs = now - lastUpdateMs;
  if (dtMs < kUpdateIntervalMs) {
    return;
  }
  lastUpdateMs = now;

  const float bDiff = targetBrightness - curBrightness;
  const float kDiff = targetKelvin - curKelvin;
  if (std::fabs(bDiff) < 0.05f && std::fabs(kDiff) < 1.0f) {
    if (curBrightness != targetBrightness || curKelvin != targetKelvin) {
      curBrightness = targetBrightness;
      curKelvin = targetKelvin;
      applyPwmOutput();
    }
    return;
  }

  const float alpha = clampF(static_cast<float>(dtMs) / (kScheduleRampMs * 0.25f), 0.05f, 1.0f);
  curBrightness += bDiff * alpha;
  curKelvin += kDiff * alpha;
  applyPwmOutput();
}

LedState ledDriverGetState() {
  return LedState{
      curBrightness,
      curKelvin,
      lastWarmDuty,
      lastCoolDuty,
      (static_cast<float>(lastWarmDuty) / static_cast<float>(kMaxDuty)) * 100.0f,
      (static_cast<float>(lastCoolDuty) / static_cast<float>(kMaxDuty)) * 100.0f,
  };
}
