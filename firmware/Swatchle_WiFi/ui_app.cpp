// "App" screen: WiFi / BLE status, with a button to (re)connect WiFi.

#include "ui_internal.h"
#include "wifi_link.h"
#include "ble_link.h"

void drawAppScreen() {
  tft.fillScreen(COL_BG);
  drawTopBar("App");

  tft.setFreeFont(FONT_REGULAR);
  tft.setTextColor(TFT_BLACK, COL_BG);
  tft.setTextDatum(TL_DATUM);

  int y = 52;
  tft.drawString("Connectivity", 10, y);
  y += 20;

  tft.drawString(wifiIsConnected() ? "WiFi: Connected" : "WiFi: Not connected", 10, y);
  y += 18;

  const String ip = wifiIpString();
  if (wifiIsConnected() && ip.length() > 0) {
    tft.drawString("IP: " + ip, 10, y);
    y += 18;
  }

  tft.drawString(bleIsConnected() ? "BLE:  Connected" : "BLE:  Advertising", 10, y);
  y += 30;

  tft.drawString("Use CONNECT to", 10, y);
  y += 16;
  tft.drawString("join WiFi + HTTP UI", 10, y);

  drawBottomBar("HOME", COL_BTN_HOME, "CONNECT", COL_BTN_CONNECT);
}

UiScreen handleAppTouch(int x, int y, bool newPress) {
  if (!newPress) return UI_APP;

  switch (bottomBarHit(x, y)) {
    case BAR_LEFT:
      return UI_HOME;

    case BAR_RIGHT:   // CONNECT (blocks while connecting)
      wifiConnect();
      drawAppScreen();
      return UI_APP;

    default:
      return UI_APP;
  }
}
