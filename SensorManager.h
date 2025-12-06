#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include "DHT.h"
#include <Adafruit_Sensor.h>
#include <Arduino.h>

 // Configuration constants for sensors
#define DHTTYPE DHT22
const uint8_t DHT_PINS[] = { 6, 7, 8 }; // Adjust for your setup
const char* DHT_LABELS[] = { "MERCUR", "VENUS", "EARTH" }; // Per-sensor label, max 6 chars, pad with spaces if shorter
const unsigned long DHT_DELAYS[] = { 5000, 10000, 15000 }; // Per-sensor delay in ms, must match NUM_SENSORS
const uint8_t NUM_SENSORS = sizeof(DHT_PINS) / sizeof(DHT_PINS[0]);
static_assert(sizeof(DHT_LABELS)/sizeof(DHT_LABELS[0]) == NUM_SENSORS, "DHT_LABELS must match DHT_PINS");
static_assert(sizeof(DHT_DELAYS)/sizeof(DHT_DELAYS[0]) == NUM_SENSORS, "DHT_DELAYS must match DHT_PINS");

  // Global sensor objects and cached readings
extern DHT dht0;
extern DHT dht1;
extern DHT dht2;
extern DHT* dhts[NUM_SENSORS];
extern float lastTemps[NUM_SENSORS];
extern float lastHums[NUM_SENSORS];
extern bool lastHasT[NUM_SENSORS];
extern bool lastHasH[NUM_SENSORS];
// Track read failures per sensor for sanity checks
extern uint8_t dhtFailedCount[NUM_SENSORS]; // Add in .ino: uint8_t dhtFailedCount[NUM_SENSORS] = {0};
#define DHT_MAX_FAILS 3

 // Call in setup to initialize DHTs
inline void sensorManagerInit() {
  dht0 = DHT(DHT_PINS[0], DHTTYPE);
  dht1 = DHT(DHT_PINS[1], DHTTYPE);
  dht2 = DHT(DHT_PINS[2], DHTTYPE);
  dhts[0] = &dht0;
  dhts[1] = &dht1;
  dhts[2] = &dht2;
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    dhts[i]->begin();
    lastTemps[i] = 0.0f;
    lastHums[i]  = 0.0f;
    lastHasT[i]  = false;
    lastHasH[i]  = false;
    dhtFailedCount[i] = 0;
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

// New: Read a single sensor by index, with simple failure count/lockout logic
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
  // Track failure or success for diagnostics, but do not lock out retries
  if (ht || hh) {
    dhtFailedCount[idx] = 0; // Success: reset fail count
  } else {
    dhtFailedCount[idx]++;
  }
}

#endif // SENSOR_MANAGER_H
