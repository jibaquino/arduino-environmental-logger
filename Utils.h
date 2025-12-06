#ifndef UTILS_H
#define UTILS_H

#include "SensorManager.h"
#include <Arduino.h>
#include <RTClib.h>

// Returns free SRAM (for diagnostics/debug)
inline int freeRam() {
    extern int __heap_start, *__brkval;
    int v;
    return (int) &v - (__brkval == 0 ? (int) &__heap_start : (int) __brkval);
}

// Formats a DateTime as "YYYY-MM-DD HH:MM:SS"
inline void formatTimestamp(const DateTime& t, char* out, size_t outSize) {
  snprintf(out, outSize, "%04u-%02u-%02u %02u:%02u:%02u", t.year(), t.month(), t.day(), t.hour(), t.minute(), t.second());
}

#endif // UTILS_H
