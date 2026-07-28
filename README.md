# ESP8266-01 WiFi NAT Repeater Firmware

This project provides a complete, optimized, and ready-to-flash firmware for the ESP8266-01 (ESP-01 with 1MB Flash) using the Arduino IDE framework (C++). It acts as a WiFi NAT Repeater / Range Extender, featuring an embedded Web Management Interface with a modern dark theme.

## Prerequisites & Library List

This firmware is optimized for the ESP-01 and avoids heavy libraries. You will need the following built-in Arduino core libraries:
* `ESP8266WiFi` (Built-in)
* `ESP8266WebServer` (Built-in)
* `DNSServer` (Built-in, for Captive Portal)
* `ESP8266HTTPUpdateServer` (Built-in, for OTA updates)
* `EEPROM` (Built-in, for saving settings)
* `lwip/napt.h` (Built-in LwIP feature for NAT routing)

**Note:** Ensure you are using the **ESP8266 Arduino Core version 3.1.2** (or latest stable) to have the proper LwIP NAPT support.

## Arduino IDE Configuration Guide

To properly compile this firmware for the ESP-01 with NAT routing capabilities, configure the Arduino IDE Tools menu as follows:

* **Board:** "Generic ESP8266 Module"
* **Flash Size:** "1MB (FS:64KB OTA:~470KB)" or "1MB (No FS)" - (No FS is recommended to maximize OTA space since we use PROGMEM for the UI)
* **LwIP Variant:** "v2 Higher Bandwidth (no features)" or "**v2 Lower Memory (with features)**" or "**v2 Higher Bandwidth (with features)**" -> **Crucial:** You MUST select a variant **"(with features)"** or **"IPv4 Higher Bandwidth (with features)"** depending on core version, as this enables the NAT routing capabilities.
* **CPU Frequency:** "160 MHz" (Required for optimal NAT routing performance)
* **Upload Speed:** "115200"
* **Reset Method:** "ck" (Standard for ESP-01)
* **Erase Flash:** "Only Sketch" (Choose "All Flash Contents" for the first upload to ensure clean EEPROM)

## Flashing & Wiring Guide (ESP-01 via FTDI)

To flash the ESP-01, you need a 3.3V FTDI programmer. **Do not use 5V** as it will damage the ESP-01.

### Pinout Connection

| ESP-01 Pin | FTDI Pin / State       |
|------------|------------------------|
| **VCC**    | 3.3V (Must be 3.3V!)   |
| **GND**    | GND                    |
| **TX**     | RX                     |
| **RX**     | TX                     |
| **CH_PD** (EN) | 3.3V (Pull up)     |
| **GPIO0**  | **GND** (Boot mode)    |
| **GPIO2**  | Not Connected / Pull up|
| **RST**    | Push button to GND (or momentary to GND to reset before flash) |

**Flash Procedure:**
1. Connect the pins as above.
2. Ensure GPIO0 is connected to GND.
3. Power on the FTDI (or reset the ESP-01 by briefly pulling RST to GND).
4. The ESP-01 is now in UART download mode.
5. Click "Upload" in the Arduino IDE.
6. Once uploaded, disconnect GPIO0 from GND and reboot the ESP-01.

## Accessing the Web Interface

1. On first boot (or if it cannot connect to the configured upstream router), it will broadcast a setup AP named `ESP-Repeater-Setup`.
2. Connect to this AP.
3. You should be automatically redirected to the setup page (Captive Portal). If not, open a browser and go to `http://192.168.4.1`.
4. Configure your upstream network (Network Scan), Repeater settings (AP SSID/Password), and Save.
5. The device will reboot and apply the settings.
