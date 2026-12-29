#pragma once

#include <ArduinoJson.h>
#include <cstdint>

#include "solar.h"

enum AnchorType : uint8_t {
  kAnchorFixed = 0,
  kAnchorSunrise = 1,
  kAnchorSunset = 2,
};

struct SchedulePoint {
  AnchorType anchor;
  int16_t offsetMin;   // 0..1439 for fixed time; -360..360 for sunrise/sunset
  uint8_t brightness;  // 0..100 %
  uint16_t kelvin;     // warmK..coolK
};

constexpr uint8_t kMaxSchedulePoints = 16;
constexpr const char* kConfigPath = "/config.json";

struct AppConfig {
  double lat = 50.0647;  // Krakow default
  double lon = 19.9450;
  char tz[64] = "CET-1CEST,M3.5.0,M10.5.0/3";
  uint16_t warmK = 2700;
  uint16_t coolK = 6000;
  uint8_t minBrightness = 60;
  uint8_t maxBrightness = 100;
  uint8_t maxPowerPct = 100;
  uint8_t pointCount = 0;
  SchedulePoint points[kMaxSchedulePoints];
};

struct LightTarget {
  float brightness;  // 0..100 %
  float kelvin;      // warmK..coolK
};

void loadDefaultConfig(AppConfig& cfg);
void sanitizeConfig(AppConfig& cfg);
bool initStorageAndLoadConfig(AppConfig& cfg);
bool saveConfigToStorage(const AppConfig& cfg);

void configToJson(const AppConfig& cfg, JsonDocument& doc);
bool jsonToConfig(const JsonDocument& doc, AppConfig& cfg);

int resolvePointMinute(const SchedulePoint& pt, const SolarTimes& solar);
LightTarget evaluateSchedule(const AppConfig& cfg, float minuteOfDay, const SolarTimes& solar);
