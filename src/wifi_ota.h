#pragma once

#include "schedule.h"

struct ControllerContext {
  AppConfig* config = nullptr;
  bool manualMode = false;
  float manualBrightness = 50.0f;
  float manualKelvin = 4500.0f;
  uint32_t configVersion = 1;
};

// Returns true when system clock has been synchronized via NTP.
bool getCurrentLocalTime(struct tm& outTm);

void wifiOtaBegin(ControllerContext& ctx);
void wifiOtaHandle();
