// Bench Test Enclosure — v1.0.0 reference firmware
//
// Released under MIT (see ../../../LICENSE).
// Copyright (c) 2026 Schwimmflugel Designs (Kevin Brown)
//
// What this does:
// - USB serial command-line interface for the bench test enclosure
// - Commands: READ, CAL, SET_LED, HELP, ID
// - Default baud: 115200
//
// This is the v1.0.0 reference. Future versions may add I2C/SPI
// control or an OLED display driver.

#include "pin-assignments.h"

static float cal_scale = 1.0f;
static int   cal_offset = 0;

static void printHelp() {
  Serial.println(F("Bench Test Enclosure v1.0.0 — commands:"));
  Serial.println(F("  READ              Print ADC0 (10-bit, 0..1023)"));
  Serial.println(F("  READ_MV           Print ADC0 in mV (after calibration)"));
  Serial.println(F("  CAL <scale>       Set scale factor (float, default 1.0)"));
  Serial.println(F("  CAL_OFF <offset>  Set offset (int ADC counts, default 0)"));
  Serial.println(F("  SET_LED <0..255>  Front-panel LED brightness (PWM)"));
  Serial.println(F("  ID                Print firmware ID + version"));
  Serial.println(F("  HELP              Print this help"));
}

static void cmdRead() {
  int raw = analogRead(PIN_ADC_SENSE);
  Serial.print(F("ADC0="));
  Serial.println(raw);
}

static void cmdReadMv() {
  int raw = analogRead(PIN_ADC_SENSE);
  float mv = ((float)raw + (float)cal_offset) * cal_scale * (5000.0f / 1024.0f);
  Serial.print(F("ADC0_mV="));
  Serial.print(mv, 2);
  Serial.println();
}

static void cmdCalScale(const String& arg) {
  cal_scale = arg.toFloat();
  Serial.print(F("scale="));
  Serial.println(cal_scale, 4);
}

static void cmdCalOffset(const String& arg) {
  cal_offset = arg.toInt();
  Serial.print(F("offset="));
  Serial.println(cal_offset);
}

static void cmdSetLed(const String& arg) {
  int brightness = constrain(arg.toInt(), 0, 255);
  analogWrite(PIN_FRONT_LED, brightness);
  Serial.print(F("led="));
  Serial.println(brightness);
}

static void cmdId() {
  Serial.println(F("id=bench-test-enclosure"));
  Serial.println(F("version=1.0.0"));
  Serial.println(F("mcu=atmega328p"));
  Serial.println(F("license=MIT"));
}

// Split a line like "CAL 1.023" into command="CAL", arg="1.023".
static void parseLine(String line) {
  line.trim();
  if (line.length() == 0) return;

  int spaceIdx = line.indexOf(' ');
  String cmd, arg;
  if (spaceIdx < 0) {
    cmd = line;
    arg = "";
  } else {
    cmd = line.substring(0, spaceIdx);
    arg = line.substring(spaceIdx + 1);
    arg.trim();
  }
  cmd.toUpperCase();

  if (cmd == "READ")        cmdRead();
  else if (cmd == "READ_MV") cmdReadMv();
  else if (cmd == "CAL" && arg.length() > 0)              cmdCalScale(arg);
  else if (cmd == "CAL_OFF" && arg.length() > 0)          cmdCalOffset(arg);
  else if (cmd == "SET_LED" && arg.length() > 0)          cmdSetLed(arg);
  else if (cmd == "ID")                                 cmdId();
  else if (cmd == "HELP")                               printHelp();
  else {
    Serial.print(F("unknown command: "));
    Serial.println(cmd);
    Serial.println(F("type HELP for the command list"));
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_FRONT_LED, OUTPUT);
  digitalWrite(PIN_FRONT_LED, LOW);

  // Brief flash on the front-panel LED so the user sees it works.
  analogWrite(PIN_FRONT_LED, 64);
  delay(150);
  analogWrite(PIN_FRONT_LED, 0);

  Serial.println(F("Bench Test Enclosure v1.0.0 ready. Type HELP."));
}

void loop() {
  static String lineBuf = "";
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\r') continue;
    if (c == '\n') {
      parseLine(lineBuf);
      lineBuf = "";
    } else if (lineBuf.length() < 128) {
      lineBuf += c;
    }
  }
}