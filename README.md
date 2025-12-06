# Environmental Logger – Arduino Project

## Overview

Environmental data logging for Arduino boards using DHT22 sensors, a DS3231 RTC, I2C LCD, and SD card. Highly memory-efficient: supports up to 6 sensors (AVR Uno/Nano RAM limit), modular design, sequential polling and logging, and fully customizable sensor hardware.

---

## Hardware Supported

- DHT22 (AM2302) Humidity/Temperature Sensors
- DS3231 Real-Time Clock (RTC)
- I2C LCD (LiquidCrystal_I2C compatible)
- SD Card Module
- Arduino-compatible microcontroller (Uno/Nano/Mega, etc.)

---

## RAM-Optimized Design

- **No global Sensor or DHT objects:** Only minimal per-sensor arrays (temp, hum, time) in RAM.
- **PROGMEM usage:** Sensor label strings stored in flash, not RAM.
- **Compact timestamps:** Stored as uint32_t Unix epoch seconds per sensor.
- **Validity flags:** `NAN` is used to mark invalid readings (saves extra bool arrays).
- **All wiring, delays, and sensor count:**
  - Edit `SensorGlobals.h` to add sensors (pins and labels).
  - Adjust `MAX_SENSORS` as needed.

---

## Configuration Example

**In `SensorGlobals.h`:**
```cpp
#define MAX_SENSORS 6

extern uint8_t sensorPins[MAX_SENSORS];
extern const char sensorLabels[MAX_SENSORS][7];
extern unsigned long sensorSeqDelays[MAX_SENSORS];
extern uint8_t NUM_SENSORS;
extern float lastTemps[MAX_SENSORS];
extern float lastHums[MAX_SENSORS];
extern uint32_t lastReadTimes[MAX_SENSORS];
```

**In `sketch_nov4a.ino`:**
```cpp
uint8_t sensorPins[MAX_SENSORS]   = {6, 7, 8, 9, 2, 3};
const char sensorLabels[MAX_SENSORS][7] PROGMEM = {"MERC", "VENS", "EARTH", "MARS", "JUPTR", "SATRN"};
unsigned long sensorSeqDelays[MAX_SENSORS] = {5000, 10000, 15000, 15000, 15000, 3000};
uint8_t NUM_SENSORS = 6;
float lastTemps[MAX_SENSORS] = {0};
float lastHums[MAX_SENSORS] = {0};
uint32_t lastReadTimes[MAX_SENSORS];
```

- Add/edit pins and sensor labels directly in flash.
- Delays (ms) and order are fully configurable.
- Add or remove sensors by adjusting MAX_SENSORS and arrays.

---

## How It Works

- **Polling:** Sensors are read sequentially with user-configurable delays. Each reading uses a stack-allocated DHT object, minimizing RAM.
- **Results:** Latest values are stored in per-sensor arrays; LCD display and serial/SD logs draw from these arrays.
- **Display:** LCD shows HH:mm:ss, temperature and humidity for each sensor in cycling order, using the readings' actual timestamps.
- **Logging:** Data is written to SD card in CSV format. All sensor labels are copied from PROGMEM and logged as regular strings.

---

## CSV Data Format

- Columns: no, timestamp, sensor label, pin, temperature, humidity

Example:
```
1,2025-12-06 13:30:00,MERC,6,24.3,41.2
2,2025-12-06 13:30:06,VENS,7,23.1,42.7
```

---

## Serial Commands

- `F` — List SD card files.
- `R [date]` — Read log by date (default: today).
- `C [date]` — Clear log by date.
- `TYYYY-MM-DD hh:mm:ss` — Set RTC date/time.

*Commands are case-insensitive. Dates: YYYYMMDD or YYYY-MM-DD.*

---

## Adding Sensors

1. Increase MAX_SENSORS if needed, update array initializations in both `SensorGlobals.h` and `.ino`.
2. Add new pin and 5-char label (truncate longer names).
3. Set custom polling delay as needed.

---

## Troubleshooting

- For RAM errors or resets: check MAX_SENSORS and reduce if needed.
- If LCD or logs show "--.--" or "NAN", check wiring, pin config, and power limits.
- Labels over 5 chars are truncated in the display and logs.

---

## Dependencies

- Adafruit DHT Sensor Library
- Adafruit Unified Sensor
- RTClib (by Adafruit)
- LiquidCrystal_I2C

---

## License

MIT or compatible OSS license.
