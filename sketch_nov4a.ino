#include "SerialCommands.h"
#include "Utils.h"
#include "RtcHelper.h"
#include "SensorManager.h"
#include "LcdDisplay.h"
#include "Logger.h"
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <LiquidCrystal_I2C.h>
#include "DHT.h"
#include <Adafruit_Sensor.h>
#include <string.h>

#include "SensorGlobals.h"
#include <avr/pgmspace.h>

// RAM: arrays for values, pins, delays, plus labels as PROGMEM
uint8_t sensorPins[MAX_SENSORS]   = {6, 7, 8, 9, 2, 3};
const char sensorLabels[MAX_SENSORS][7] PROGMEM = {"MERC", "VENS", "EARTH", "MARS", "JUPTR", "SATRN"};
unsigned long sensorSeqDelays[MAX_SENSORS] = {5000, 10000, 15000, 15000, 15000, 3000};
uint8_t NUM_SENSORS = 6;
float lastTemps[MAX_SENSORS] = {0};
float lastHums[MAX_SENSORS] = {0};
// Save RAM: drop hasT/hasH entirely, store NAN for invalid
uint32_t lastReadTimes[MAX_SENSORS];

void setup() {
  initSerialSubsystem();
  Serial.println(F("[boot] start"));

  initRtcSubsystem();
  initLoggerSubsystem();
  initLcdSubsystem();

  delay(2000); // Let DHTs settle

  printLcdFor(0);

  // Serial.println(F("[boot] setup done"));
}

// New: readAndStoreSensor, use NAN for invalid values
void readAndStoreSensor(uint8_t idx) {
  float t, h;
  bool hasT, hasH;
  readSensorByPin(sensorPins[idx], &t, &h, &hasT, &hasH);
  lastTemps[idx] = hasT ? t : NAN;
  lastHums[idx]  = hasH ? h : NAN;
  // Save RTC time as unix epoch (seconds since 1970)
  lastReadTimes[idx] = getNowSafe().unixtime();
}

void logSensor(uint8_t idx) {
  // Fetch label from PROGMEM into RAM buffer for SD log
  char labelBuf[7];
  strncpy_P(labelBuf, sensorLabels[idx], 6);
  labelBuf[6] = '\0';

  logSingleSensorIdx(
    idx,
    lastReadTimes[idx],
    labelBuf,
    sensorPins[idx],
    lastTemps[idx],
    !isnan(lastTemps[idx]),
    lastHums[idx],
    !isnan(lastHums[idx])
  );
}

void loop() {
  checkSerialInput();

  static unsigned long lastReadMs = 0;
  static uint8_t sensorSeq = 0;

  unsigned long nowMs = millis();

  if (nowMs - lastReadMs >= sensorSeqDelays[sensorSeq]) {
    readAndStoreSensor(sensorSeq);
    logSensor(sensorSeq);
    lastReadMs = nowMs;
    sensorSeq = (sensorSeq + 1) % NUM_SENSORS;
  }

  static uint8_t lcdSensorIndex = 0;
  static unsigned long lastLcdMs = 0;
  const unsigned long lcdCycleMs = 3000;
  if (nowMs - lastLcdMs >= lcdCycleMs) {
    lastLcdMs = nowMs;
    lcdSensorIndex = (lcdSensorIndex + 1) % NUM_SENSORS;
    printLcdFor(lcdSensorIndex);
  }
}
