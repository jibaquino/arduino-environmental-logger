# LCD Display

This document explains how sensor readings and logs are visually presented using the 16x2 I2C LCD.

---

## Overview

- **Type:** Standard 16x2 I2C LCD (LiquidCrystal_I2C compatible)
- **Presentation:** Two rows—top for time and temperature, bottom for pin, sensor label, and humidity
- **Cycling:** Each sensor is shown in turn for a few seconds (customizable in `sketch_nov4a.ino`)

## Data Displayed

### Top Row

```
HH:mm:ss T<temp>C
```
- *Current time* (from RTC or fallback)
- *Temperature* for selected sensor, e.g., `24.35C`. Shows `--.--` if unavailable.

### Bottom Row

```
ppLLLL RHhh.hh%
```
- *Pin number* of current sensor (2 digits, zero padded if < 10)
- *Sensor Label* (right-aligned, max 5 chars; e.g., "MERC ", " MARS")
- *Humidity* as `RH<percent>%` (e.g., `RH41.25%`); `RH--.--%` if invalid

All fields are padded or truncated to fit the display.

### Cycling

- Every `lcdCycleMs` milliseconds, moves to the next sensor (`const unsigned long lcdCycleMs = 3000;`).
- Sensors cycle in configured order.

## On Startup

- Shows project name.
- Brief "Starting..." message before clearing.

## Example

```
13:30:06 T24.33C
06MERC RH41.25%
```

## Related Files

- `LcdDisplay.h` — formatting, label truncation, value checking, etc.
- `sketch_nov4a.ino` — cycling logic, sensor selection arrays.
