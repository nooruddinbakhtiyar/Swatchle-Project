#pragma once

// DFRobot Gravity TCS34725 colour sensor and its LED ring.

#include "color_utils.h"

enum LedMode {
  LED_MODE_OFF,
  LED_MODE_DIM
};

// Starts the sensor and the LED ring. Needs the I2C bus, which
// displayBegin() starts. Returns false if the sensor was not found.
bool colorSensorBegin();

// Reads the sensor and converts the raw counts into a white-balanced colour.
// Returns false (and leaves `out` untouched) if the sensor is not available.
bool colorSensorRead(RgbColor &out);

LedMode sensorLedMode();
void    sensorLedToggle();
