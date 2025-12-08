#ifndef LOGGER_H
#define LOGGER_H

#include <Arduino.h>
#include <SD.h>
#include <SPI.h>
#include "SensorManager.h"
#include "RtcHelper.h"
#include "Utils.h"

#define SD_CS_PIN 10

inline char* getCurrentFileName() { static char name[16] = ""; return name; }
inline bool& getSdReady() { static bool ready = false; return ready; }
inline unsigned long& getLineCounter() { static unsigned long cnt = 0; return cnt; }
inline char* getTsBuf() { static char buf[20]; return buf; }
inline char* getTBuf() { static char buf[10]; return buf; }
inline char* getHBuf() { static char buf[10]; return buf; }

inline void setDailyFilename(const DateTime& t) {
  snprintf(getCurrentFileName(), 16, "%04u%02u%02u.csv", t.year(), t.month(), t.day());
}

inline unsigned long countDataLinesInFile(const char* fname) {
  File f = SD.open(fname, FILE_READ);
  if (!f) return 0;
  unsigned long lines = 0;
  while (f.available()) {
    if (f.read() == '\n') lines++;
  }
  f.close();
  if (lines > 0) lines -= 1;
  return lines;
}

inline void writeHeaderIfEmpty(File& f) {
  if (f && f.size() == 0) {
    f.println(F("No.,Timestamp,Sensor Label,Sensor Pin,Temperature,Humidity"));
  }
}

inline bool writeCsvRow(File& f, unsigned long lineNo, const char* timestamp, const char* label, uint8_t pin, float temp, bool hasT, float hum, bool hasH) {
  char* tBuf = getTBuf();
  char* hBuf = getHBuf();
  f.print(lineNo);
  f.print(',');
  f.print(timestamp);
  f.print(',');
  f.print(label);
  f.print(',');
  f.print(pin);
  f.print(',');
  if (hasT) {
    dtostrf(temp, 0, 2, tBuf);
    f.print(tBuf);
  }
  f.print(',');
  if (hasH) {
    dtostrf(hum, 0, 2, hBuf);
    f.print(hBuf);
  }
  f.println();
  return true;
}

inline void logSingleSensorIdx(uint8_t idx, const DateTime& ts,
    const char* label, uint8_t pin, float lastTemp, bool lastHasT, float lastHum, bool lastHasH) {
  char* currentFileName = getCurrentFileName();
  char* tsBuf = getTsBuf();
  bool& sdReady = getSdReady();
  unsigned long& lineCounter = getLineCounter();

  char thisFileName[16];
  setDailyFilename(ts);
  strncpy(thisFileName, currentFileName, sizeof(thisFileName));
  thisFileName[sizeof(thisFileName)-1] = 0;
  formatTimestamp(ts, tsBuf, 20);

  unsigned long localLineCounter = 0;
  if (sdReady && SD.exists(thisFileName)) {
    localLineCounter = countDataLinesInFile(thisFileName);
  }

  File f = SD.open(thisFileName, FILE_WRITE);
  if (!f) {
    Serial.println(F("[sd] open failed"));
    return;
  }
  writeHeaderIfEmpty(f);
  localLineCounter++;
  writeCsvRow(f, localLineCounter, tsBuf, label, pin, lastTemp, lastHasT, lastHum, lastHasH);
  f.close();

  DateTime todayNow = getNowSafe();
  char todayFileName[16];
  setDailyFilename(todayNow);
  if (strcmp(thisFileName, todayFileName) == 0) {
    lineCounter = localLineCounter;
  }
}

inline void readFromSDByName(const char* fname) {
  File f = SD.open(fname, FILE_READ);
  if (!f) { Serial.println(F("Log file not found.")); return; }
  while (f.available()) Serial.write(f.read());
  f.close();
}

inline void listFilesOnSD() {
  File root = SD.open("/");
  if (!root) {
    Serial.println(F("SD root open failed."));
    return;
  }
  Serial.println(F("SD Card files:"));
  File entry = root.openNextFile();
  while (entry) {
    Serial.print("  ");
    Serial.println(entry.name());
    entry.close();
    entry = root.openNextFile();
  }
  root.close();
}

inline void clearFromSDByName(const char* fname) {
  unsigned long& lineCounter = getLineCounter();
  if (SD.exists(fname)) {
    if (SD.remove(fname)) {
      Serial.println(F("Log cleared."));
      DateTime now = getNowSafe();
      char today[16];
      snprintf(today, sizeof(today), "%04u%02u%02u.csv", now.year(), now.month(), now.day());
      if (strcmp(fname, today) == 0) lineCounter = 0;
    } else {
      Serial.println(F("Failed to remove file."));
    }
  } else {
    Serial.println(F("No log file to clear."));
  }
}

inline void initLoggerSubsystem() {
  getSdReady() = false;
  SPI.begin();
#if defined(__AVR__)
  SPI.setClockDivider(SPI_CLOCK_DIV8);
#endif
  pinMode(SD_CS_PIN, OUTPUT);
  if (!SD.begin(SD_CS_PIN)) {
    Serial.println(F("SD init failed! Check wiring and card."));
    getSdReady() = false;
  } else {
    Serial.println(F("SD card ready."));
    getSdReady() = true;
  }
  DateTime now = getNowSafe();
  setDailyFilename(now);
  if (getSdReady() && SD.exists(getCurrentFileName())) {
    getLineCounter() = countDataLinesInFile(getCurrentFileName());
  } else {
    getLineCounter() = 0;
  }
}

#endif // LOGGER_H
