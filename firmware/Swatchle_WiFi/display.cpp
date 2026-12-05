// Selects TouchLib's CST816 driver; must come before TouchLib.h. TouchLib is
// only included here, so no other file needs this define.
#define TOUCH_MODULES_CST_SELF

#include "display.h"

#include <Wire.h>
#include <TouchLib.h>

#include "pin_config.h"

static const uint8_t ROTATION = 0;   // portrait

TFT_eSPI tft = TFT_eSPI();
int SCREEN_W = 0;
int SCREEN_H = 0;

const GFXfont *const FONT_REGULAR = &FreeSans9pt7b;
const GFXfont *const FONT_BOLD    = &FreeSansBold9pt7b;

static TouchLib touch(Wire, PIN_IIC_SDA, PIN_IIC_SCL, CTS820_SLAVE_ADDRESS, PIN_TOUCH_RES);

void displayBegin() {
  // Power + backlight
  pinMode(PIN_POWER_ON, OUTPUT);
  digitalWrite(PIN_POWER_ON, HIGH);

  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, TFT_BACKLIGHT_ON);

  // Reset the touch controller
  pinMode(PIN_TOUCH_RES, OUTPUT);
  digitalWrite(PIN_TOUCH_RES, LOW);
  delay(200);
  digitalWrite(PIN_TOUCH_RES, HIGH);

  // I2C + touch
  Wire.begin(PIN_IIC_SDA, PIN_IIC_SCL);
  touch.init();
  touch.setRotation(ROTATION);

  // TFT
  tft.init();
  tft.setRotation(ROTATION);
  tft.setTextWrap(false);

  SCREEN_W = tft.width();
  SCREEN_H = tft.height();
}

bool touchRead(int &x, int &y) {
  if (!touch.read()) return false;

  TP_Point p = touch.getPoint(0);
  x = p.x;
  y = p.y;

  if (x < 0) x = 0;
  if (x >= SCREEN_W) x = SCREEN_W - 1;
  if (y < 0) y = 0;
  if (y >= SCREEN_H) y = SCREEN_H - 1;

  return true;
}
