#include "web_server.h"

#include <WiFi.h>
// Kept from the original sketch: some ESP32 core / TFT_eSPI combinations need
// `using fs::FS` before WebServer.h is included.
#include <FS.h>
using fs::FS;
#include <WebServer.h>

#include "app_config.h"
#include "mission.h"
#include "ui.h"
#include "web_page.h"

static WebServer server(WEB_SERVER_PORT);

// ==================== HANDLERS ====================

// GET /
static void handleRoot() {
  String html(WEB_PAGE_HTML);
  html.replace("{{DEVICE_IP}}",   WiFi.localIP().toString());
  html.replace("{{MISSION_HEX}}", colorToHex(mission.target));
  server.send(200, "text/html", html);
}

// GET /api/status -> JSON with both colours + match
static void handleStatus() {
  const float match = colorMatchPercent(mission.target, mission.user);

  String json = "{";
  json += "\"mission\":\"" + colorToHex(mission.target) + "\",";
  json += "\"user\":\""    + colorToHex(mission.user)   + "\",";
  json += "\"match\":"     + String(match, 1);
  json += "}";

  server.send(200, "application/json", json);
}

// GET|POST /api/set_mission?hex=#27F5B0
static void handleSetMission() {
  if (!server.hasArg("hex")) {
    server.send(400, "text/plain", "Missing hex parameter");
    return;
  }

  RgbColor target;
  if (!parseHexColor(server.arg("hex"), target)) {
    server.send(400, "text/plain", "Invalid hex color");
    return;
  }

  missionSetTarget(target);

  // Redraw the mission screen if it's showing so the new colour appears.
  if (uiCurrentScreen() == UI_MISSION) {
    uiShowScreen(UI_MISSION);
  }

  server.send(200, "text/plain", "Mission color set to " + colorToHex(mission.target));
}

// POST /api/scan_once -> simulated scan: copy mission -> user
static void handleScanOnce() {
  missionSetUserColor(mission.target);
  server.send(200, "text/plain", "Scan simulated (user color = mission)");
}

static void handleNotFound() {
  server.send(404, "text/plain", "Not found");
}

// ==================== PUBLIC API ====================

void webServerBegin() {
  server.on("/",                HTTP_GET,  handleRoot);
  server.on("/api/status",      HTTP_GET,  handleStatus);
  server.on("/api/set_mission", HTTP_GET,  handleSetMission);
  server.on("/api/set_mission", HTTP_POST, handleSetMission);
  server.on("/api/scan_once",   HTTP_POST, handleScanOnce);
  server.onNotFound(handleNotFound);

  server.begin();
  Serial.printf("WebServer started on port %u\n", (unsigned)WEB_SERVER_PORT);
}

void webServerLoop() {
  server.handleClient();
}
