# Arduino Environmental Logger

This project is a resilient Arduino data logger for temperature and humidity, designed for minimal SRAM usage and robust operation even if the RTC or I2C bus fails. Readings are logged to an SD card in daily CSV files and displayed on an I2C LCD.

## Features

- Logs temperature and humidity from DHT22 sensors at configurable intervals.
- Resilient real-time clock: falls back to internal millis timing if RTC/I2C fails, auto-recovers.
- Data logged to SD card in CSV, with line number and timestamp.
- 16x2 LCD cycles through sensor readings and shows time and free RAM.
- Serial commands for file management, logging, configuration, and clock setting.

---

## Hardware Connections

| Component        | Arduino Pin(s)           | Notes                              |
|------------------|-------------------------|-------------------------------------|
| DHT22 Sensor(s)  | Set in `DHT_PINS[]`     | Default: Pin 6                     |
| SD Card Module   | CS: 10 (default)        | SPI, uses D10–D13                  |
| RTC (DS3231)     | I2C: SDA=A4, SCL=A5     | Uno/Nano default                   |
| LCD 16x2 (I2C)   | I2C addr: 0x27 or 0x3F  | Set in `LcdDisplay.h`              |

---

## Software Setup

### Prerequisites
- Arduino IDE **or** VSCode + Arduino extension.
- Install libraries: DHT sensor library, Adafruit_Sensor, RTClib, SD, LiquidCrystal_I2C.

### Sketch Files
- Place all project files (.ino and .h) inside a folder named `sketch_nov4a`.
- Open `sketch_nov4a.ino`. The code is fully modularized for clarity.

---

## Configuration

### 1. Sensor Pins
To change DHT sensor pins or add more sensors:

- Edit `DHT_PINS[]` in `SensorManager.h`:
  ```cpp
  const uint8_t DHT_PINS[] = { 6, 7 }; // Example: Add pin 7 for second sensor
  ```
- Set `NUM_SENSORS` automatically by the array size.

### 2. SD Card CS Pin
- Edit in `Logger.h`:
  ```cpp
  #define SD_CS_PIN 10 // Change if your SD module uses another pin
  ```

### 3. LCD I2C Address
- Edit in `LcdDisplay.h`:
  ```cpp
  #define LCD_ADDR 0x27 // Use 0x3F if your LCD's address is 0x3F
  ```

### 4. Logging Interval
- In `sketch_nov4a.ino`, set:
  ```cpp
  const unsigned long LOG_INTERVAL_MS = 300000; // 5 minutes (in ms)
  ```

### 5. LCD Cycle Interval
- Default: 3 seconds (in ms)
  ```cpp
  unsigned long lcdCycleMs = 3000;
  ```
- Set at runtime via serial command (see below).

---

## Usage

### Uploading
- Select your Arduino board and port.
- Upload as a standard sketch.

### Serial Commands

Connect at 9600 baud to the Arduino Serial Monitor or another terminal. Supported commands:

- **R [YYYYMMDD|YYYY-MM-DD]**  
  Read today's (or specific date's) CSV log from SD.
- **C [YYYYMMDD|YYYY-MM-DD]**  
  Clear today's (or specific date's) CSV log file and reset line count.
- **L**  
  Log a single reading immediately.
- **TYYYY-MM-DD hh:mm:ss**  
  Set the RTC clock (for example: `T2025-12-05 15:48:00`).
- **I \<seconds\>**  
  Set how many seconds between sensor displays on LCD (minimum 1 second, maximum any int).

Any other input prints the help message.

---

## Extending/Customizing

- Add sensors by expanding `DHT_PINS[]`.
- Adapt for more sensor types by extending `SensorManager.h`.
- Adjust CSV/timestamp formatting via `Utils.h` or `Logger.h`.

---

## Troubleshooting

- If the Arduino IDE or VSCode shows "header file not found" for core libraries, ensure the Arduino extension and all libraries are installed.
- To silence C++ extension squiggles, see project documentation for `.vscode/settings.json` hints or use the Arduino extension for best results.
- Check all wiring and I2C addresses for your specific hardware modules.

---

## License

Open source, MIT. See code headers for details.
