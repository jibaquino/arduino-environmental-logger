# Sensor Configuration

This document explains how to configure the sensors—assign pins, set labels, adjust polling intervals, and change the number of data channels logged.

---

## Where to Configure

Sensor configuration is controlled by the following arrays, defined in both `sketch_nov4a.ino` and declared in `SensorGlobals.h`:

```cpp
#define MAX_SENSORS 6

extern uint8_t sensorPins[MAX_SENSORS];
extern const char sensorLabels[MAX_SENSORS][7];
extern unsigned long sensorSeqDelays[MAX_SENSORS];
extern uint8_t NUM_SENSORS;
```

## Editing the Configuration

- **Pin Numbers**:  
  The `sensorPins` array defines which Arduino I/O pin each DHT22 is connected to.
  ```cpp
  uint8_t sensorPins[MAX_SENSORS] = {6, 7, 8, 9, 2, 3};
  ```
  Change the numbers to your actual wiring.

- **Sensor Labels**:  
  Each label (a string of up to 5 characters, e.g., `"MERC"`, `"VENS"`) identifies a sensor in CSV logs and on the LCD.
  ```cpp
  const char sensorLabels[MAX_SENSORS][7] PROGMEM = {"MERC", "VENS", "EARTH", "MARS", "JUPTR", "SATRN"};
  ```
  Modify/replace them as you like.

- **Polling Delays**:  
  The `sensorSeqDelays` array (in milliseconds) sets the delay (pause) before each sensor's new reading.
  ```cpp
  unsigned long sensorSeqDelays[MAX_SENSORS] = {5000, 10000, 15000, 15000, 15000, 3000};
  ```
  Adjust these based on your desired frequency, sensor limitations, or power use.

- **Number of Sensors**:  
  Update `MAX_SENSORS` and `NUM_SENSORS` (the actual count of valid entries in the above arrays).
  ```cpp
  #define MAX_SENSORS 6
  uint8_t NUM_SENSORS = 6;
  ```

## Adding or Removing Sensors

1. Increase or decrease `MAX_SENSORS` and `NUM_SENSORS` as needed.
2. Add/remove entries in `sensorPins`, `sensorLabels`, and `sensorSeqDelays` accordingly.
3. Confirm you have enough free pins and your power supply supports all sensors.

## Memory Considerations

- All data arrays are statically allocated up to `MAX_SENSORS`; avoid making this extremely large on boards with limited RAM (Uno/Nano: 2 KB SRAM).
- Sensor labels are stored in program flash (PROGMEM) to save RAM.

## Related Files

- `SensorGlobals.h` – declares arrays and config constants.
- `sketch_nov4a.ino` – defines (populates) the actual values.

See [Hardware.md](Hardware.md) for a wiring overview.
