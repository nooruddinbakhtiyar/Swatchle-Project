#pragma once

// TFT + touch hardware of the T-Display S3 Touch (portrait).

#include <TFT_eSPI.h>

extern TFT_eSPI tft;

// Screen size in pixels, valid after displayBegin().
extern int SCREEN_W;
extern int SCREEN_H;

// UI fonts (defined once in display.cpp).
extern const GFXfont *const FONT_REGULAR;
extern const GFXfont *const FONT_BOLD;

// Powers the board, turns on the backlight and initialises the touch
// controller and the TFT. Also starts the I2C bus (Wire) that the colour
// sensor shares with the touch chip.
void displayBegin();

// True while the screen is touched; x/y are clamped to the screen.
bool touchRead(int &x, int &y);
