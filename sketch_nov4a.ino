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

unsigned int NUM_SENSORS = 6;
uint8_t sensorPins[MAX_SENSORS]   = {6, 7, 8, 9, 2, 3};
const char *sensorLabels[MAX_SENSORS]   = {"MERCURY", "VENUS", "EARTH", "MARS", "JUPITER", "SATURN"};
unsigned long sensorSeqDelays[MAX_SENSORS] = {5000, 10000, 15000, 15000, 15000, 3000};
float lastTemps[MAX_SENSORS] = {0};
float lastHums[MAX_SENSORS] = {0};
bool  lastHasT[MAX_SENSORS] = {false};
bool  lastHasH[MAX_SENSORS] = {false};
DateTime lastReadTimes[MAX_SENSORS];

void setup() {
  initSerialSubsystem();
  Serial.println(F("[boot] start"));

  initRtcSubsystem();
  initLoggerSubsystem();
  initLcdSubsystem();

  delay(2000); // Let DHTs settle

  printLcdFor(0);

  Serial.println(F("[boot] setup done"));
}

void readAndStoreSensor(uint8_t idx) {
  float t = 0.0f, h = 0.0f;
  bool hasT = false, hasH = false;
  readSensorByPin(sensorPins[idx], &t, &h, &hasT, &hasH);
  lastTemps[idx] = t;
  lastHums[idx] = h;
  lastHasT[idx] = hasT;
  lastHasH[idx] = hasH;
  lastReadTimes[idx] = getNowSafe();
}

void logSensor(uint8_t idx) {
  logSingleSensorIdx(
    idx,
    lastReadTimes[idx],
    sensorLabels[idx],
    sensorPins[idx],
    lastTemps[idx],
    lastHasT[idx],
    lastHums[idx],
    lastHasH[idx]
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
