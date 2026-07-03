// Bench Test Enclosure — pin assignments
//
// All pin numbers verified on the ATmega328P carrier shipped with
// the enclosure. The carrier adds:
//   - BNC connector on A0 (sense line)
//   - Banana jacks on A1 (high) and A2 (low) via 10 kΩ divider
//   - Front-panel LED on D9 (PWM-capable)
//   - USB-serial on D0/D1 (Arduino on-board)
//
// The firmware targets Arduino Uno / ATmega328P-PU. Adjust if you
// swap to a different MCU.

#ifndef SCHWIMMHFLUGEL_BENCH_TEST_ENCLOSURE_PINS_H
#define SCHWIMMHFLUGEL_BENCH_TEST_ENCLOSURE_PINS_H

#define PIN_ADC_SENSE   A0
#define PIN_HIGH_SIDE   A1
#define PIN_LOW_SIDE    A2

#define PIN_FRONT_LED   9
#define PIN_ONBOARD_LED 13

#endif  // SCHWIMMHFLUGEL_BENCH_TEST_ENCLOSURE_PINS_H