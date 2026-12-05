#pragma once

// Pin map for the LILYGO T-Display S3 Touch (ESP32-S3), based on LILYGO's
// reference pin_config.h.
// App settings live in app_config.h and WiFi credentials in secrets.h.

/* ---- LCD (8-bit parallel) ---- */
#define PIN_LCD_BL                   38

#define PIN_LCD_D0                   39
#define PIN_LCD_D1                   40
#define PIN_LCD_D2                   41
#define PIN_LCD_D3                   42
#define PIN_LCD_D4                   45
#define PIN_LCD_D5                   46
#define PIN_LCD_D6                   47
#define PIN_LCD_D7                   48

#define PIN_LCD_RES                  5
#define PIN_LCD_CS                   6
#define PIN_LCD_DC                   7
#define PIN_LCD_WR                   8
#define PIN_LCD_RD                   9

/* ---- Power, buttons, battery ---- */
#define PIN_POWER_ON                 15

#define PIN_BUTTON_1                 0
#define PIN_BUTTON_2                 14
#define PIN_BAT_VOLT                 4

/* ---- I2C bus ---- */
// Used by the built-in touch chip (CST816) and shared with the TCS34725
// colour sensor.
#define PIN_IIC_SDA                  18
#define PIN_IIC_SCL                  17

/* ---- Touch ---- */
#define PIN_TOUCH_INT                16
#define PIN_TOUCH_RES                21

/* ---- External: TCS34725 sensor LED ---- */
// TEMP: assumes the Gravity TCS34725 LED pin is wired to GPIO 10.
#define PIN_SENSOR_LED               10
