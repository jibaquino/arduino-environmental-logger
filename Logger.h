#ifndef LOGGER_H
#define LOGGER_H

#include <Arduino.h>
#include <SD.h>
#include "SensorManager.h"
#include "RtcHelper.h"
#include "Utils.h"

// SD card pin (configure as needed)
#define SD_CS_PIN 10

// Extern global variables (define in main file)
extern char currentFileName[16];
extern bool sdReady;
extern unsigned long lineCounter;
extern char tsBuf[20]; // Timestamp
extern char tBuf[10];  // For dtostrf
extern char hBuf[10];  // For dtostrf

// LOG_INTERVAL_MS will be configured in sketch as needed

// Set daily CSV filename for current date
inline void setDailyFilename(const DateTime& t) {
  snprintf(currentFileName, sizeof(currentFileName), "%04u%02u%02u.csv", t.year(), t.month(), t.day());
}

// Count data lines in a file (excluding header)
inline unsigned long countDataLinesInFile(const char* fname) {
  File f = SD.open(fname, FILE_READ);
  if (!f) return 0;
  unsigned long lines = 0;
  while (f.available()) {
    if (f.read() == '\n') lines++;
  }
  f.close();
  if (lines > 0) lines -= 1; // subtract header
  return lines;
}

inline void writeHeaderIfEmpty(File& f) {
  if (f && f.size() == 0) {
    f.println(F("No.,Timestamp,Sensor Pin,Temperature,Humidity"));
  }
}

// Write CSV row for one sensor (returns true on success)
inline bool writeCsvRow(File& f, unsigned long lineNo, const char* timestamp, uint8_t pin, float temp, bool hasT, float hum, bool hasH)
{
  f.print(lineNo);
  f.print(',');
  f.print(timestamp);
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

// SD card log action: open file, write header, add per-sensor rows (handles midnight/date change per sensor)
inline void logOnceHelper() {
  float temps[NUM_SENSORS];
  float hums[NUM_SENSORS];
  bool hasT[NUM_SENSORS];
  bool hasH[NUM_SENSORS];
  readAllSensors(temps, hums, hasT, hasH);

  // Cache latest readings
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    lastTemps[i] = temps[i];
    lastHums[i]  = hums[i];
    lastHasT[i]  = hasT[i];
    lastHasH[i]  = hasH[i];
  }

  char prevFileName[16] = "";
  unsigned long localLineCounter = 0;

  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    // Capture current timestamp and filename for each sensor
    DateTime now = getNowSafe();
    char thisFileName[16];
    setDailyFilename(now);
    strncpy(thisFileName, currentFileName, sizeof(thisFileName));
    thisFileName[sizeof(thisFileName)-1] = 0;
    formatTimestamp(now, tsBuf, sizeof(tsBuf));

    // If the file changed vs. previous sensor, reload line count
    if (strcmp(thisFileName, prevFileName) != 0) {
      localLineCounter = 0;
      if (sdReady && SD.exists(thisFileName)) {
        localLineCounter = countDataLinesInFile(thisFileName);
      }
      strncpy(prevFileName, thisFileName, sizeof(prevFileName));
      prevFileName[sizeof(prevFileName)-1] = 0;
    }

    File f = SD.open(thisFileName, FILE_WRITE);
    if (!f) {
      Serial.println(F("[sd] open failed"));
      continue;
    }
    writeHeaderIfEmpty(f);
    localLineCounter++;
    writeCsvRow(f, localLineCounter, tsBuf, DHT_PINS[i], temps[i], hasT[i], hums[i], hasH[i]);
    f.close();

    // If writing to today's file, update global lineCounter
    DateTime todayNow = getNowSafe();
    char todayFileName[16];
    setDailyFilename(todayNow);
    if (strcmp(thisFileName, todayFileName) == 0) {
      lineCounter = localLineCounter;
    }
  }
}

// Read a file from SD and send to Serial
inline void readFromSDByName(const char* fname) {
  File f = SD.open(fname, FILE_READ);
  if (!f) { Serial.println(F("Log file not found.")); return; }
  while (f.available()) Serial.write(f.read());
  f.close();
}

// List all files in SD root directory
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

// Clear a file from SD and reset line counter if today
inline void clearFromSDByName(const char* fname) {
  if (SD.exists(fname)) {
    if (SD.remove(fname)) {
      Serial.println(F("Log cleared."));
      // If clearing today's file, reset lineCounter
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

#endif // LOGGER_H
