# Bench Test Enclosure — Firmware

Reference firmware for the anodized-aluminum bench test enclosure
sold at [schwimmflugel.local/store/](https://schwimmflugel.local/store/).

This is the **v1.0.0** release. Released under [MIT](../../LICENSE).

## What's in this folder

| File | Use it for |
|---|---|
| `firmware.ino` | Arduino sketch — drop into the Arduino IDE or PlatformIO |
| `pin-assignments.h` | Pin definitions, header for `#include` |
| `BOM.md` | Bill of materials (the on-board test hardware) |

## What this enclosure is

The bench test enclosure is a 60×40 mm PCB carrier with cutouts for
two banana jacks (input + output), one BNC connector (sense line),
and a front-panel status LED. It's intended as a generic housing for
small bench instrumentation builds — power supplies, current shunts,
sensor front-ends.

The firmware here is a **USB serial command-line interface** for the
typical bench-test use case:

- `READ` — print the current analog input value (ADC0)
- `CAL <value>` — calibrate the scale (single-point)
- `HELP` — list commands
- `ID` — print firmware version and identifier

This is enough to verify the enclosure and front-panel connectors
work end-to-end. For a real instrument, replace the command set with
your protocol of choice.

## Quick start

1. Install Arduino IDE or PlatformIO with ATmega328P board support
2. Open `firmware.ino` — all pin definitions are in `pin-assignments.h`
3. Select "Arduino Uno" (the kit ships with an ATmega328P-PU)
4. Upload at 115200 baud
5. Open the serial monitor — type `HELP` and press Enter

## Pin map

See [`pin-assignments.h`](./pin-assignments.h) for the full table.

| Signal | Pin | Notes |
|---|---|---|
| Analog input (BNC) | A0 | Sense line, 0–5 V range |
| Front-panel LED | 9 | PWM-capable for brightness control |
| Status LED (on-board) | 13 | Arduino on-board LED |
| Banana jack + | A1 | Differential pair partner, optional |
| Banana jack − | A2 | Differential pair partner, optional |

## Connectors (front panel)

| Connector | Wired to | Purpose |
|---|---|---|
| Banana jack (red) | A1 (via 10 kΩ divider) | High-side input |
| Banana jack (black) | A2 | Low-side reference |
| BNC | A0 | Sense line |
| Status LED | D9 (PWM) | Active-high, brightness = `set_led <0..255>` |

## License

MIT — see [LICENSE](../../LICENSE). Use it, modify it, sell products
containing it. Attribution required.

## Versioning

This folder is released as `<slug>-v<MAJOR>.<MINOR>.<PATCH>`. v1.0.0
ships the USB-serial CLI. Future versions may add I2C/SPI control or
a small OLED display driver. The previous tag always stays available.