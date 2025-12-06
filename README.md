# Environmental Logger – Arduino Project

## Overview

This project is an environmental data logger for Arduino-based systems featuring modular sensor and logging support. It uses DHT22 sensors, a DS3231 RTC, I2C LCD, and SD card for reliable environmental data collection. All configuration is explicit—sensor setup, labels, and per-sensor delays are directly visible and modifiable in the main sketch for full user control.

---

## Hardware Supported

- DHT22 (AM2302) Temperature/Humidity Sensors
- DS3231 Real-Time Clock (RTC)
- I2C LCD (LiquidCrystal_I2C compatible)
- SD Card Module (data logging)
- Arduino-compatible microcontroller

---

## Configuration

### 1. Sensor and Delay Setup

In `sketch_nov4a.ino`, you declare all sensors with clear configuration:

```cpp
Sensor sensor0 = initializeSensor(6, "MERCUR");
Sensor sensor1 = initializeSensor(7, "VENUS");
Sensor sensor2 = initializeSensor(8, "EARTH");
```

Modify pin numbers and labels as required.

Per-sensor polling delays and order are fully user-controlled:

```cpp
const unsigned long sensorSeqDelays[] = {5000, 10000, 15000}; // ms, per sensor
Sensor* sensorSeqPtrs[] = {&sensor0, &sensor1, &sensor2};     // order: MERCURY, VENUS, EARTH
```

**Polling is strictly sequential:**  
The logger waits for the first delay, reads/logs the first sensor, waits for the next delay, reads/logs the second, etc.—then repeats.  
This ensures logs follow a stepping schedule like:
- 08:00:00 MERCURY
- 08:00:05 VENUS
- 08:00:15 EARTH
- 08:00:30 MERCURY
- ...

### 2. SD Card

Specify the SD card CS pin (`SD_CS_PIN`, e.g., 10).  
SD is initialized at startup, and logs are written in CSV format with daily file rotation.

### 3. LCD Display

LCD address/size is set in `LcdDisplay.h`:

```cpp
#define LCD_ADDR 0x27
#define LCD_COLS 16
#define LCD_ROWS 2
```
The LCD automatically cycles through sensors for quick viewing.

### 4. RTC

No special configuration needed if you're using a DS3231 RTC.

---

## Adding Sensors

1. Add/init a new Sensor instance in `sketch_nov4a.ino` with your pin/label.
2. Add a pointer to it in `sensorSeqPtrs[]` and specify its delay in `sensorSeqDelays[]`.
3. Update LCD or logging order by adjusting pointer arrays.
4. Order, timing, and naming/labels are entirely under user control in the main sketch.

---

## Data Format

- CSV format, daily files
- Columns: line number, timestamp, label, pin, temperature, humidity

Example:
```
1,2025-12-06 08:00:00,MERCUR,6,24.3,41.2
2,2025-12-06 08:00:05,VENUS,7,23.1,42.7
3,2025-12-06 08:00:15,EARTH,8,25.7,43.0
```

---

## Serial Commands

The following serial commands are available (type commands in serial monitor and press ENTER):

- `F`  
  List all files on SD card.

- `R` or `R [date]`  
  Read a log file by date.  
  - Examples:  
    `R` (default: today)  
    `R 20251206` (read Dec 6, 2025)  
    `R 2025-12-06` (same, allowed formats: YYYYMMDD or YYYY-MM-DD)

- `C` or `C [date]`  
  Clear a log file by date.  
  - Examples:  
    `C` (clears today’s log)  
    `C 20251206`  
    `C 2025-12-06`

- `TYYYY-MM-DD hh:mm:ss`  
  Set the RTC date/time.  
  - Example:  
    `T2025-12-06 11:59:00`

**Notes:**  
- Commands are case-insensitive; whitespace before/after is ignored.
- Incorrect date/time format will show a help message.
- LCD interval can be set at runtime without changing the code.

---

## Troubleshooting

- If you see empty log fields, check sensor connections.
- SD must be formatted FAT/FAT32 and properly wired.
- RTC must run for logging timestamps.

---

## Dependencies

- Adafruit DHT Sensor Library
- Adafruit Unified Sensor
- RTClib
- LiquidCrystal_I2C

---

## License

MIT or compatible OSS license.
