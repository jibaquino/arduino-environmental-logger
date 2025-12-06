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

Sensor sensor0 = initializeSensor(6, "MERCUR");
Sensor sensor1 = initializeSensor(7, "VENUS");
Sensor sensor2 = initializeSensor(8, "EARTH");
Sensor* sensors[] = { &sensor0, &sensor1, &sensor2 };
Sensor* sensorSeqPtrs[] = {&sensor0, &sensor1, &sensor2};

void setup() {
  initSerialSubsystem();
  Serial.println(F("[boot] start"));

  initRtcSubsystem();
  initLoggerSubsystem();
  initLcdSubsystem();

  delay(2000); // Let DHTs settle

  printLcdFor(sensors[0]);

  Serial.println(F("[boot] setup done"));
}

void loop() {
  checkSerialInput();

  // Sequential sensor poll/log chain with per-sensor delay
  static unsigned long lastReadMs = 0;
  static uint8_t sensorSeq = 0;
  const unsigned long sensorSeqDelays[] = {5000, 10000, 15000};

  unsigned long nowMs = millis();

  if (nowMs - lastReadMs >= sensorSeqDelays[sensorSeq]) {
    DateTime nowTs = getNowSafe();
    readSensor(*sensorSeqPtrs[sensorSeq]);
    sensorSeqPtrs[sensorSeq]->lastReadTime = nowTs;
    logSingleSensor(*sensorSeqPtrs[sensorSeq], nowTs);
    lastReadMs = nowMs;
    sensorSeq = (sensorSeq + 1) % 3;
  }

  // LCD cycling
  static uint8_t lcdSensorIndex = 0;
  static unsigned long lastLcdMs = 0;
  const unsigned long lcdCycleMs = 3000;
  if (nowMs - lastLcdMs >= lcdCycleMs) {
    lastLcdMs = nowMs;
    lcdSensorIndex = (lcdSensorIndex + 1) % 3;
    printLcdFor(sensors[lcdSensorIndex]);
  }
}
