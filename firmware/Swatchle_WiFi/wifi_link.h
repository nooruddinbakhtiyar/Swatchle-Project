#pragma once

// WiFi station connection (credentials in secrets.h).

#include <Arduino.h>

// Connects to the configured network, blocking for up to
// WIFI_CONNECT_TIMEOUT_MS. Call again to retry (the CONNECT button does).
void wifiConnect();

bool   wifiIsConnected();   // result of the last wifiConnect()
String wifiIpString();      // "" when not connected
