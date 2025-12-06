# File Reference

This document explains the purpose, main interfaces, and relationships of every source file and key asset in this repository.

---

## Arduino Source Files

- **sketch_nov4a.ino**  
  Main Arduino sketch. Initializes subsystems (serial, RTC, logger, LCD), configures sensors, and runs the main loop: sequentially polls sensors, logs results, updates display, and processes serial input.

### Header Files (Arduino Modules)

- **SensorGlobals.h**  
  Declares configuration arrays/constants (pins, labels, delays), and runtime data buffers for all sensors.

- **SensorManager.h**  
  Polls a DHT22 sensor on a given pin (stateless), checks reading validity, and returns temperature and humidity.

- **Logger.h**  
  Handles SD card initialization, file open/close, CSV-format logging with headers, per-day log file naming, reading/listing/clearing logs, and manages on-card line counters.

- **RtcHelper.h**  
  Provides DS3231 RTC initialization, safe reading (with software fallback), bus recovery, and utility functions for setting/getting the time, and fallback operation in case of hardware failure.

- **SerialCommands.h**  
  Serial command parser and dispatcher: supports `F` (list files), `R [date]` (read logs), `C [date]` (clear logs), and `T[datetime]` (set RTC), with robust input parsing and response.

- **LcdDisplay.h**  
  Manages the I2C 16x2 LCD display initialization and updates. Shows time, sensor name, pin, and readings (temperature/humidity) for each sensor in turn.

- **Utils.h**  
  Provides small utility function(s), currently for formatting a DateTime as a log/display timestamp.

---

## Python Utility

- **arduino_log_download.py**  
  Python script for Windows/macOS/Linux.  
  Connects to the Arduino over serial, requests a log file for a given date (by sending serial command), reads the CSV data, and saves it to the user's PC. Robust command-line and interactive usage.

---

## Other Files

- **README.md**  
  Introduction and overview. For technical usage and details, see the other markdown files in docs/.

- **LICENSE.md**  
  Project license—MIT.

- **CONTRIBUTING.md, SECURITY.md, SUPPORT.md**  
  Inform users that the project is provided as-is and not maintained.

- **.gitignore**  
  Raw and generated files to be ignored by git.

---

## Build Output

- **build/**  
  Auto-generated output from PyInstaller (if used to bundle Python scripts). Should not be version controlled.

- **serial_env/**  
  Optional Python virtual environment directory.
