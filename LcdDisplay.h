#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

#include <LiquidCrystal_I2C.h>
#include "SensorManager.h"
#include "RtcHelper.h"
#include "Utils.h"
#include <Arduino.h>

#define LCD_ADDR 0x27
#define LCD_COLS 16
#define LCD_ROWS 2

inline LiquidCrystal_I2C& getLcd() { static LiquidCrystal_I2C lcd(LCD_ADDR, LCD_COLS, LCD_ROWS); return lcd; }
extern char tBuf[10];
extern char hBuf[10];

inline void initLcdSubsystem() {
  LiquidCrystal_I2C& lcd = getLcd();
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.print(F("Env Logger"));
  lcd.setCursor(0, 1);
  lcd.print(F("Starting..."));
  delay(300);
  lcd.clear();
}

/*
printLcdFor now expects an index, with arrays defined in the .ino:

- sensorPins[]
- sensorLabels[]
- lastReadTimes[]
- lastTemps[]
- lastHasT[]
- lastHums[]
- lastHasH[]
(You can use 'extern' to provide them here if you want true modularity, or just prototype with idx param.)
*/

#include "SensorGlobals.h"

inline void printLcdFor(uint8_t idx) {

  LiquidCrystal_I2C& lcd = getLcd();
  DateTime ts = lastReadTimes[idx];

  // Format label: max 5 chars (fetch from PROGMEM)
  char labelBuf[6];
  strncpy_P(labelBuf, sensorLabels[idx], 5);
  labelBuf[5] = '\0';

  // Line 1: HH:mm:ss Txx.xxC
  char tb[10];
  if (!isnan(lastTemps[idx])) dtostrf(lastTemps[idx], 0, 2, tb); else strcpy(tb, "--.--");
  char line1[LCD_COLS + 1];
  uint32_t ts_epoch = lastReadTimes[idx];
  uint8_t h = 0, m = 0, s = 0;
  if (ts_epoch) {
    DateTime ts(ts_epoch);
    h = ts.hour();
    m = ts.minute();
    s = ts.second();
  }
  snprintf(line1, sizeof(line1), "%02u:%02u:%02u T%sC", h, m, s, tb);

  // Line 2: 02R1LMA RH99.20%
  char labelFixed[6];
  size_t labelLen = strlen(labelBuf);
  memset(labelFixed, ' ', 5);
  memcpy(labelFixed + (5 - labelLen), labelBuf, labelLen);
  labelFixed[5] = '\0';

  char hb[10], rhOut[12];
  if (!isnan(lastHums[idx])) {
    if ((int)(lastHums[idx] + 0.05) >= 100) {
      strcpy(hb, "100.0");
      snprintf(rhOut, sizeof(rhOut), "RH%s%%", hb);
    } else {
      dtostrf(lastHums[idx], 6, 2, hb);
      char* firstDigit = hb;
      while (*firstDigit == ' ') firstDigit++;
      snprintf(rhOut, sizeof(rhOut), "RH%.5s%%", firstDigit);
    }
  } else {
    snprintf(rhOut, sizeof(rhOut), "RH--.--%%");
  }

  char line2[LCD_COLS + 1];
  snprintf(line2, sizeof(line2), "%02u%s %s", sensorPins[idx], labelFixed, rhOut);

  int len1 = strnlen(line1, sizeof(line1));
  for (int i = len1; i < LCD_COLS; i++) line1[i] = ' ';
  line1[LCD_COLS] = '\0';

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

#endif // LCD_DISPLAY_H
