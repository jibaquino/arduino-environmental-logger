#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include "DHT.h"
#include <Adafruit_Sensor.h>
#include <Arduino.h>
#include <RTClib.h>

#define DHTTYPE DHT22

struct Sensor {
    DHT dht;
    float lastTemp;
    float lastHum;
    bool lastHasT;
    bool lastHasH;
    uint8_t failCount;
    const char* label;
    uint8_t pin;
    DateTime lastReadTime;
};

inline Sensor initializeSensor(uint8_t pin, const char* label) {
    Sensor s = { DHT(pin, DHTTYPE), 0.0f, 0.0f, false, false, 0, label, pin };
    s.dht.begin();
    return s;
}

inline void readSensor(Sensor &sensor) {
    float h = sensor.dht.readHumidity();
    float t = sensor.dht.readTemperature();
    bool ht = !isnan(t);
    bool hh = !isnan(h);
    sensor.lastTemp = ht ? t : 0.0f;
    sensor.lastHum  = hh ? h : 0.0f;
    sensor.lastHasT = ht;
    sensor.lastHasH = hh;
    if (ht || hh) {
        sensor.failCount = 0;
    } else {
        sensor.failCount++;
    }
}

#endif // SENSOR_MANAGER_H
