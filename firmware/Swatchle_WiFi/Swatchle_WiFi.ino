// Swatchle – T-Display S3 Touch
// Authors: <N.B.Solangi>
// Year: 2025
//
// Only setup() and loop() live here. Each feature has its own module in this
// folder (they appear as tabs in the Arduino IDE):
//
//   app_config.h        settings: device name, BLE UUIDs, sensor calibration...
//   pin_config.h        T-Display S3 Touch pin map
//   secrets.h           your WiFi credentials (copy secrets.example.h)
//
//   display.*           TFT + touch hardware
//   ui.h / ui.cpp       screen navigation and shared widgets
//   ui_internal.h       theme colours, layout, screen functions
//   ui_home.cpp         home menu
//   ui_app.cpp          connectivity status
//   ui_draw.cpp         finger drawing
//   ui_mission.cpp      daily mission (scan + score)
//
//   mission.*           mission state and scoring
//   color_sensor.*      TCS34725 reading, calibration, LED ring
//   color_utils.*       RGB helpers (hex, RGB565, match %)
//
//   ble_link.*          Bluetooth LE service
//   wifi_link.*         WiFi connection
//   web_server.*        HTTP control panel + JSON API
//   web_page.h          HTML for the control panel

#include "app_config.h"
#include "display.h"
#include "color_sensor.h"
#include "ble_link.h"
#include "wifi_link.h"
#include "web_server.h"
#include "ui.h"

void setup() {
  Serial.begin(SERIAL_BAUD);

  displayBegin();       // power, backlight, touch, TFT (also starts I2C)
  colorSensorBegin();   // TCS34725 on the shared I2C bus + LED ring

  bleBegin();
  wifiConnect();
  webServerBegin();

  uiBegin();            // home screen
}

void loop() {
  webServerLoop();

  int x, y;
  if (touchRead(x, y)) {
    uiOnTouch(x, y);
  } else {
    uiOnRelease();
  }
}
