# ESP32 Sensor Board Kit — Firmware

Reference firmware for the ESP32 sensor board sold at
[schwimmflugel.local/store/](https://schwimmflugel.local/store/).

This is the **v1.0.0** release. Released under [MIT](../../LICENSE).

## What's in this folder

| File | Use it for |
|---|---|
| `firmware.ino` | Arduino sketch — drop into the Arduino IDE or PlatformIO |
| `pin-assignments.h` | Pin definitions, header for `#include` |
| `BOM.md` | Bill of materials (the on-board sensors and passives) |

## Quick start

1. Install the ESP32 board support in Arduino IDE (or use PlatformIO)
2. Open `firmware.ino` — all the pin definitions are in `pin-assignments.h`
3. Select your board (ESP32-DevKitC or compatible) at 115200 baud
4. Upload

The sketch reads each on-board sensor every 1 s and prints a JSON line
to the serial monitor:

```json
{"ts":12345,"temp_c":22.4,"humidity_pct":48.1,"lux":312.0}
```

That's enough to verify the board is working. For a real project, you'd
extend the JSON output, add Wi-Fi / MQTT, or hook the sensors into a
control loop — the structure here is the boilerplate that lets any of
those be added cleanly.

## Pin map

See [`pin-assignments.h`](./pin-assignments.h) for the full table.
Short version:

| Signal | GPIO | Notes |
|---|---|---|
| I2C SDA | 21 | Internal pull-up enabled in pin-assignments.h |
| I2C SCL | 22 | |
| Status LED | 2 | On-board blue LED, active-high |
| User button | 0 | BOOT button on most ESP32 dev boards |
| Battery voltage divider | 35 | ADC1_CH7 — read for battery monitoring |

## Sensors on board

The kit includes:

- **BME280** — temperature, humidity, pressure (I2C 0x76)
- **BH1750** — ambient light (I2C 0x23)
- **Voltage divider** on GPIO 35 for battery monitoring (2:1 divider
  from a 3.7 V LiPo, so ADC reading × 2 ≈ battery voltage)

Full BOM is in [`BOM.md`](./BOM.md).

## License

MIT — see [LICENSE](../../LICENSE). Use it, modify it, sell products
containing it. Attribution required.

## Versioning

This folder is released as `<slug>-v<MAJOR>.<MINOR>.<PATCH>`. v1.0.0
ships the boilerplate that reads all three on-board sensors and prints
JSON. Wi-Fi / MQTT / OTA-update functionality lands in v1.1.0 and
later. The previous tag always stays available.