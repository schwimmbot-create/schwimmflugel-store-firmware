// ESP32 Sensor Board Kit — v1.0.0 reference firmware
//
// Released under MIT (see ../../../LICENSE).
// Copyright (c) 2026 Schwimmflugel Designs (Kevin Brown)
//
// What this does:
// - Reads BME280 (temp/humidity/pressure) on I2C 0x76 every 1 s
// - Reads BH1750 (ambient light) on I2C 0x23 every 1 s
// - Reads battery voltage via ADC on GPIO 35 every 1 s
// - Prints a single JSON line per cycle to Serial @ 115200
//
// This is the v1.0.0 reference. Wi-Fi / MQTT / OTA are out of scope
// here and land in v1.1.0. The structure keeps each sensor in its
// own section so adding more sensors (or replacing the JSON output
// with MQTT) is a small diff.

#include "pin-assignments.h"

#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <BH1750.h>

static Adafruit_BME280 bme;
static BH1750          lightMeter;

// BME280 returns temperature in hundredths of a degree C via the
// Adafruit driver — we read it in degrees C.
static float readTemperatureC() {
  return bme.readTemperature();
}

// BME280 returns humidity in percent.
static float readHumidityPct() {
  return bme.readHumidity();
}

// BH1750 returns light in lux.
static float readLux() {
  return lightMeter.readLightLevel();
}

// Battery voltage on GPIO 35 — the board has a 2:1 divider from the
// LiPo, so battery voltage = (ADC reading / 4095.0) * 3.3 V * 2.
static float readBatteryVoltage() {
  uint16_t raw = analogRead(PIN_BATTERY_ADC);
  return (raw / 4095.0f) * 3.3f * 2.0f;
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_STATUS_LED, OUTPUT);
  digitalWrite(PIN_STATUS_LED, LOW);

  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);

  // BME280 default address is 0x76; the SDO pin on the kit is wired
  // to GND. If you have a 0x77 part, change the address below.
  if (!bme.begin(0x76)) {
    Serial.println("{\"error\":\"BME280 not detected on I2C 0x76\"}");
    while (1) {
      // Blink fast to indicate sensor failure.
      digitalWrite(PIN_STATUS_LED, HIGH);
      delay(100);
      digitalWrite(PIN_STATUS_LED, LOW);
      delay(100);
    }
  }

  if (!lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE)) {
    Serial.println("{\"error\":\"BH1750 not detected on I2C 0x23\"}");
    while (1) {
      digitalWrite(PIN_STATUS_LED, HIGH);
      delay(100);
      digitalWrite(PIN_STATUS_LED, LOW);
      delay(100);
    }
  }

  Serial.println("# ESP32 Sensor Board Kit v1.0.0 — readings below");
}

void loop() {
  unsigned long ts = millis();
  float temp_c       = readTemperatureC();
  float humidity_pct = readHumidityPct();
  float lux          = readLux();
  float battery_v    = readBatteryVoltage();

  Serial.print("{\"ts\":");
  Serial.print(ts);
  Serial.print(",\"temp_c\":");
  Serial.print(temp_c, 1);
  Serial.print(",\"humidity_pct\":");
  Serial.print(humidity_pct, 1);
  Serial.print(",\"lux\":");
  Serial.print(lux, 0);
  Serial.print(",\"battery_v\":");
  Serial.print(battery_v, 2);
  Serial.println("}");

  digitalWrite(PIN_STATUS_LED, HIGH);
  delay(50);
  digitalWrite(PIN_STATUS_LED, LOW);

  delay(950);
}