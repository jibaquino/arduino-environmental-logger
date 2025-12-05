#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

#include <LiquidCrystal_I2C.h>
#include "SensorManager.h"
#include "RtcHelper.h"
#include "Utils.h"
#include <Arduino.h>

#define LCD_ADDR 0x27 // Change to 0x3F if your display uses that address
#define LCD_COLS 16
#define LCD_ROWS 2

// LCD object and cycling state (must be defined in main)
extern LiquidCrystal_I2C lcd;
extern uint8_t lcdSensorIndex;
extern unsigned long lastLcdMs;
extern unsigned long lcdCycleMs;

// Buffer for formatting strings
extern char tBuf[10];
extern char hBuf[10];

// Call in setup to initialize LCD
inline void lcdInit() {
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.print(F("Env Logger"));
  lcd.setCursor(0, 1);
  lcd.print(F("Starting..."));
  delay(300);
  lcd.clear();
}

// Print one sensor's readings on the LCD
inline void printLcdFor(uint8_t idx) {
  if (idx >= NUM_SENSORS) idx = 0;
  DateTime now = getNowSafe();

  // Line 1: "S%02u HH:MM:SS RRR"
  char line1[LCD_COLS + 1];
  uint8_t pinNum = DHT_PINS[idx];
  int ram = freeRam();
  if (ram < 0)   ram = 0;
  if (ram > 999) ram = 999;
  snprintf(line1, sizeof(line1), "S%02u %02u:%02u:%02u %03u",
           pinNum, now.hour(), now.minute(), now.second(), ram);

  // Line 2: "Txx.xxC RHyy.yy%"
  char line2[LCD_COLS + 1];
  char tb[10], hb[10];
  if (lastHasT[idx]) dtostrf(lastTemps[idx], 0, 2, tb); else strcpy(tb, "--.--");
  if (lastHasH[idx]) dtostrf(lastHums[idx], 0, 2, hb); else strcpy(hb, "--.--");
  snprintf(line2, sizeof(line2), "T%sC RH%s%%", tb, hb);
  int len2 = strnlen(line2, sizeof(line2));
  for (int i = len2; i < LCD_COLS; i++) line2[i] = ' ';
  line2[LCD_COLS] = '\0';

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1);
  delay(5);
  lcd.setCursor(0, 1);
  lcd.print(line2);
  delay(5);
}

// Cycles to the next sensor (non-blocking, call in loop)
inline void lcdCycleIfNeeded() {
  unsigned long nowMs = millis();
  if (nowMs - lastLcdMs >= lcdCycleMs) {
    lastLcdMs = nowMs;
    lcdSensorIndex = (lcdSensorIndex + 1) % NUM_SENSORS;
    printLcdFor(lcdSensorIndex);
  }
}

#endif // LCD_DISPLAY_H
