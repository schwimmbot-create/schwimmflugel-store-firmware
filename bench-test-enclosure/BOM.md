# Bill of Materials — Bench Test Enclosure

The enclosure is a 60×40 mm anodized aluminum carrier with a
front-panel cutout pattern. The PCB slides in on top-hat DIN rail
clips (not included; standard 35 mm rail clips work).

This is the as-shipped v1.0.0 BOM.

## On-board components

| Ref | Part | Manufacturer | Notes |
|---|---|---|---|
| U1 | ATmega328P-PU | Microchip | Arduino Uno bootloader, 16 MHz |
| U2 | CH340G | WCH | USB-serial |
| U3 | LM7805 | — | 5 V regulator, 1.5 A max |
| D1 | Red LED 5 mm | — | Front-panel status |
| D2 | Green LED 0805 | — | Power indicator |
| R1 | 10 kΩ 0805 | — | A0 input pull-down |
| R2 | 10 kΩ 0805 | — | High-side divider top |
| R3 | 10 kΩ 0805 | — | High-side divider bottom |
| R4 | 220 Ω 0805 | — | Front-panel LED current limit |
| R5 | 220 Ω 0805 | — | Power LED current limit |
| C1 | 100 nF 0603 | — | VCC decoupling |
| C2 | 100 µF 16 V electrolytic | — | Bulk decoupling on 5 V rail |
| C3 | 22 pF ceramic | — | Crystal load, x2 |
| Y1 | 16 MHz crystal HC-49 | — | |

## Connectors (front panel)

| Connector | Wired to | Notes |
|---|---|---|
| Banana jack, red | A1 via R2/R3 divider | 10:1 so 50 V maps to 5 V at ADC |
| Banana jack, black | A2 | Direct low-side reference |
| BNC | A0 | Sense line, 0–5 V direct |
| LED, red 5 mm | D9 via R4 | PWM brightness |

## Connectors (rear)

| Connector | Notes |
|---|---|
| USB-C | Power + serial, 5 V input |

## Source

The carrier PCB was designed in KiCad. Schematic and PCB files will
be added under `bench-test-enclosure/hardware/` at v1.1.0.

For v1.0.0 the firmware alone is shipped — the pin map in
`pin-assignments.h` is sufficient to wire a compatible carrier yourself.

— Schwimmflugel Designs