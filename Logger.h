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

// Write CSV header if file is empty
inline void writeHeaderIfEmpty(File& f) {
  if (f && f.size() == 0) {
    f.print(F("line,timestamp"));
    for (uint8_t i = 0; i < NUM_SENSORS; i++) {
      f.print(F(",t")); f.print(i + 1);
      f.print(F(",rh")); f.print(i + 1);
    }
    f.println();
  }
}

// Write a new CSV record (single row), returns true on success
inline bool writeCsvRecord(File& f, unsigned long lineNo, const char* timestamp,
  float temps[], bool hasT[], float hums[], bool hasH[], uint8_t count)
{
  f.print(lineNo);
  f.print(',');
  f.print(timestamp);
  for (uint8_t i = 0; i < count; i++) {
    f.print(',');
    if (hasT[i]) {
      dtostrf(temps[i], 0, 2, tBuf);
      f.print(tBuf);
    }
    f.print(',');
    if (hasH[i]) {
      dtostrf(hums[i], 0, 2, hBuf);
      f.print(hBuf);
    }
  }
  f.println();
  return true;
}

// SD card log action: open file, write header, add row
inline void logOnceHelper() {
  DateTime now = getNowSafe();
  setDailyFilename(now);
  formatTimestamp(now, tsBuf, sizeof(tsBuf));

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

  File f = SD.open(currentFileName, FILE_WRITE);
  if (!f) {
    Serial.println(F("[sd] open failed"));
  } else {
    writeHeaderIfEmpty(f);
    lineCounter++;
    writeCsvRecord(f, lineCounter, tsBuf, temps, hasT, hums, hasH, NUM_SENSORS);
    f.close();
  }
}

// Read a file from SD and send to Serial
inline void readFromSDByName(const char* fname) {
  File f = SD.open(fname, FILE_READ);
  if (!f) { Serial.println(F("Log file not found.")); return; }
  while (f.available()) Serial.write(f.read());
  f.close();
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
