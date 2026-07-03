// ESP32 Sensor Board Kit — pin assignments
//
// All pin numbers verified on the ESP32-DevKitC-compatible carrier
// shipped with the kit. The carrier adds:
//   - BME280 (I2C 0x76)
//   - BH1750 (I2C 0x23)
//   - Voltage divider (2:1) on GPIO 35 for battery monitoring
//   - Status LED on GPIO 2 (the on-board blue LED)
//   - User button on GPIO 0 (BOOT)

#ifndef SCHWIMMHFLUGEL_ESP32_SENSOR_KIT_PINS_H
#define SCHWIMMHFLUGEL_ESP32_SENSOR_KIT_PINS_H

#define PIN_I2C_SDA     21
#define PIN_I2C_SCL     22

#define PIN_STATUS_LED  2
#define PIN_USER_BUTTON 0

#define PIN_BATTERY_ADC 35

#endif  // SCHWIMMHFLUGEL_ESP32_SENSOR_KIT_PINS_H