#ifndef SENSOR_GLOBALS_H
#define SENSOR_GLOBALS_H

#include <RTClib.h>

#define MAX_SENSORS 6

extern uint8_t sensorPins[MAX_SENSORS];
extern const char *sensorLabels[MAX_SENSORS];
extern unsigned long sensorSeqDelays[MAX_SENSORS];
extern unsigned int NUM_SENSORS;
extern float lastTemps[MAX_SENSORS];
extern float lastHums[MAX_SENSORS];
extern bool  lastHasT[MAX_SENSORS];
extern bool  lastHasH[MAX_SENSORS];
extern DateTime lastReadTimes[MAX_SENSORS];

#endif
