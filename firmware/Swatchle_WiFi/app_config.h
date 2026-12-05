#pragma once

// =====================================================================
//  Swatchle – application settings
//  Hardware pins live in pin_config.h, WiFi credentials in secrets.h
//  (see secrets.example.h).
// =====================================================================

#include <stdint.h>

// ---- General ----
constexpr uint32_t    SERIAL_BAUD = 115200;
constexpr const char *DEVICE_NAME = "Swatchle";   // WiFi hostname and BLE name

// ---- WiFi + web control panel ----
constexpr uint32_t WIFI_CONNECT_TIMEOUT_MS = 20000;
constexpr uint16_t WEB_SERVER_PORT         = 80;

// ---- Bluetooth LE ----
constexpr const char *BLE_SERVICE_UUID = "6e081a00-0000-4c0a-8000-001234567890";
constexpr const char *BLE_CHAR_TX_UUID = "6e081a01-0000-4c0a-8000-001234567890"; // notify -> phone
constexpr const char *BLE_CHAR_RX_UUID = "6e081a02-0000-4c0a-8000-001234567890"; // write  <- phone

// ---- Colour sensor calibration ----
// Derived from the white sample: RAW r=153 g=254 b=414 c=822
constexpr float SENSOR_CLEAR_WHITE = 822.0f;
constexpr float SENSOR_GAIN_R      = 1.79f;
constexpr float SENSOR_GAIN_G      = 1.08f;
constexpr float SENSOR_GAIN_B      = 0.66f;

// Readings whose clear channel is below this fraction of the white reference
// are treated as a neutral grey/black.
constexpr float SENSOR_DARK_THRESHOLD = 0.05f;

// ---- Sensor LED ring ----
constexpr uint8_t SENSOR_LED_DIM_LEVEL = 64;   // PWM duty, 0-255
