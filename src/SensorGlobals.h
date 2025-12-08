#ifndef SENSOR_GLOBALS_H
#define SENSOR_GLOBALS_H

#include <RTClib.h>

#define MAX_SENSORS 6

extern uint8_t sensorPins[MAX_SENSORS];
#include <avr/pgmspace.h>
extern const char sensorLabels[][7];
extern unsigned long sensorSeqDelays[MAX_SENSORS];
extern uint8_t NUM_SENSORS;
extern float lastTemps[MAX_SENSORS];
extern float lastHums[MAX_SENSORS];
extern bool  lastHasT[MAX_SENSORS];
extern bool  lastHasH[MAX_SENSORS];
extern uint32_t lastReadTimes[MAX_SENSORS];

#endif
