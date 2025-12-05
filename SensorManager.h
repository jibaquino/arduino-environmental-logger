#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include "DHT.h"
#include <Adafruit_Sensor.h>
#include <Arduino.h>

// Configuration constants for sensors
#define DHTTYPE DHT22
const uint8_t DHT_PINS[] = { 6, 6, 6 }; // Adjust for your setup
const uint8_t NUM_SENSORS = sizeof(DHT_PINS) / sizeof(DHT_PINS[0]);

// Global sensor pointers and cached readings
extern DHT* dhts[NUM_SENSORS];
extern float lastTemps[NUM_SENSORS];
extern float lastHums[NUM_SENSORS];
extern bool lastHasT[NUM_SENSORS];
extern bool lastHasH[NUM_SENSORS];

// Call in setup to initialize DHTs
inline void sensorManagerInit() {
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    dhts[i] = new DHT(DHT_PINS[i], DHTTYPE);
    dhts[i]->begin();
    lastTemps[i] = 0.0f;
    lastHums[i]  = 0.0f;
    lastHasT[i]  = false;
    lastHasH[i]  = false;
  }
}

inline void readAllSensors(float temps[], float hums[], bool hasT[], bool hasH[]) {
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    float h = dhts[i]->readHumidity();
    float t = dhts[i]->readTemperature();
    bool ht = !isnan(t);
    bool hh = !isnan(h);
    temps[i] = ht ? t : 0.0f;
    hums[i]  = hh ? h : 0.0f;
    hasT[i]  = ht;
    hasH[i]  = hh;
  }
}

// New: Read a single sensor by index, update only the arrays for that index
inline void readSensorAt(uint8_t idx, float temps[], float hums[], bool hasT[], bool hasH[]) {
  if (idx >= NUM_SENSORS) return;
  float h = dhts[idx]->readHumidity();
  float t = dhts[idx]->readTemperature();
  bool ht = !isnan(t);
  bool hh = !isnan(h);
  temps[idx] = ht ? t : 0.0f;
  hums[idx]  = hh ? h : 0.0f;
  hasT[idx]  = ht;
  hasH[idx]  = hh;
}

#endif // SENSOR_MANAGER_H
