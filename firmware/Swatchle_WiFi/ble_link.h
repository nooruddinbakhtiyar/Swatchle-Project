#pragma once

// Bluetooth LE link to the phone (UUIDs in app_config.h).
//   TX characteristic (notify): sends "#RRGGBB" after each scan.
//   RX characteristic (write):  received text is logged to Serial.

#include "color_utils.h"

void bleBegin();                        // start the GATT service + advertising
bool bleIsConnected();
void bleSendColor(const RgbColor &c);   // no-op when no phone is connected
