# Swatchle – Source Code

This repository contains the Arduino firmware developed for the Swatchle prototype,
running on the LILYGO T-Display S3 Touch (ESP32-S3).

## Hardware
- LILYGO T-Display S3 Touch
- DFRobot Gravity TCS34725 RGB Color Sensor
- LiPo battery (3.7V)

See [`docs/BOM.md`](docs/BOM.md) for the full bill of materials.

**Wiring**, as set up in the firmware (`pin_config.h`):

| TCS34725 | T-Display S3 Touch                      |
|----------|-----------------------------------------|
| SDA      | GPIO 18 (I2C, shared with the touch chip) |
| SCL      | GPIO 17                                 |
| LED      | GPIO 10 (optional, PWM-dimmed)          |

## Features
- Portrait touch-based UI
- Daily color mission visualisation
- Color scanning using TCS34725
- Wi-Fi web interface
- BLE communication with phone

## Repository layout

```
Swatchle-Project/
├── docs/
│   └── BOM.md                  bill of materials
└── firmware/
    └── Swatchle_WiFi/          Arduino sketch folder
        ├── Swatchle_WiFi.ino   setup() and loop() only
        ├── app_config.h        settings: device name, BLE UUIDs, sensor calibration...
        ├── pin_config.h        T-Display S3 Touch pin map
        ├── secrets.example.h   template for your WiFi credentials
        │
        ├── display.h/.cpp      TFT + touch hardware
        ├── ui.h/.cpp           screen navigation + shared widgets (top/bottom bars)
        ├── ui_internal.h       theme colours, layout, screen functions
        ├── ui_home.cpp         home menu
        ├── ui_app.cpp          connectivity status
        ├── ui_draw.cpp         finger drawing
        ├── ui_mission.cpp      daily mission (scan + score)
        │
        ├── mission.h/.cpp      mission state and scoring
        ├── color_sensor.h/.cpp TCS34725 reading, calibration, LED ring
        ├── color_utils.h/.cpp  RGB helpers (hex, RGB565, match %)
        │
        ├── ble_link.h/.cpp     Bluetooth LE service
        ├── wifi_link.h/.cpp    WiFi connection
        ├── web_server.h/.cpp   HTTP control panel + JSON API
        └── web_page.h          HTML of the control panel
```

All files sit in the sketch folder, so the Arduino IDE shows each one as a tab
and compiles them together.

## Getting started
1. Install the **ESP32 board package (3.x)** in the Arduino IDE. The BLE code uses the
   3.x API.
2. Install the libraries:
   - **TFT_eSPI**, configured for the T-Display S3
   - **TouchLib**
   - **Adafruit TCS34725** (Library Manager)

   LILYGO's [T-Display-S3 repository](https://github.com/Xinyuan-LilyGO/T-Display-S3)
   ships TFT_eSPI and TouchLib already set up for this board, along with the
   recommended board settings.
3. Copy `firmware/Swatchle_WiFi/secrets.example.h` to `secrets.h` in the same folder
   and fill in your WiFi name and password. `secrets.h` is git-ignored. Without it the
   sketch still compiles, with a warning, and the device runs offline.
4. Open `firmware/Swatchle_WiFi/Swatchle_WiFi.ino` in the Arduino IDE and upload.

## Web control panel
Once the device is on WiFi, its IP address is shown on the **App** screen. Open
`http://<device-ip>/` in a browser on the same network.

| Method   | Path                          | Description                                          |
|----------|-------------------------------|------------------------------------------------------|
| GET      | `/`                           | Control panel page                                   |
| GET      | `/api/status`                 | `{"mission":"#RRGGBB","user":"#RRGGBB","match":87.5}` |
| GET/POST | `/api/set_mission?hex=RRGGBB` | Set a new mission color (resets the current scan)    |
| POST     | `/api/scan_once`              | Simulated scan: sets the user color to the mission color |

## Bluetooth LE
The device advertises as **Swatchle**. UUIDs are defined in `app_config.h`.

| Characteristic | UUID                                   | Use                                    |
|----------------|----------------------------------------|----------------------------------------|
| Service        | `6e081a00-0000-4c0a-8000-001234567890` |                                        |
| TX (notify)    | `6e081a01-0000-4c0a-8000-001234567890` | `#RRGGBB` sent after every scan        |
| RX (write)     | `6e081a02-0000-4c0a-8000-001234567890` | Received text is logged to Serial      |

## Note
This code is provided for academic and prototyping purposes.
