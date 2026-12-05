// Home screen: menu of the other screens.

#include "ui_internal.h"

struct MenuButton {
  int         x, y, w, h;
  const char *label;
  uint16_t    color;
  UiScreen    target;
};

static const int MENU_COUNT = 3;
static MenuButton menuButtons[MENU_COUNT];   // laid out in drawHomeScreen()

void drawHomeScreen() {
  tft.fillScreen(COL_BG);
  drawTopBar("Swatchle");

  // Subtitle
  tft.setFreeFont(FONT_REGULAR);
  tft.setTextColor(TFT_BLACK, COL_BG);
  tft.setTextDatum(TL_DATUM);
  tft.drawString("Select an app:", 10, 52);

  // Buttons
  const int marginX = 10;
  const int marginY = 80;
  const int gapY    = 8;

  const int btnW = SCREEN_W - 2 * marginX;
  const int btnH = 48;

  const int y0 = marginY;
  const int y1 = y0 + btnH + gapY;
  const int y2 = y1 + btnH + gapY;

  menuButtons[0] = { marginX, y0, btnW, btnH, "App",     COL_HOME_APP,     UI_APP     };
  menuButtons[1] = { marginX, y1, btnW, btnH, "Draw",    COL_HOME_DRAW,    UI_DRAW    };
  menuButtons[2] = { marginX, y2, btnW, btnH, "Mission", COL_HOME_MISSION, UI_MISSION };

  tft.setFreeFont(FONT_REGULAR);
  tft.setTextColor(TFT_WHITE);
  tft.setTextDatum(MC_DATUM);

  for (int i = 0; i < MENU_COUNT; i++) {
    const MenuButton &b = menuButtons[i];
    tft.fillRoundRect(b.x, b.y, b.w, b.h, 8, b.color);
    tft.drawRoundRect(b.x, b.y, b.w, b.h, 8, TFT_WHITE);
    tft.drawString(b.label, b.x + b.w / 2, b.y + b.h / 2 + 1);
  }

  tft.setTextDatum(TL_DATUM);
}

UiScreen handleHomeTouch(int x, int y, bool newPress) {
  if (!newPress) return UI_HOME;

  for (int i = 0; i < MENU_COUNT; i++) {
    const MenuButton &b = menuButtons[i];
    if (x >= b.x && x <= b.x + b.w &&
        y >= b.y && y <= b.y + b.h) {
      return b.target;
    }
  }
  return UI_HOME;
}
