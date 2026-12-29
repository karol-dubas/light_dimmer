# light_dimmer

Standalone ESP32 controller for a 12 V CCT LED strip with a daily brightness and color temperature schedule configured via a local web UI (WiFi).

![Web UI preview (live status and 24h schedule chart)](docs/ui/web_ui.png)

## Hardware and Assumptions

| Item              | Specification                                                             |
| ----------------- | ------------------------------------------------------------------------- |
| MCU               | ESP32 DevKit V1 Type-C (CP2102, 30-pin)                                   |
| LED drivers       | 2x MOSFET HW-517 (XY-MOS), separate for `-WW` (warm) and `-CW` (cool)     |
| LED strip         | FCOB CCT 12 V (640 LED/m, 3000-6000 K)                                    |
| Strip wiring      | 5 m split into 2x 2.5 m in parallel, 3 wires (`+V`, `-CW`, `-WW`)         |
| Strip power draw  | ~30 W (actual)                                                            |
| Main power supply | BTF-60-12 (12 V, 5 A / 60 W)                                              |
| ESP32 power       | LM2596S buck converter (5.0 V output)                                     |
| Architecture      | Standalone ESP32 controller without Home Assistant                        |
| Wi-Fi role        | Time sync (NTP) and local web UI only                                     |
| Lighting control  | Always driven by the saved daily schedule                                 |
| Settings storage  | Edited via web chart, stored persistently in Flash (`JSON` in `LittleFS`) |

## Wiring Diagrams

### Power Distribution

![Power distribution wiring diagram](docs/wiring/rendered/power.png)

### Control, MOSFETs, and LED Strips

![Control, MOSFETs, and LED strips wiring diagram](docs/wiring/rendered/leds.png)

> Sources live in `docs/wiring/src/` (WireViz) and are rendered with [scripts/render_wiring.py](scripts/render_wiring.py) (see `--help`).
