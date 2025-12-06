#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include "DHT.h"
#include <Adafruit_Sensor.h>
#include <Arduino.h>
#include <RTClib.h>

#define DHTTYPE DHT22

inline void readSensorByPin(uint8_t pin, float* outTemp, float* outHum, bool* outHasT, bool* outHasH) {
    DHT dht(pin, DHTTYPE);
    dht.begin();
    float h = dht.readHumidity();
    float t = dht.readTemperature();
    *outHasT = !isnan(t);
    *outHasH = !isnan(h);
    *outTemp = *outHasT ? t : 0.0f;
    *outHum  = *outHasH ? h : 0.0f;
}

#endif // SENSOR_MANAGER_H
