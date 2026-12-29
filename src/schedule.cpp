#include "schedule.h"

#include <Arduino.h>
#include <LittleFS.h>
#include <cstring>

namespace {

template <typename T>
T clampVal(T value, T minVal, T maxVal) {
  if (value < minVal) return minVal;
  if (value > maxVal) return maxVal;
  return value;
}

const char* anchorToString(AnchorType anchor) {
  switch (anchor) {
    case kAnchorSunrise:
      return "sunrise";
    case kAnchorSunset:
      return "sunset";
    case kAnchorFixed:
    default:
      return "fixed";
  }
}

AnchorType stringToAnchor(const char* str) {
  if (str == nullptr) return kAnchorFixed;
  if (std::strcmp(str, "sunrise") == 0) return kAnchorSunrise;
  if (std::strcmp(str, "sunset") == 0) return kAnchorSunset;
  return kAnchorFixed;
}

struct ResolvedPoint {
  int minute;
  int brightness;
  int kelvin;
};

}  // namespace

void loadDefaultConfig(AppConfig& cfg) {
  cfg.lat = 50.0647;
  cfg.lon = 19.9450;
  std::strncpy(cfg.tz, "CET-1CEST,M3.5.0,M10.5.0/3", sizeof(cfg.tz) - 1);
  cfg.tz[sizeof(cfg.tz) - 1] = '\0';
  cfg.warmK = 2700;
  cfg.coolK = 6000;
  cfg.minBrightness = 60;
  cfg.maxBrightness = 100;
  cfg.maxPowerPct = 100;

  cfg.pointCount = 6;
  cfg.points[0] = {kAnchorFixed, 0, 60, 2700};       // 00:00
  cfg.points[1] = {kAnchorSunrise, -60, 60, 2700};   // sunrise - 60 min
  cfg.points[2] = {kAnchorSunrise, 0, 100, 4500};    // sunrise
  cfg.points[3] = {kAnchorSunset, -15, 100, 4500};   // sunset - 15 min
  cfg.points[4] = {kAnchorFixed, 1260, 87, 2700};    // 21:00
  cfg.points[5] = {kAnchorFixed, 1320, 73, 2700};    // 22:00
}

void sanitizeConfig(AppConfig& cfg) {
  cfg.lat = clampVal(cfg.lat, -89.0, 89.0);
  cfg.lon = clampVal(cfg.lon, -180.0, 180.0);
  cfg.tz[sizeof(cfg.tz) - 1] = '\0';
  if (cfg.tz[0] == '\0') {
    std::strncpy(cfg.tz, "CET-1CEST,M3.5.0,M10.5.0/3", sizeof(cfg.tz) - 1);
  }

  cfg.warmK = clampVal<uint16_t>(cfg.warmK, 1800, 5000);
  cfg.coolK = clampVal<uint16_t>(cfg.coolK, static_cast<uint16_t>(cfg.warmK + 200), 9000);
  cfg.minBrightness = clampVal<uint8_t>(cfg.minBrightness, 0, 99);
  cfg.maxBrightness = clampVal<uint8_t>(cfg.maxBrightness, static_cast<uint8_t>(cfg.minBrightness + 1), 100);
  cfg.maxPowerPct = clampVal<uint8_t>(cfg.maxPowerPct, 10, 100);

  if (cfg.pointCount > kMaxSchedulePoints) {
    cfg.pointCount = kMaxSchedulePoints;
  }

  if (cfg.pointCount == 0) {
    cfg.pointCount = 1;
    cfg.points[0] = {kAnchorFixed, 720, clampVal<uint8_t>(70, cfg.minBrightness, cfg.maxBrightness),
                     static_cast<uint16_t>((cfg.warmK + cfg.coolK) / 2)};
  }

  for (uint8_t i = 0; i < cfg.pointCount; i++) {
    SchedulePoint& pt = cfg.points[i];
    if (pt.anchor != kAnchorFixed && pt.anchor != kAnchorSunrise && pt.anchor != kAnchorSunset) {
      pt.anchor = kAnchorFixed;
    }
    if (pt.anchor == kAnchorFixed) {
      pt.offsetMin = clampVal<int16_t>(pt.offsetMin, 0, 1439);
    } else {
      pt.offsetMin = clampVal<int16_t>(pt.offsetMin, -360, 360);
    }
    pt.brightness = clampVal<uint8_t>(pt.brightness, cfg.minBrightness, cfg.maxBrightness);
    pt.kelvin = clampVal<uint16_t>(pt.kelvin, cfg.warmK, cfg.coolK);
  }
}

void configToJson(const AppConfig& cfg, JsonDocument& doc) {
  doc.clear();
  doc["lat"] = cfg.lat;
  doc["lon"] = cfg.lon;
  doc["tz"] = cfg.tz;
  doc["warmK"] = cfg.warmK;
  doc["coolK"] = cfg.coolK;
  doc["minBrightness"] = cfg.minBrightness;
  doc["maxBrightness"] = cfg.maxBrightness;
  doc["maxPowerPct"] = cfg.maxPowerPct;

  JsonArray arr = doc["points"].to<JsonArray>();
  for (uint8_t i = 0; i < cfg.pointCount; i++) {
    const SchedulePoint& pt = cfg.points[i];
    JsonObject obj = arr.add<JsonObject>();
    obj["anchor"] = anchorToString(pt.anchor);
    obj["offsetMin"] = pt.offsetMin;
    obj["brightness"] = pt.brightness;
    obj["kelvin"] = pt.kelvin;
  }
}

bool jsonToConfig(const JsonDocument& doc, AppConfig& cfg) {
  if (!doc.is<JsonObjectConst>()) {
    return false;
  }

  if (doc["lat"].is<double>() || doc["lat"].is<int>()) {
    cfg.lat = doc["lat"].as<double>();
  }
  if (doc["lon"].is<double>() || doc["lon"].is<int>()) {
    cfg.lon = doc["lon"].as<double>();
  }
  if (doc["tz"].is<const char*>()) {
    const char* tzStr = doc["tz"].as<const char*>();
    if (tzStr != nullptr && tzStr[0] != '\0') {
      std::strncpy(cfg.tz, tzStr, sizeof(cfg.tz) - 1);
      cfg.tz[sizeof(cfg.tz) - 1] = '\0';
    }
  }
  if (doc["warmK"].is<int>()) {
    cfg.warmK = static_cast<uint16_t>(clampVal<int>(doc["warmK"].as<int>(), 1800, 5000));
  }
  if (doc["coolK"].is<int>()) {
    cfg.coolK = static_cast<uint16_t>(clampVal<int>(doc["coolK"].as<int>(), 2000, 9000));
  }
  if (doc["minBrightness"].is<int>()) {
    cfg.minBrightness = static_cast<uint8_t>(clampVal<int>(doc["minBrightness"].as<int>(), 0, 99));
  }
  if (doc["maxBrightness"].is<int>()) {
    cfg.maxBrightness = static_cast<uint8_t>(clampVal<int>(doc["maxBrightness"].as<int>(), 1, 100));
  }
  if (doc["maxPowerPct"].is<int>()) {
    cfg.maxPowerPct = static_cast<uint8_t>(clampVal<int>(doc["maxPowerPct"].as<int>(), 10, 100));
  }

  if (doc["points"].is<JsonArrayConst>()) {
    JsonArrayConst arr = doc["points"].as<JsonArrayConst>();
    uint8_t count = 0;
    for (JsonObjectConst obj : arr) {
      if (count >= kMaxSchedulePoints) break;
      SchedulePoint& pt = cfg.points[count];
      pt.anchor = stringToAnchor(obj["anchor"] | "fixed");
      pt.offsetMin = static_cast<int16_t>(obj["offsetMin"] | 0);
      pt.brightness = static_cast<uint8_t>(clampVal<int>(obj["brightness"] | 50, 0, 100));
      pt.kelvin = static_cast<uint16_t>(clampVal<int>(obj["kelvin"] | 4000, 1800, 9000));
      count++;
    }
    cfg.pointCount = count;
  }

  sanitizeConfig(cfg);
  return true;
}

bool saveConfigToStorage(const AppConfig& cfg) {
  File file = LittleFS.open(kConfigPath, "w");
  if (!file) {
    Serial.println("LittleFS: failed to open config.json for writing");
    return false;
  }

  JsonDocument doc;
  configToJson(cfg, doc);
  size_t written = serializeJson(doc, file);
  file.close();

  if (written == 0) {
    Serial.println("LittleFS: failed to serialize config.json");
    return false;
  }
  Serial.printf("LittleFS: saved config.json (%u bytes)\n", static_cast<unsigned>(written));
  return true;
}

bool initStorageAndLoadConfig(AppConfig& cfg) {
  loadDefaultConfig(cfg);

  if (!LittleFS.begin(true)) {
    Serial.println("LittleFS: mount failed, using default config in RAM");
    return false;
  }

  if (!LittleFS.exists(kConfigPath)) {
    Serial.println("LittleFS: config.json missing, saving defaults");
    saveConfigToStorage(cfg);
    return true;
  }

  File file = LittleFS.open(kConfigPath, "r");
  if (!file) {
    Serial.println("LittleFS: failed to read config.json, using defaults");
    return false;
  }

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, file);
  file.close();

  if (err) {
    Serial.printf("LittleFS: JSON parse error (%s), restoring defaults\n", err.c_str());
    loadDefaultConfig(cfg);
    saveConfigToStorage(cfg);
    return false;
  }

  AppConfig loaded;
  loadDefaultConfig(loaded);
  if (!jsonToConfig(doc, loaded)) {
    Serial.println("LittleFS: invalid config structure, restoring defaults");
    loadDefaultConfig(cfg);
    saveConfigToStorage(cfg);
    return false;
  }

  cfg = loaded;
  Serial.printf("LittleFS: loaded config.json (%u points)\n", cfg.pointCount);
  return true;
}

int resolvePointMinute(const SchedulePoint& pt, const SolarTimes& solar) {
  int base = 0;
  switch (pt.anchor) {
    case kAnchorSunrise:
      base = solar.sunriseMin;
      break;
    case kAnchorSunset:
      base = solar.sunsetMin;
      break;
    case kAnchorFixed:
    default:
      base = 0;
      break;
  }
  return clampVal<int>(base + static_cast<int>(pt.offsetMin), 0, 1439);
}

LightTarget evaluateSchedule(const AppConfig& cfg, float minuteOfDay, const SolarTimes& solar) {
  if (cfg.pointCount == 0) {
    return LightTarget{50.0f, static_cast<float>((cfg.warmK + cfg.coolK) / 2)};
  }

  ResolvedPoint resolved[kMaxSchedulePoints];
  const uint8_t count = cfg.pointCount > kMaxSchedulePoints ? kMaxSchedulePoints : cfg.pointCount;
  for (uint8_t i = 0; i < count; i++) {
    resolved[i] = {
        resolvePointMinute(cfg.points[i], solar),
        static_cast<int>(cfg.points[i].brightness),
        static_cast<int>(cfg.points[i].kelvin),
    };
  }

  // Insertion sort (at most 16 points)
  for (uint8_t i = 1; i < count; i++) {
    ResolvedPoint key = resolved[i];
    int j = static_cast<int>(i) - 1;
    while (j >= 0 && resolved[j].minute > key.minute) {
      resolved[j + 1] = resolved[j];
      j--;
    }
    resolved[j + 1] = key;
  }

  if (count == 1) {
    return LightTarget{static_cast<float>(resolved[0].brightness),
                       static_cast<float>(resolved[0].kelvin)};
  }

  double mod = static_cast<double>(minuteOfDay);
  while (mod < 0.0) mod += 1440.0;
  while (mod >= 1440.0) mod -= 1440.0;

  ResolvedPoint a = resolved[count - 1];
  ResolvedPoint b = resolved[0];
  double aMin = static_cast<double>(a.minute);
  double bMin = static_cast<double>(b.minute) + 1440.0;
  double query = mod < static_cast<double>(resolved[0].minute) ? mod + 1440.0 : mod;

  for (uint8_t i = 0; i + 1 < count; i++) {
    if (mod >= static_cast<double>(resolved[i].minute) &&
        mod <= static_cast<double>(resolved[i + 1].minute)) {
      a = resolved[i];
      b = resolved[i + 1];
      aMin = static_cast<double>(a.minute);
      bMin = static_cast<double>(b.minute);
      query = mod;
      break;
    }
  }

  const double span = bMin - aMin;
  if (span <= 0.001) {
    return LightTarget{static_cast<float>(b.brightness), static_cast<float>(b.kelvin)};
  }

  double t = (query - aMin) / span;
  if (t < 0.0) t = 0.0;
  if (t > 1.0) t = 1.0;

  const double bri = static_cast<double>(a.brightness) +
                     static_cast<double>(b.brightness - a.brightness) * t;
  const double kel = static_cast<double>(a.kelvin) +
                     static_cast<double>(b.kelvin - a.kelvin) * t;
  return LightTarget{static_cast<float>(bri), static_cast<float>(kel)};
}
