// "Daily mission" screen: target colour vs scanned colour, scan button and
// sensor LED toggle.

#include <math.h>

#include "ui_internal.h"
#include "mission.h"
#include "color_sensor.h"
#include "ble_link.h"

// Layout
static const int LED_LINE_Y     = 70;   // "LED: ... (tap)" text
static const int LED_TAP_TOP    = 60;   // tap band around that line
static const int LED_TAP_BOTTOM = 85;

static const int CIRCLE_CY = 150;
static const int CIRCLE_R  = 60;

// Circle split vertically: left half one colour, right half another.
static void drawSplitCircle(int cx, int cy, int r, uint16_t leftColor, uint16_t rightColor) {
  for (int x = -r; x <= 0; x++) {
    int h = (int)sqrtf((float)(r * r - x * x));
    tft.drawFastVLine(cx + x, cy - h, 2 * h, leftColor);
  }
  for (int x = 0; x <= r; x++) {
    int h = (int)sqrtf((float)(r * r - x * x));
    tft.drawFastVLine(cx + x, cy - h, 2 * h, rightColor);
  }
}

static const char *matchMessage(int accuracyPercent) {
  if (accuracyPercent > 85) return "Great match!";
  if (accuracyPercent > 60) return "Getting closer";
  return "Try again!";
}

// Reads the sensor, scores the colour, sends it to the phone and redraws.
static void scanAndScore() {
  RgbColor scanned;
  if (colorSensorRead(scanned)) {
    missionSetUserColor(scanned);
    bleSendColor(scanned);
  } else {
    mission.hasUserColor = false;   // no sensor: show the "Scan a color" prompt
  }
  drawMissionScreen();
}

void drawMissionScreen() {
  tft.fillScreen(COL_BG);

  // Title
  tft.setFreeFont(FONT_BOLD);
  tft.setTextColor(TFT_BLACK, COL_BG);
  tft.setTextDatum(MC_DATUM);
  tft.drawString("Daily mission", SCREEN_W / 2, 26);

  // Mission hex (centred)
  tft.setFreeFont(FONT_REGULAR);
  tft.setTextColor(TFT_BLACK, COL_BG);
  tft.drawString(colorToHex(mission.target), SCREEN_W / 2, 50);

  // LED mode, with tap hint
  tft.drawString(sensorLedMode() == LED_MODE_OFF ? "LED: Off (tap)" : "LED: Dim (tap)",
                 SCREEN_W / 2, LED_LINE_Y);

  tft.setTextDatum(TL_DATUM);

  // Split circle: mission on the left, the user's scan (or a placeholder) on the right
  const int cx = SCREEN_W / 2;
  const int cy = CIRCLE_CY;
  const int r  = CIRCLE_R;

  const uint16_t userCol = mission.hasUserColor ? rgbTo565(mission.user) : TFT_LIGHTGREY;
  drawSplitCircle(cx, cy, r, rgbTo565(mission.target), userCol);

  // Labels
  tft.setFreeFont(FONT_REGULAR);
  tft.setTextColor(TFT_BLACK, COL_BG);
  tft.setTextDatum(MC_DATUM);
  tft.drawString("Swatchle", cx - r / 2, cy - 18);
  tft.drawString("Yours",    cx + r / 2, cy + 18);

  // Accuracy / prompt
  if (mission.hasUserColor) {
    tft.setFreeFont(FONT_BOLD);
    char buf[8];
    snprintf(buf, sizeof(buf), "%d%%", mission.accuracyPercent);
    tft.drawString(buf, SCREEN_W / 2, 240);

    tft.setFreeFont(FONT_REGULAR);
    tft.setTextColor(TFT_BLACK, COL_BG);
    tft.drawString(matchMessage(mission.accuracyPercent), SCREEN_W / 2, 270);
  } else {
    tft.setFreeFont(FONT_REGULAR);
    tft.setTextColor(TFT_BLACK, COL_BG);
    tft.drawString("Scan a color", SCREEN_W / 2, 240);
  }

  tft.setTextDatum(TL_DATUM);

  drawBottomBar("HOME", COL_BTN_HOME, "SCAN", COL_BTN_SCAN);
}

UiScreen handleMissionTouch(int x, int y, bool newPress) {
  if (!newPress) return UI_MISSION;

  // Tap on the LED line toggles the sensor LED
  if (y >= LED_TAP_TOP && y <= LED_TAP_BOTTOM) {
    sensorLedToggle();
    drawMissionScreen();
    return UI_MISSION;
  }

  switch (bottomBarHit(x, y)) {
    case BAR_LEFT:
      return UI_HOME;

    case BAR_RIGHT:   // SCAN
      scanAndScore();
      return UI_MISSION;

    default:
      return UI_MISSION;
  }
}
