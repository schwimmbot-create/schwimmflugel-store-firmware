# Bill of Materials — ESP32 Sensor Board Kit

The kit includes the carrier PCB plus the components soldered to it.
This is the as-shipped v1.0.0 BOM.

## On-board components

| Ref | Part | Manufacturer | Notes |
|---|---|---|---|
| U1 | ESP32-D0WD-V3 module | Espressif | 4 MB flash variant |
| U2 | BME280 | Bosch | Temperature, humidity, pressure |
| U3 | BH1750 | ROHM | Ambient light, 1–65535 lux |
| D1 | Blue LED 0805 | — | Status indicator, on GPIO 2 |
| R1 | 10 kΩ 0805 | — | I2C SDA pull-up |
| R2 | 10 kΩ 0805 | — | I2C SCL pull-up |
| R3 | 100 kΩ 0805 | — | Voltage divider, top |
| R4 | 100 kΩ 0805 | — | Voltage divider, bottom |
| C1 | 100 nF 0603 | — | ESP32 decoupling |
| C2 | 10 µF 0805 | — | Bulk decoupling |
| SW1 | Tactile switch | — | BOOT button, GPIO 0 |

## Connectors

| Ref | Part | Notes |
|---|---|---|
| J1 | USB-C | Power + serial |
| J2 | JST-PH 2-pin | LiPo battery (3.7 V nominal) |

## Test points

| Label | Signal |
|---|---|
| TP1 | 3V3 |
| TP2 | GND |
| TP3 | GPIO 35 (battery divider midpoint) |

## Source

The carrier PCB was designed in KiCad. The schematic and PCB files
will be added under `esp32-sensor-board-kit/hardware/` at v1.1.0.

For v1.0.0 the firmware alone is shipped — the pin map in
`pin-assignments.h` is sufficient to wire a compatible carrier yourself.

— Schwimmflugel Designs