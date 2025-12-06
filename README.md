# Environmental Logger – Arduino Project

## Overview

This project is a robust environmental logger using DHT22 sensors, DS3231 RTC, LCD, and SD card logging, designed for Arduino-compatible microcontrollers. Its modular codebase allows users to configure the number of sensors, per-sensor delays, display parameters, and more for reliable and efficient environmental monitoring.

---

## Hardware Supported

- **DHT22 (AM2302) Temperature/Humidity Sensors**
- **DS3231 Real-Time Clock (RTC)**
- **I2C LCD (LiquidCrystal_I2C)**
- **SD Card Module** (for data logging)
- **Arduino-compatible MCU**

---

## Configuration Guide

### 1. Pin and Sensor Configuration

Edit `SensorManager.h` to match your wiring and requirements:

- **Sensor Pins:**  
  List the digital pins to which your DHT sensors are connected:
  ```cpp
  const uint8_t DHT_PINS[] = { 6, 7 }; // Example: pin 6 and pin 7
  ```
- **Sensor Labels:**  
  For display/logging, assign a label per sensor (max 6 chars each):
  ```cpp
  const char* DHT_LABELS[] = { "MERCUR", "VENUS" };
  ```
- **Delays Between Each Sensor:**  
  Set individual sensor reading intervals (milliseconds):
  ```cpp
  const unsigned long DHT_DELAYS[] = { 5000, 10000 }; // Sensor 0 = 5s, Sensor 1 = 10s
  ```
- **Sensor Type:**  
  By default:  
  ```cpp
  #define DHTTYPE DHT22
  ```
  Change as needed (DHT11, DHT21, DHT22 supported).

- **SENSOR COUNT:**  
  Automatically computed based on `DHT_PINS` (no manual changes needed).

> ⚠️ When adding a sensor:  
> - Add its pin number to `DHT_PINS`.  
> - Add its label to `DHT_LABELS` and delay to `DHT_DELAYS`.
> - In `sketch_nov4a.ino` and `SensorManager.h`, add a corresponding `DHT` object and pointer to the `dhts` array, e.g.,
>   ```cpp
>   DHT dht2(DHT_PINS[2], DHTTYPE);
>   DHT* dhts[3] = { &dht0, &dht1, &dht2 };
>   ```
> - Add `extern DHT dht2;` and update the arrays in headers and main sketch as required.
>
> The number of sensors supported is set at compile time.

---

### 2. SD Card Setup

- Define your SD card CS pin (typically pin 10 on UNO, some Mega/Nano variants use 4/8):
  ```cpp
  #define SD_CS_PIN 10
  ```
  (Set in either a config section or directly in `sketch_nov4a.ino`.)

- SD card is initialized at startup. Errors are shown on serial and LCD if initialization fails.

---

### 3. LCD Display

- LCD address, columns, and rows editable as macros or LCD object construction:
  ```cpp
  #define LCD_ADDR 0x27
  #define LCD_COLS 16
  #define LCD_ROWS 2
  ```
- LCD cycles through sensor display with switch interval set in code.

---

### 4. RTC

- No special configuration required if using DS3231.
- Time is automatically retrieved and used for timestamping data logs.

---

## Adding a New Sensor (Step-by-Step)

1. **Add Pin:** Append to `DHT_PINS` in `SensorManager.h`.
2. **Add Label:** Append to `DHT_LABELS` (same order).
3. **Add Delay:** Append to `DHT_DELAYS` (same order).
4. **Create DHT Object and Pointer:**  
   In `sketch_nov4a.ino` and `SensorManager.h`:
   ```cpp
   DHT dht2(DHT_PINS[2], DHTTYPE);
   DHT* dhts[3] = { &dht0, &dht1, &dht2 };
   ```
   Update `NUM_SENSORS` if static elsewhere (usually automatic).
5. **Add extern Declaration:**  
   In `SensorManager.h`, add
   ```cpp
   extern DHT dht2;
   ```
6. **Double-check Arrays:**  
   Arrays for last temperatures, humidities, and failure counts must also expand to new sensor count.

---

## Data Logging Format

- Each sensor’s data is saved with a timestamp in CSV format.
- File is named daily based on RTC for easy data management.

---

## Troubleshooting

- If sensor readings are invalid, check pins and sensor type.
- SD card must be formatted (FAT/FAT32) and properly inserted.

---

## Technical Notes

- No dynamic memory allocation is used for DHT sensors (for reliability).
- Add more sensors by statically declaring each `DHT` object and adding its pointer to `dhts[]`.
- All configuration arrays (`PINS`, `LABELS`, `DELAYS`) must always match in length or compilation will fail.
- The project is modular: SensorManager for sensors, Logger for data, SerialCommands for CLI, etc.

---

## Dependencies

- [Adafruit DHT Sensor Library](https://github.com/adafruit/DHT-sensor-library)
- [Adafruit Unified Sensor](https://github.com/adafruit/Adafruit_Sensor)
- [RTClib](https://github.com/adafruit/RTClib)
- [LiquidCrystal_I2C](https://github.com/johnrickman/LiquidCrystal_I2C)

---

## Serial Commands

- The sketch supports serial commands for control (see `SerialCommands.h`).

---

## License

MIT or compatible open-source license. Attribution appreciated.
