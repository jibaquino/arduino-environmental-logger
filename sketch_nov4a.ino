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

DHT dht0(DHT_PINS[0], DHTTYPE);
DHT dht1(DHT_PINS[1], DHTTYPE);
DHT dht2(DHT_PINS[2], DHTTYPE);
DHT* dhts[NUM_SENSORS] = { &dht0, &dht1, &dht2 };
float lastTemps[NUM_SENSORS];
float lastHums[NUM_SENSORS];
bool lastHasT[NUM_SENSORS];
bool lastHasH[NUM_SENSORS];
uint8_t dhtFailedCount[NUM_SENSORS] = {0}; // Tracks consecutive read failures for each sensor (sanity check)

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
  sensorManagerInit();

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
  logOnceHelper();

  lcdSensorIndex = 0;
  printLcdFor(lcdSensorIndex);

  Serial.println(F("[boot] setup done"));
}

 // ----- Main loop -----
void loop() {
  checkSerialInput();

  unsigned long nowMs = millis();

  // Dynamic per-sensor stepping
  static bool firstLoop = true;
  if (firstLoop || (nowMs - lastSensorProcessMs >= DHT_DELAYS[currentSensorIndex])) {
    firstLoop = false;
    lastSensorProcessMs = nowMs;

    // Process the current sensor (read + log)
    readSensorAt(currentSensorIndex, lastTemps, lastHums, lastHasT, lastHasH);

    // Logging: write only this sensor to CSV for correct per-sensor timestamps/delays
    logSingleSensor(currentSensorIndex);

    // Advance to next sensor, wrap around
    currentSensorIndex = (currentSensorIndex + 1) % NUM_SENSORS;
  }

  // LCD sensor cycling
  lcdCycleIfNeeded();
}
