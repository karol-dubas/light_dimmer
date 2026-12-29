#include "wifi_ota.h"

#include <Arduino.h>
#include <ArduinoJson.h>
#include <ArduinoOTA.h>
#include <ESPmDNS.h>
#include <Update.h>
#include <WebServer.h>
#include <WiFi.h>
#include <cstring>
#include <ctime>

#include "led_driver.h"
#include "secrets.h"
#include "solar.h"
#include "web_ui.h"

namespace {

WebServer server(80);
ControllerContext* gCtx = nullptr;
bool credentialsConfigured = false;
bool servicesStarted = false;
bool ntpConfigured = false;
bool uploadOk = false;

void applyTimezoneAndNtp() {
  if (gCtx == nullptr || gCtx->config == nullptr) {
    return;
  }
  configTzTime(gCtx->config->tz, "pool.ntp.org", "time.nist.gov", "time.google.com");
  ntpConfigured = true;
  Serial.printf("NTP configured with TZ: %s\n", gCtx->config->tz);
}

void handleRoot() {
  server.send_P(200, "text/html; charset=utf-8", kIndexHtml);
}

void handleApiStatus() {
  if (gCtx == nullptr || gCtx->config == nullptr) {
    server.send(500, "application/json", "{\"error\":\"no context\"}");
    return;
  }

  const AppConfig& cfg = *gCtx->config;
  const LedState led = ledDriverGetState();

  struct tm nowTm = {};
  const bool synced = getCurrentLocalTime(nowTm);
  const int year = synced ? (nowTm.tm_year + 1900) : 2026;
  const int month = synced ? (nowTm.tm_mon + 1) : 6;
  const int day = synced ? nowTm.tm_mday : 21;

  const int todayOffset = getUtcOffsetMinutesForDate(year, month, day);
  const int summerOffset = getUtcOffsetMinutesForDate(year, 6, 21);
  const int winterOffset = getUtcOffsetMinutesForDate(year, 12, 21);

  const SolarTimes todaySolar = calculateSolarTimes(year, month, day, cfg.lat, cfg.lon, todayOffset);
  const SolarTimes summerSolar = calculateSolarTimes(year, 6, 21, cfg.lat, cfg.lon, summerOffset);
  const SolarTimes winterSolar = calculateSolarTimes(year, 12, 21, cfg.lat, cfg.lon, winterOffset);

  char timeBuf[16] = "--:--:--";
  char dateBuf[16] = "---- -- --";
  float minuteOfDay = 0.0f;
  if (synced) {
    std::snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d:%02d",
                  nowTm.tm_hour, nowTm.tm_min, nowTm.tm_sec);
    std::snprintf(dateBuf, sizeof(dateBuf), "%04d-%02d-%02d", year, month, day);
    minuteOfDay = static_cast<float>(nowTm.tm_hour * 60 + nowTm.tm_min) +
                  static_cast<float>(nowTm.tm_sec) / 60.0f;
  }

  JsonDocument doc;
  doc["timeSynced"] = synced;
  doc["localTime"] = timeBuf;
  doc["date"] = dateBuf;
  doc["minuteOfDay"] = minuteOfDay;
  doc["sunriseMin"] = todaySolar.sunriseMin;
  doc["sunsetMin"] = todaySolar.sunsetMin;
  doc["summerSunriseMin"] = summerSolar.sunriseMin;
  doc["summerSunsetMin"] = summerSolar.sunsetMin;
  doc["winterSunriseMin"] = winterSolar.sunriseMin;
  doc["winterSunsetMin"] = winterSolar.sunsetMin;
  doc["manual"] = gCtx->manualMode;
  doc["brightness"] = led.brightness;
  doc["kelvin"] = led.kelvin;
  doc["warmPct"] = led.warmPct;
  doc["coolPct"] = led.coolPct;
  doc["warmDuty"] = led.warmDuty;
  doc["coolDuty"] = led.coolDuty;
  doc["ip"] = WiFi.localIP().toString();
  doc["rssi"] = WiFi.RSSI();
  doc["uptimeSec"] = millis() / 1000UL;

  String out;
  serializeJson(doc, out);
  server.send(200, "application/json", out);
}

void handleApiGetConfig() {
  if (gCtx == nullptr || gCtx->config == nullptr) {
    server.send(500, "application/json", "{\"error\":\"no context\"}");
    return;
  }
  JsonDocument doc;
  configToJson(*gCtx->config, doc);
  String out;
  serializeJson(doc, out);
  server.send(200, "application/json", out);
}

void handleApiPostConfig() {
  if (gCtx == nullptr || gCtx->config == nullptr) {
    server.send(500, "application/json", "{\"error\":\"no context\"}");
    return;
  }
  if (!server.hasArg("plain")) {
    server.send(400, "application/json", "{\"error\":\"empty body\"}");
    return;
  }

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, server.arg("plain"));
  if (err) {
    server.send(400, "application/json", "{\"error\":\"invalid json\"}");
    return;
  }

  char prevTz[sizeof(gCtx->config->tz)];
  std::strncpy(prevTz, gCtx->config->tz, sizeof(prevTz));
  prevTz[sizeof(prevTz) - 1] = '\0';

  AppConfig updated = *gCtx->config;
  if (!jsonToConfig(doc, updated)) {
    server.send(400, "application/json", "{\"error\":\"invalid config object\"}");
    return;
  }

  *gCtx->config = updated;
  gCtx->configVersion++;
  saveConfigToStorage(*gCtx->config);

  if (std::strcmp(prevTz, gCtx->config->tz) != 0) {
    applyTimezoneAndNtp();
  }

  JsonDocument resp;
  configToJson(*gCtx->config, resp);
  String out;
  serializeJson(resp, out);
  server.send(200, "application/json", out);
}

void handleApiManual() {
  if (gCtx == nullptr || gCtx->config == nullptr) {
    server.send(500, "application/json", "{\"error\":\"no context\"}");
    return;
  }
  if (!server.hasArg("plain")) {
    server.send(400, "application/json", "{\"error\":\"empty body\"}");
    return;
  }

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, server.arg("plain"));
  if (err) {
    server.send(400, "application/json", "{\"error\":\"invalid json\"}");
    return;
  }

  if (doc["manual"].is<bool>()) {
    gCtx->manualMode = doc["manual"].as<bool>();
  }
  if (doc["brightness"].is<float>() || doc["brightness"].is<int>()) {
    float b = doc["brightness"].as<float>();
    if (b < 0.0f) b = 0.0f;
    if (b > 100.0f) b = 100.0f;
    gCtx->manualBrightness = b;
  }
  if (doc["kelvin"].is<float>() || doc["kelvin"].is<int>()) {
    float k = doc["kelvin"].as<float>();
    if (k < gCtx->config->warmK) k = gCtx->config->warmK;
    if (k > gCtx->config->coolK) k = gCtx->config->coolK;
    gCtx->manualKelvin = k;
  }

  if (gCtx->manualMode) {
    ledDriverSetTarget(gCtx->manualBrightness, gCtx->manualKelvin,
                       gCtx->config->warmK, gCtx->config->coolK,
                       gCtx->config->maxPowerPct, true);
  }

  JsonDocument resp;
  resp["manual"] = gCtx->manualMode;
  resp["brightness"] = gCtx->manualBrightness;
  resp["kelvin"] = gCtx->manualKelvin;
  String out;
  serializeJson(resp, out);
  server.send(200, "application/json", out);
}

void handleUpdateForm() {
  const char* html =
      "<!DOCTYPE html><html lang='pl'><head><meta charset='utf-8'>"
      "<meta name='viewport' content='width=device-width,initial-scale=1'>"
      "<title>OTA Update</title></head>"
      "<body style='font-family:sans-serif;background:#0f1117;color:#eef1f6;max-width:480px;margin:2rem auto;padding:0 1rem;'>"
      "<h2 id='uTitle'>Aktualizacja oprogramowania</h2>"
      "<form method='POST' action='/update' enctype='multipart/form-data'>"
      "<input type='file' name='firmware' accept='.bin' required><br><br>"
      "<button id='uBtn' type='submit' style='padding:8px 14px;'>Wgraj firmware (.bin)</button>"
      "</form>"
      "<p><a id='uBack' href='/' style='color:#38bdf8;'>Powrót do panelu</a></p>"
      "<script>"
      "(function(){"
      "var l='pl';"
      "try{var q=new URLSearchParams(location.search).get('lang');if(q==='en'||q==='pl')l=q;"
      "else{var s=localStorage.getItem('ld_lang');if(s==='en'||s==='pl')l=s;}}catch(e){}"
      "if(l==='en'){document.documentElement.lang='en';"
      "document.getElementById('uTitle').textContent='Firmware Update';"
      "document.getElementById('uBtn').textContent='Upload firmware (.bin)';"
      "document.getElementById('uBack').textContent='Back to panel';}"
      "})();"
      "</script>"
      "</body></html>";
  server.send(200, "text/html; charset=utf-8", html);
}

void handleUpdateUpload() {
  HTTPUpload& upload = server.upload();
  if (upload.status == UPLOAD_FILE_START) {
    uploadOk = false;
    Serial.printf("HTTP OTA start: %s\n", upload.filename.c_str());
    if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {
      Update.printError(Serial);
    }
  } else if (upload.status == UPLOAD_FILE_WRITE) {
    if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
      Update.printError(Serial);
    }
  } else if (upload.status == UPLOAD_FILE_END) {
    if (Update.end(true)) {
      uploadOk = true;
      Serial.printf("HTTP OTA success: %u bytes\n", upload.totalSize);
    } else {
      Update.printError(Serial);
    }
  } else if (upload.status == UPLOAD_FILE_ABORTED) {
    Update.end();
    Serial.println("HTTP OTA aborted");
  }
}

void handleUpdateDone() {
  bool ok = uploadOk && !Update.hasError();
  server.sendHeader("Connection", "close");
  server.send(ok ? 200 : 500, "text/plain",
              ok ? "Update OK. Rebooting..." : "Update failed.");
  if (ok) {
    delay(300);
    ESP.restart();
  }
}

void startNetworkServices() {
  if (servicesStarted) {
    return;
  }
  servicesStarted = true;

  if (!ntpConfigured) {
    applyTimezoneAndNtp();
  }

  if (MDNS.begin(kDeviceHostname)) {
    MDNS.addService("http", "tcp", 80);
  } else {
    Serial.println("mDNS start failed");
  }

  ArduinoOTA.setHostname(kDeviceHostname);
  ArduinoOTA.onStart([]() { Serial.println("ArduinoOTA start"); });
  ArduinoOTA.onEnd([]() { Serial.println("\nArduinoOTA complete"); });
  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("ArduinoOTA error [%u]\n", static_cast<unsigned>(error));
  });
  ArduinoOTA.begin();

  server.on("/", HTTP_GET, handleRoot);
  server.on("/favicon.ico", HTTP_GET, []() { server.send(204); });
  server.on("/api/status", HTTP_GET, handleApiStatus);
  server.on("/api/config", HTTP_GET, handleApiGetConfig);
  server.on("/api/config", HTTP_POST, handleApiPostConfig);
  server.on("/api/manual", HTTP_POST, handleApiManual);
  server.on("/update", HTTP_GET, handleUpdateForm);
  server.on("/update", HTTP_POST, handleUpdateDone, handleUpdateUpload);
  server.begin();

  IPAddress ip = WiFi.localIP();
  Serial.println("Wi-Fi connected");
  Serial.printf("Panel URL:   http://%s/\n", ip.toString().c_str());
  Serial.printf("Update URL:  http://%s/update\n", ip.toString().c_str());
  Serial.printf("mDNS URL:    http://%s.local/\n", kDeviceHostname);
}

}  // namespace

bool getCurrentLocalTime(struct tm& outTm) {
  if (!getLocalTime(&outTm, 0)) {
    return false;
  }
  return (outTm.tm_year + 1900) >= 2024;
}

void wifiOtaBegin(ControllerContext& ctx) {
  gCtx = &ctx;

  if (kWifiSsid == nullptr || kWifiSsid[0] == '\0' ||
      std::strcmp(kWifiSsid, "YOUR_WIFI_SSID") == 0) {
    credentialsConfigured = false;
    Serial.println("Wi-Fi skipped: fill include/secrets.h");
    return;
  }

  credentialsConfigured = true;
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(kDeviceHostname);
  WiFi.setAutoReconnect(true);
  WiFi.begin(kWifiSsid, kWifiPassword);

  Serial.printf("Connecting to Wi-Fi '%s'", kWifiSsid);
  const uint32_t startMs = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - startMs) < 10000UL) {
    delay(250);
    Serial.print('.');
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    startNetworkServices();
  } else {
    Serial.println("Wi-Fi not connected yet; will keep retrying in background");
  }
}

void wifiOtaHandle() {
  if (!credentialsConfigured) {
    return;
  }

  if (WiFi.status() == WL_CONNECTED) {
    if (!servicesStarted) {
      startNetworkServices();
    }
    ArduinoOTA.handle();
    server.handleClient();
  }
}
