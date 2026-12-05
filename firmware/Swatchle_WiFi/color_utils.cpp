#include "color_utils.h"

#include <math.h>

uint16_t rgbTo565(const RgbColor &c) {
  return ((c.r & 0xF8) << 8) | ((c.g & 0xFC) << 3) | (c.b >> 3);
}

String colorToHex(const RgbColor &c) {
  char buf[8];
  snprintf(buf, sizeof(buf), "#%02X%02X%02X", c.r, c.g, c.b);
  return String(buf);
}

// Value of one hex digit, or -1 if it isn't one.
static int hexDigit(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  return -1;
}

bool parseHexColor(const String &hex, RgbColor &out) {
  String h = hex;
  h.trim();
  if (h.startsWith("#")) h.remove(0, 1);
  if (h.length() != 6) return false;

  uint8_t bytes[3];
  for (int i = 0; i < 3; i++) {
    const int hi = hexDigit(h[2 * i]);
    const int lo = hexDigit(h[2 * i + 1]);
    if (hi < 0 || lo < 0) return false;
    bytes[i] = (uint8_t)((hi << 4) | lo);
  }

  out = { bytes[0], bytes[1], bytes[2] };
  return true;
}

float colorMatchPercent(const RgbColor &a, const RgbColor &b) {
  const float dr = (float)a.r - (float)b.r;
  const float dg = (float)a.g - (float)b.g;
  const float db = (float)a.b - (float)b.b;

  const float dist    = sqrtf(dr * dr + dg * dg + db * db);
  const float maxDist = sqrtf(255.0f * 255.0f * 3.0f);   // black vs white, ~441.7

  float match = 100.0f - (dist / maxDist * 100.0f);
  if (match < 0.0f)   match = 0.0f;
  if (match > 100.0f) match = 100.0f;
  return match;
}
