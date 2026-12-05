// UI router (which screen is showing, touch dispatch) and shared widgets.

#include "ui_internal.h"

static UiScreen currentScreen = UI_HOME;
static bool     wasTouching   = false;

// ==================== NAVIGATION ====================

void uiShowScreen(UiScreen screen) {
  currentScreen = screen;

  switch (screen) {
    case UI_HOME:    drawHomeScreen();    break;
    case UI_APP:     drawAppScreen();     break;
    case UI_DRAW:    drawDrawScreen();    break;
    case UI_MISSION: drawMissionScreen(); break;
  }
}

void uiBegin() {
  uiShowScreen(UI_HOME);
}

UiScreen uiCurrentScreen() {
  return currentScreen;
}

void uiOnTouch(int x, int y) {
  const bool newPress = !wasTouching;

  UiScreen next = currentScreen;
  switch (currentScreen) {
    case UI_HOME:    next = handleHomeTouch(x, y, newPress);    break;
    case UI_APP:     next = handleAppTouch(x, y, newPress);     break;
    case UI_DRAW:    next = handleDrawTouch(x, y, newPress);    break;
    case UI_MISSION: next = handleMissionTouch(x, y, newPress); break;
  }

  if (next != currentScreen) {
    uiShowScreen(next);
  }

  wasTouching = true;
}

void uiOnRelease() {
  endDrawStroke();
  wasTouching = false;
}

// ==================== SHARED WIDGETS ====================

static int bottomBarY() {
  return SCREEN_H - BOTTOM_BAR_H;
}

void drawTopBar(const char *title) {
  tft.fillRect(0, 0, SCREEN_W, TOP_BAR_H, COL_TOPBAR);

  tft.setFreeFont(FONT_BOLD);
  tft.setTextColor(TFT_WHITE, COL_TOPBAR);
  tft.setTextDatum(MC_DATUM);
  tft.drawString(title, SCREEN_W / 2, 22);
}

void drawBottomBar(const char *leftLabel,  uint16_t leftColor,
                   const char *rightLabel, uint16_t rightColor) {
  const int y     = bottomBarY();
  const int halfW = SCREEN_W / 2;

  tft.fillRect(0, y, SCREEN_W, BOTTOM_BAR_H, COL_TOPBAR);
  tft.fillRect(0,     y, halfW, BOTTOM_BAR_H, leftColor);
  tft.fillRect(halfW, y, halfW, BOTTOM_BAR_H, rightColor);

  tft.setFreeFont(FONT_BOLD);
  tft.setTextColor(TFT_WHITE);
  tft.setTextDatum(MC_DATUM);
  tft.drawString(leftLabel,  halfW / 2,         y + BOTTOM_BAR_H / 2 + 1);
  tft.drawString(rightLabel, halfW + halfW / 2, y + BOTTOM_BAR_H / 2 + 1);

  tft.setTextDatum(TL_DATUM);
}

BottomBarHit bottomBarHit(int x, int y) {
  if (y < bottomBarY()) return BAR_NONE;
  return (x < SCREEN_W / 2) ? BAR_LEFT : BAR_RIGHT;
}
