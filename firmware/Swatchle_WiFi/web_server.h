#pragma once

// HTTP control panel + JSON API on WEB_SERVER_PORT.
//
//   GET       /                          control panel page (web_page.h)
//   GET       /api/status                {"mission":"#RRGGBB","user":"#RRGGBB","match":87.5}
//   GET|POST  /api/set_mission?hex=...   set a new mission colour (resets the scan)
//   POST      /api/scan_once             simulated scan: user colour = mission colour

void webServerBegin();   // register the routes and start listening
void webServerLoop();    // serve pending requests; call from loop()
