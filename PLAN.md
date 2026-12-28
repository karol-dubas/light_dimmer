# Project Plan: light_dimmer

Hardware specifications and wiring diagrams are in [README.md](README.md).

## Next Steps

### Wiring Diagram and Hardware Setup

- [x] Create wiring diagram in `docs/` (ESP32 pinout, HW-517, LM2596S, WAGO, 2x 2.5 m strip)
- [ ] Calibrate LM2596S output to exactly 5.0 V with a multimeter before connecting ESP32

### PlatformIO Skeleton and PWM Test

- [ ] Create PlatformIO project for ESP32 DevKit V1
- [ ] Implement 2 PWM channels with gamma correction and total power limit
- [ ] Verify smooth dimming and color temperature transitions

### Wi-Fi, Time, and Daily Schedule

- [ ] Add Wi-Fi connection (credentials kept out of Git)
- [ ] Add NTP time sync with configurable timezone
- [ ] Add local sunrise/sunset calculation (seasonal adjustment)
- [ ] Add schedule read/write in `JSON` on `LittleFS`

### Web Interface and OTA

- [ ] Build web page served from ESP32
  - [ ] Brightness and color temperature chart
  - [ ] Current time marker and seasonal preview (today, summer, winter)
  - [ ] Visual schedule point editor (fixed time or sunrise/sunset offset)
- [ ] Add browser-based firmware update form (`/update`)

### Installation

- [ ] Run 3 wires (`+V`, `-CW`, `-WW`) in parallel to both 2.5 m strip sections
- [ ] Wire controller after `BTF-60-12` power supply (keeping existing 230 V wall switch)

### Constant Power and 3.3 V Switch (Optional)

- [ ] Supply constant 230 V to the power supply
- [ ] Completely disconnect wall switch wires from 230 V
- [ ] Connect wall switch wires to ESP32 GPIO (pull-up resistor + filter capacitor)
  - Eliminates 1-2 s boot delay and keeps web UI always reachable
