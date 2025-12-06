// Main sketch for Environmental Logger: delegates to modules

#include "Utils.h"
#include "RtcHelper.h"
#include "SensorManager.h"
#include "LcdDisplay.h"
#include "Logger.h"
#include "SerialCommands.h"
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <LiquidCrystal_I2C.h>
#include "DHT.h"
#include <Adafruit_Sensor.h>
#include <string.h>

// ----- Global state: declared extern in headers -----
RTC_DS3231 rtc;
bool rtcOk = false;
unsigned long fallbackStartMs = 0;
uint32_t fallbackEpoch = 0;

Sensor sensor0 = initializeSensor(6, "MERCUR");
Sensor sensor1 = initializeSensor(7, "VENUS");
Sensor sensor2 = initializeSensor(8, "EARTH");

LiquidCrystal_I2C lcd(LCD_ADDR, LCD_COLS, LCD_ROWS);
uint8_t lcdSensorIndex = 0;
unsigned long lastLcdMs = 0;
unsigned long lcdCycleMs = 3000;

char currentFileName[16] = "";
bool sdReady = false;
unsigned long lineCounter = 0;
char tsBuf[20];
char tBuf[10];
char hBuf[10];

 // ----- Dynamic per-sensor delay setup -----
uint8_t currentSensorIndex = 0;
unsigned long lastSensorProcessMs = 0;

// ----- Setup -----
void setup() {
  Serial.begin(9600);
  delay(200);
  Serial.println(F("[boot] start"));

  // DHT/Cached sensor readings
  // sensorManagerInit();  // Initialization now handled by direct Sensor object construction

  // Delays now configured in SensorManager.h as DHT_DELAYS[]

  // RTC
  safeRtcInit();

  // SD (slow SPI on AVR)
  pinMode(SD_CS_PIN, OUTPUT);
  SPI.begin();
#if defined(__AVR__)
  SPI.setClockDivider(SPI_CLOCK_DIV8);
#endif
  if (!SD.begin(SD_CS_PIN)) {
    Serial.println(F("SD init failed! Check wiring and card."));
    sdReady = false;
  } else {
    Serial.println(F("SD card ready."));
    sdReady = true;
  }

  // LCD
  lcdInit();

  // Counters/filenames
  DateTime now = getNowSafe();
  setDailyFilename(now);
  if (sdReady && SD.exists(currentFileName)) {
    lineCounter = countDataLinesInFile(currentFileName);
  } else {
    lineCounter = 0;
  }

  delay(2000); // Let DHTs settle

  lcdSensorIndex = 0;
  const Sensor* lcdSensors[] = { &sensor0, &sensor1, &sensor2 };
  printLcdFor(lcdSensors[lcdSensorIndex]);

  Serial.println(F("[boot] setup done"));
}

 // ----- Main loop -----
void loop() {
  checkSerialInput();

  static unsigned long lastReadMs = 0;
  static uint8_t sensorSeq = 0;
  const unsigned long sensorSeqDelays[] = {5000, 10000, 15000};
  Sensor* sensorSeqPtrs[] = {&sensor0, &sensor1, &sensor2};

  unsigned long nowMs = millis();

  if (nowMs - lastReadMs >= sensorSeqDelays[sensorSeq]) {
    readSensor(*sensorSeqPtrs[sensorSeq]);
    logSingleSensor(*sensorSeqPtrs[sensorSeq], getNowSafe());
    lastReadMs = nowMs;
    sensorSeq = (sensorSeq + 1) % 3;
  }

  // LCD cycling
  static uint8_t lcdSensorIndex = 0;
  static unsigned long lastLcdMs = 0;
  const unsigned long lcdCycleMs = 3000;
  const Sensor* lcdSensors[] = { &sensor0, &sensor1, &sensor2 };
  if (nowMs - lastLcdMs >= lcdCycleMs) {
    lastLcdMs = nowMs;
    lcdSensorIndex = (lcdSensorIndex + 1) % 3;
    printLcdFor(lcdSensors[lcdSensorIndex]);
  }
}
