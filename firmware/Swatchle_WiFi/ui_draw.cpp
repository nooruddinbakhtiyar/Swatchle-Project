// "Draw" screen: finger painting.

#include "ui_internal.h"

static bool drawing = false;    // a stroke is in progress
static int  lastX = 0, lastY = 0;

void drawDrawScreen() {
  tft.fillScreen(COL_BG);
  drawTopBar("Draw");

  tft.setFreeFont(FONT_REGULAR);
  tft.setTextColor(TFT_BLACK, COL_BG);
  tft.setTextDatum(TL_DATUM);
  tft.drawString("Draw with your", 10, 52);
  tft.drawString("finger",          10, 68);

  drawBottomBar("HOME", COL_BTN_HOME, "CLEAR", COL_BTN_CLEAR);
}

void endDrawStroke() {
  drawing = false;
}

UiScreen handleDrawTouch(int x, int y, bool newPress) {
  const BottomBarHit hit = bottomBarHit(x, y);
  if (hit != BAR_NONE) {
    if (newPress) {
      drawing = false;
      if (hit == BAR_LEFT) return UI_HOME;
      drawDrawScreen();   // CLEAR
    }
    return UI_DRAW;
  }

  if (!drawing) {
    drawing = true;
    lastX = x;
    lastY = y;
  }
  tft.drawLine(lastX, lastY, x, y, COL_DRAW_PEN);
  lastX = x;
  lastY = y;

  return UI_DRAW;
}
