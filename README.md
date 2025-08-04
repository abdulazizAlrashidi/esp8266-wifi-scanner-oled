# esp8266-wifi-scanner-oled
Wi-Fi scanner for IdeaSpark NodeMCU ESP8266 with SSD1306 OLED display. Displays SSID, auth mode, and signal strength.

> **Note:** This project uses the [ESP8266 RTOS SDK](https://github.com/espressif/ESP8266_RTOS_SDK) and the [esp8266-ssd1306-driver](https://github.com/abdulazizAlrashidi/esp8266-ssd1306-driver) for display output.

## Features

* Scans and displays nearby Wi-Fi networks
* Shows:
  * SSID
  * Authentication mode (WPA/WPA2/etc.)
  * Signal strength
* Uses built-in **flash button (GPIO0)** to navigate between APs
* Clean, centered OLED display output (build in SSD1306 128x64)

## Directory Structure

```
.
├── main                 # Application source code
│   └── main.c       # Main Wi-Fi scan + display logic
├── components
│   └── ssd1306          # OLED driver
```

## Getting Started

### Requirements

* [Ideaspark NodeMCU ESP8266 board](https://a.co/d/aJsB1xZ)
* SSD1306 OLED display (128x64, I2C), comes with the MCU!
* [ESP8266 RTOS SDK](https://github.com/espressif/ESP8266_RTOS_SDK)

### Installation

1. Clone this repository:

```bash
git clone https://github.com/abdulazizAlrashidi/esp8266-wifi-scanner-oled.git
cd esp8266-wifi-scanner-oled
```

2. Set up the ESP8266 RTOS SDK, then build and flash:

```bash
make flash monitor
```

### Wiring (default pins)

> The **flash button (GPIO0)** is already available on the NodeMCU board and requires no extra wiring.

## Usage

1. On boot, the ESP8266 scans for available Wi-Fi networks.
2. The first network's SSID, authentication mode, and signal strength are shown on the OLED.
3. Press the **flash button (GPIO0)** to cycle through detected networks one by one.

## License

This project is licensed under the MIT License — see the [LICENSE](LICENSE) file for details.

---

**Author:** Abdulaziz Alrashidi
