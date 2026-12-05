#pragma once

// Shared by the ui*.cpp files only; the rest of the firmware uses ui.h.

#include "ui.h"
#include "display.h"

// ==================== THEME ====================

constexpr uint16_t COL_BG           = TFT_WHITE;
constexpr uint16_t COL_TOPBAR       = TFT_DARKGREY;

constexpr uint16_t COL_HOME_APP     = TFT_NAVY;
constexpr uint16_t COL_HOME_DRAW    = TFT_DARKCYAN;
constexpr uint16_t COL_HOME_MISSION = TFT_DARKGREY;

constexpr uint16_t COL_BTN_HOME     = TFT_NAVY;
constexpr uint16_t COL_BTN_CLEAR    = TFT_MAROON;
constexpr uint16_t COL_BTN_SCAN     = TFT_DARKCYAN;
constexpr uint16_t COL_BTN_CONNECT  = TFT_DARKCYAN;

constexpr uint16_t COL_DRAW_PEN     = TFT_RED;

// ==================== LAYOUT ====================

constexpr int TOP_BAR_H    = 40;
constexpr int BOTTOM_BAR_H = 40;

// ==================== SHARED WIDGETS (ui.cpp) ====================

// Grey bar across the top with a centred title.
void drawTopBar(const char *title);

// Two half-width buttons across the bottom of the screen.
void drawBottomBar(const char *leftLabel,  uint16_t leftColor,
                   const char *rightLabel, uint16_t rightColor);

enum BottomBarHit {
  BAR_NONE,
  BAR_LEFT,
  BAR_RIGHT
};

// Which bottom-bar button (if any) contains the point.
BottomBarHit bottomBarHit(int x, int y);

// ==================== SCREENS (one file each) ====================
// draw*Screen() paints the whole screen.
// handle*Touch() is called for every touch sample (newPress is true for the
// first sample of a touch) and returns the screen to show next. The UI
// router draws the new screen when it changes; a handler only redraws its own
// screen when it stays on it.

void     drawHomeScreen();                                  // ui_home.cpp
UiScreen handleHomeTouch(int x, int y, bool newPress);

void     drawAppScreen();                                   // ui_app.cpp
UiScreen handleAppTouch(int x, int y, bool newPress);

void     drawDrawScreen();                                  // ui_draw.cpp
UiScreen handleDrawTouch(int x, int y, bool newPress);
void     endDrawStroke();   // finger lifted

void     drawMissionScreen();                               // ui_mission.cpp
UiScreen handleMissionTouch(int x, int y, bool newPress);
