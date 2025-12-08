#ifndef RTCHelper_H
#define RTCHelper_H

#include <RTClib.h>
#include <Wire.h>
#include <Arduino.h>
#include "Utils.h"

inline RTC_DS3231& getRtc() { static RTC_DS3231 rtc; return rtc; }
inline bool& getRtcOk() { static bool rtcOk = false; return rtcOk; }
inline unsigned long& getFallbackStartMs() { static unsigned long fallbackStartMs = 0; return fallbackStartMs; }
inline uint32_t& getFallbackEpoch() { static uint32_t fallbackEpoch = 0; return fallbackEpoch; }

#if defined(__AVR_ATmega328P__) || defined(__AVR_ATmega168__)
  #define PIN_SDA A4
  #define PIN_SCL A5
#endif

inline void recoverI2CBus() {
  Wire.end();
  #if defined(PIN_SDA) && defined(PIN_SCL)
    pinMode(PIN_SDA, INPUT_PULLUP);
    pinMode(PIN_SCL, OUTPUT);
    if (digitalRead(PIN_SDA) == LOW) {
      for (uint8_t i = 0; i < 9; i++) {
        digitalWrite(PIN_SCL, HIGH); delayMicroseconds(5);
        digitalWrite(PIN_SCL, LOW);  delayMicroseconds(5);
        if (digitalRead(PIN_SDA) == HIGH) break;
      }
    }
    digitalWrite(PIN_SCL, HIGH);
    delayMicroseconds(5);
  #endif
  Wire.begin();
  Wire.setClock(100000);
}

inline void initRtcSubsystem() {
  auto& rtc = getRtc();
  auto& rtcOk = getRtcOk();
  auto& fallbackStartMs = getFallbackStartMs();
  auto& fallbackEpoch = getFallbackEpoch();
  Wire.begin();
  Wire.setClock(100000);
  rtcOk = rtc.begin();
  if (!rtcOk) {
    recoverI2CBus();
    rtcOk = rtc.begin();
  }
  fallbackStartMs = millis();
  if (rtcOk) {
    DateTime now = rtc.now();
    fallbackEpoch = now.unixtime();
  } else {
    fallbackEpoch = DateTime(2000, 1, 1, 0, 0, 0).unixtime();
  }
}

inline DateTime getNowSafe() {
  auto& rtc = getRtc();
  auto& rtcOk = getRtcOk();
  auto& fallbackStartMs = getFallbackStartMs();
  auto& fallbackEpoch = getFallbackEpoch();
  if (rtcOk) {
    return rtc.now();
  }
  uint32_t elapsed = (millis() - fallbackStartMs) / 1000;
  return DateTime(fallbackEpoch + elapsed);
}

inline bool setRtcFromString(const char* s) {
  auto& rtc = getRtc();
  auto& rtcOk = getRtcOk();
  auto& fallbackStartMs = getFallbackStartMs();
  auto& fallbackEpoch = getFallbackEpoch();
  int Y, M, D, h, m, s2;
  if (sscanf(s, "%d-%d-%d %d:%d:%d", &Y, &M, &D, &h, &m, &s2) == 6) {
    rtc.adjust(DateTime(Y, M, D, h, m, s2));
    rtcOk = rtc.begin();
    fallbackStartMs = millis();
    fallbackEpoch = DateTime(Y, M, D, h, m, s2).unixtime();
    return true;
  }
  return false;
}

#endif // RTCHelper_H
