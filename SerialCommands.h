#ifndef SERIAL_COMMANDS_H
#define SERIAL_COMMANDS_H

#include <Arduino.h>
#include <ctype.h>
#include <string.h>
#include "Logger.h"
#include "RtcHelper.h"
#include "LcdDisplay.h"

// Parse date string ("", "YYYYMMDD", "YYYY-MM-DD") to filename
inline bool parseDateToFilename(const char* s, char* out, size_t outSize) {
  if (!s) return false;
  while (*s == ' ' || *s == '\t') s++;
  if (*s == '\0') {
    DateTime now = getNowSafe();
    snprintf(out, outSize, "%04u%02u%02u.csv", now.year(), now.month(), now.day());
    return true;
  }
  char d[9];
  uint8_t j = 0;
  for (uint8_t i = 0; s[i] && j < 8; i++) {
    if (s[i] >= '0' && s[i] <= '9') d[j++] = s[i];
  }
  d[j] = 0;
  if (j != 8) return false;
  for (uint8_t i = 0; i < 8; i++) if (d[i] < '0' || d[i] > '9') return false;
  snprintf(out, outSize, "%c%c%c%c%c%c%c%c.csv", d[0], d[1], d[2], d[3], d[4], d[5], d[6], d[7]);
  return true;
}

inline void checkSerialInput() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') continue;
    c = toupper(c);
    switch (c) {
      case 'F': {
        // List all SD files
        listFilesOnSD();
        break;
      }
      case 'R': {
        // Read file
        char buf[32]; uint8_t idx = 0;
        unsigned long start = millis();
        while (idx < sizeof(buf)-1 && millis() - start < 500) {
          if (Serial.available()) {
            char ch = Serial.read();
            if (ch == '\n' || ch == '\r') break;
            buf[idx++] = ch;
          }
        }
        buf[idx] = 0;
        char fname[16];
        if (parseDateToFilename(buf, fname, sizeof(fname))) {
          readFromSDByName(fname);
        } else {
          Serial.println(F("Bad date. Use: R or R YYYYMMDD or R YYYY-MM-DD"));
        }
        break;
      }
      case 'C': {
        // Clear file
        char buf[32]; uint8_t idx = 0;
        unsigned long start = millis();
        while (idx < sizeof(buf)-1 && millis() - start < 500) {
          if (Serial.available()) {
            char ch = Serial.read();
            if (ch == '\n' || ch == '\r') break;
            buf[idx++] = ch;
          }
        }
        buf[idx] = 0;
        char fname[16];
        if (buf[0] == 0) {
          DateTime now = getNowSafe();
          setDailyFilename(now);
          strncpy(fname, currentFileName, sizeof(fname));
          fname[sizeof(fname)-1] = 0;
          clearFromSDByName(fname);
        } else if (parseDateToFilename(buf, fname, sizeof(fname))) {
          clearFromSDByName(fname);
        } else {
          Serial.println(F("Bad date. Use: C or C YYYYMMDD or C YYYY-MM-DD"));
        }
        break;
      }
      case 'L': {
        logOnceHelper();
        break;
      }
      case 'T': {
        char buf[32]; uint8_t idx = 0;
        unsigned long start = millis();
        while (idx < sizeof(buf)-1 && millis() - start < 500) {
          if (Serial.available()) {
            char ch = Serial.read();
            if (ch == '\n' || ch == '\r') break;
            buf[idx++] = ch;
          }
        }
        buf[idx] = 0;
        if (setRtcFromString(buf)) {
          Serial.println(F("RTC set."));
          rtcOk = true;
        } else {
          Serial.println(F("Bad time. Use: TYYYY-MM-DD hh:mm:ss"));
        }
        break;
      }
      case 'I': {
        char buf[16]; uint8_t idx = 0;
        unsigned long start = millis();
        while (idx < sizeof(buf)-1 && millis() - start < 500) {
          if (Serial.available()) {
            char ch = Serial.read();
            if (ch == '\n' || ch == '\r') break;
            buf[idx++] = ch;
          }
        }
        buf[idx] = 0;
        char* p = buf;
        while (*p == ' ' || *p == '\t') p++;
        int secs = atoi(p);
        if (secs < 1) secs = 1;
        lcdCycleMs = (unsigned long)secs * 1000UL;
        Serial.print(F("LCD cycle set to "));
        Serial.print(secs);
        Serial.println(F("s"));
        break;
      }
      default:
        Serial.println(F("Commands: F, R[ date], C[ date], L, TYYYY-MM-DD hh:mm:ss, I <seconds>"));
        Serial.println(F("F = list files, date formats: YYYYMMDD or YYYY-MM-DD"));
        break;
    }
  }
}

#endif // SERIAL_COMMANDS_H
