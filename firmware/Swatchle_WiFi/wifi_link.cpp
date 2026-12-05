#include "wifi_link.h"

#include <WiFi.h>

#include "app_config.h"

// WiFi credentials: copy secrets.example.h to secrets.h and fill it in.
// Without secrets.h the firmware still builds, using placeholder credentials
// (it then runs offline).
#if __has_include("secrets.h")
  #include "secrets.h"
#else
  #warning "secrets.h not found: using placeholder WiFi credentials (copy secrets.example.h to secrets.h)"
  #include "secrets.example.h"
#endif

static bool   wifiConnected = false;
static String ipString      = "";

void wifiConnect() {
  Serial.println();
  Serial.printf("Connecting to WiFi SSID \"%s\"...\n", WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.setHostname(DEVICE_NAME);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  const uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < WIFI_CONNECT_TIMEOUT_MS) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    wifiConnected = true;
    ipString = WiFi.localIP().toString();
    Serial.print("WiFi connected, IP: ");
    Serial.println(ipString);
  } else {
    wifiConnected = false;
    ipString = "";
    Serial.printf("WiFi connection failed (status=%d), continuing offline\n", (int)WiFi.status());
  }
}

bool wifiIsConnected() {
  return wifiConnected;
}

String wifiIpString() {
  return ipString;
}
