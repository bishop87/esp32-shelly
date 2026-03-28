# ESP32-C3 Super Mini Shelly Shutter Controller

This project controls multiple Shelly devices to open or close roller shutters simultaneously using a physical button interface. It is specifically designed to run on the **ESP32-C3 Super Mini** module.

## Features
- Deep Sleep support: the ESP32-C3 Super Mini enters deep sleep to conserve power and wakes up seamlessly on button press.
- Static IP initialization to drastically cut down Wi-Fi connection latency upon wake-up.
- Robust HTTPClient implementation adapted for newer ESP32 cores.
- Controls up to 6 Shelly devices in parallel safely (aborts opening/closing if any shutter is already moving).

## Hardware
- **Board:** ESP32-C3 Super Mini
- **Buttons:** 
  - UP button connected to GPIO3
  - DOWN button connected to GPIO4
- **LED:** Connected to GPIO8 for status indication

## Dependencies & Requirements
- **Development Environment:** Arduino IDE
- **ESP32 Core:** ESP32 by Espressif Systems, version **2.0.17**
- **Libraries:**
  - `ArduinoJson` by Benoit Blanchon: [https://github.com/bblanchon/ArduinoJson](https://github.com/bblanchon/ArduinoJson)

## Installation

1. Clone or download this repository.
2. Copy `config.example.h` to a new file named `config.h`.
3. Open `config.h` and fill in your WiFi credentials and your specific IP addresses (ESP32 Static IP and Shelly Devices IP array).
4. Compile and flash using the Arduino IDE with the ESP32-C3 board package.

## Note
The `config.h` file contains sensitive credentials and is intentionally excluded from version control via `.gitignore`.
