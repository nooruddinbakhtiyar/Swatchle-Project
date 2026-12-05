#pragma once

// Small, hardware-independent colour helpers.

#include <Arduino.h>

// 8 bits per channel.
struct RgbColor {
  uint8_t r;
  uint8_t g;
  uint8_t b;
};

// 16-bit RGB565 value for the TFT.
uint16_t rgbTo565(const RgbColor &c);

// "#RRGGBB" (upper case).
String colorToHex(const RgbColor &c);

// Parses "#RRGGBB" or "RRGGBB" (surrounding whitespace is ignored).
bool parseHexColor(const String &hex, RgbColor &out);

// Similarity based on Euclidean distance in RGB space:
// 100 = identical, 0 = as far apart as black and white.
float colorMatchPercent(const RgbColor &a, const RgbColor &b);
