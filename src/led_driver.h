#pragma once

#include <cstdint>

struct LedState {
  float brightness;   // 0..100 %
  float kelvin;       // K
  uint16_t warmDuty;  // 0..2047
  uint16_t coolDuty;  // 0..2047
  float warmPct;      // 0..100 % PWM duty
  float coolPct;      // 0..100 % PWM duty
};

void ledDriverBegin();
void ledDriverSetTarget(float brightnessPct, float kelvin,
                        uint16_t warmK, uint16_t coolK,
                        uint8_t maxPowerPct, bool immediate = false);
void ledDriverUpdate();
LedState ledDriverGetState();
