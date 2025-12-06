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

inline void printLcdFor(const Sensor* sensor) {
  LiquidCrystal_I2C& lcd = getLcd();
  DateTime now = getNowSafe();

  char label[7];
  strncpy(label, sensor->label, 6);
  size_t labellen = strlen(label);
  for (size_t i = labellen; i < 6; i++) label[i] = ' ';
  label[6] = '\0';

  char line1[LCD_COLS + 1];
  snprintf(line1, sizeof(line1), "%s P%02u %02u:%02u", label, sensor->pin, now.hour(), now.minute());

  char line2[LCD_COLS + 1];
  char tb[10], hb[10];
  if (sensor->lastHasT) dtostrf(sensor->lastTemp, 0, 2, tb); else strcpy(tb, "--.--");
  if (sensor->lastHasH) dtostrf(sensor->lastHum, 0, 2, hb); else strcpy(hb, "--.--");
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

#endif // LCD_DISPLAY_H
