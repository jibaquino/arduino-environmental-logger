#ifndef UTILS_H
#define UTILS_H

#include <RTClib.h>

inline void formatTimestamp(const DateTime& t, char* out, size_t outSize) {
  snprintf(out, outSize, "%04u-%02u-%02u %02u:%02u:%02u", t.year(), t.month(), t.day(), t.hour(), t.minute(), t.second());
}

#endif // UTILS_H
