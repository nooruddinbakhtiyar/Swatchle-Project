#include "color_sensor.h"

#include <Adafruit_TCS34725.h>

#include "app_config.h"
#include "pin_config.h"

static Adafruit_TCS34725 tcs(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);

static bool    sensorOk = false;
static LedMode ledMode  = LED_MODE_DIM;

// ==================== LED RING ====================

static void applyLedMode() {
  switch (ledMode) {
    case LED_MODE_OFF:
      analogWrite(PIN_SENSOR_LED, 0);
      break;
    case LED_MODE_DIM:
      analogWrite(PIN_SENSOR_LED, SENSOR_LED_DIM_LEVEL);
      break;
  }
}

LedMode sensorLedMode() {
  return ledMode;
}

void sensorLedToggle() {
  ledMode = (ledMode == LED_MODE_OFF) ? LED_MODE_DIM : LED_MODE_OFF;
  applyLedMode();
}

// ==================== SENSOR ====================

bool colorSensorBegin() {
  sensorOk = tcs.begin();
  Serial.println(sensorOk ? "TCS34725 OK" : "TCS34725 not found");

  pinMode(PIN_SENSOR_LED, OUTPUT);
  applyLedMode();

  return sensorOk;
}

// 0..1 -> 0..255, rounded and clamped.
static uint8_t unitToByte(float v) {
  int i = (int)(v * 255.0f + 0.5f);
  if (i < 0)   i = 0;
  if (i > 255) i = 255;
  return (uint8_t)i;
}

bool colorSensorRead(RgbColor &out) {
  if (!sensorOk) return false;

  uint16_t r16, g16, b16, c16;
  tcs.getRawData(&r16, &g16, &b16, &c16);

  // DARK CASE: very little light -> neutral grey/black scaled by brightness.
  if (c16 < SENSOR_CLEAR_WHITE * SENSOR_DARK_THRESHOLD) {
    float brightness = (float)c16 / SENSOR_CLEAR_WHITE;
    if (brightness < 0.0f) brightness = 0.0f;
    if (brightness > 1.0f) brightness = 1.0f;

    const uint8_t v = (uint8_t)(brightness * 255.0f + 0.5f);
    out = { v, v, v };
    return true;
  }

  // NORMAL / BRIGHT CASE: white-balance + normalise.
  float c = (float)c16;
  if (c < 1.0f) c = 1.0f;

  // Normalise by the clear channel, then apply the per-channel white gains.
  float rn = (float)r16 / c;
  float gn = (float)g16 / c;
  float bn = (float)b16 / c;

  rn *= SENSOR_GAIN_R;
  gn *= SENSOR_GAIN_G;
  bn *= SENSOR_GAIN_B;

  // Scale so the strongest channel is 1.
  float maxc = rn;
  if (gn > maxc) maxc = gn;
  if (bn > maxc) maxc = bn;
  if (maxc < 1e-6f) maxc = 1.0f;

  out = { unitToByte(rn / maxc), unitToByte(gn / maxc), unitToByte(bn / maxc) };
  return true;
}
