# Software Architecture

This document covers the high-level structure and control flow of the Arduino environmental logger firmware.

---

## Overview

- **Modular Organization:** Project source code is divided into logical modules via `.h` files.  
- **Main Responsibilities:** Initialize all subsystems, manage sensor polling/sampling, log to SD card, handle serial commands, update LCD.

## Initialization (setup)

On power-up or reset, the following occurs:
1. **Serial Subsystem:**  
   Initializes UART, starts at 9600 baud for PC communication.

2. **RTC Subsystem:**  
   Attempts to initialize DS3231; if hardware or I2C fails, will use a software timer as fallback.

3. **Logger Subsystem:**  
   Tests SD card, prepares log file for today, sets line counter.

4. **LCD Subsystem:**  
   Clears, runs startup message, and gets ready for sensor value cycling.

5. **Stabilization Delay:**  
   Allows DHT sensors to settle before data acquisition.

## Main Loop

The program's infinite loop (`loop()`) does three main things:
- **1. Process Serial Commands**  
  Listens for serial input (via USB/Serial) and dispatches supported commands (`F`, `R`, `C`, `T`).

- **2. Poll/Log Sensor Data**  
  Uses a scheduling mechanism—each sensor is polled according to its configured delay, the latest value and timestamp are stored, then a new log entry is appended on the SD card.

- **3. LCD Display Cycling**  
  Every few seconds, shows the most recent reading for each sensor in turn (pin, label, time, temp, humidity).

## Data Management

- Data for each sensor (labels, pins, values, timestamps) is held in statically allocated arrays for memory efficiency.
- Sensor labels are stored in program flash, not RAM, to maximize free memory.
- Bad readings are logged as NaN (Not a Number) instead of using separate flags, to conserve array space.

## Error Handling and Fallbacks

- If the RTC is unavailable, the firmware falls back to tracking elapsed time since boot (less accurate).
- If SD card fails, error is reported over serial and no data is stored, but normal operation continues.

## File Structure

- All functionality beyond the main loop is factored into modules:
  - SerialCommands.h – command input parsing and dispatch
  - Logger.h – log file IO, headers, counters
  - SensorManager.h – single-sensor polling interface
  - LcdDisplay.h – display update logic
  - RtcHelper.h – robust timekeeping and fallback operation
  - Utils.h – timestamp formatting
  - SensorGlobals.h – configuration arrays and external buffers

---

See [FileReference.md](FileReference.md) for a file-by-file mapping.
