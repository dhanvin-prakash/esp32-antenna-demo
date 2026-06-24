# Aether: a RF scanner for cybersecurity

## Description
A handheld device that scans for Wi-Fi networks, Bluetooth devices, and raw 2.4GHz radio traffic. It uses an ESP32 microcontroller, two nRF24L01 radio modules, and an OLED screen to display real-time signal data.

## Parts List
- 1x ESP32 Development Board
- 2x nRF24L01+ Radio Modules (with antennas)
- 1x SSD1306 OLED Display (I2C, 128x64)
- 1x NeoPixel LED (WS2812B)
- 1x Push Button
- 2x 10uF Capacitors
- Jumper wires and breadboard

## Wiring

**OLED Display (I2C)**
- VCC to 3.3V
- GND to GND
- SDA to GPIO 21
- SCL to GPIO 22

**NeoPixel LED**
- VCC to 3.3V
- GND to GND
- DIN to GPIO 4

**Push Button**
- Pin 1 to GPIO 34
- Pin 2 to GND

**Radio 1 (VSPI Bus)**
- VCC to 3.3V (add 10uF capacitor across VCC/GND)
- GND to GND
- CE to GPIO 5
- CSN to GPIO 15
- SCK to GPIO 18
- MOSI to GPIO 23
- MISO to GPIO 19

**Radio 2 (HSPI Bus)**
- VCC to 3.3V (add 10uF capacitor across VCC/GND)
- GND to GND
- CE to GPIO 17
- CSN to GPIO 16
- SCK to GPIO 14
- MOSI to GPIO 13
- MISO to GPIO 12

## Libraries Required
Install these in the Arduino IDE Library Manager:
- RF24 by TMRh20
- Adafruit SSD1306
- Adafruit GFX Library
- Adafruit NeoPixel
- ezButton

## Instructions
1. Connect all components according to the wiring list.
2. Install the required libraries in Arduino IDE.
3. Upload the code to the ESP32.
4. Press the button to switch between modes:
   - Mode 0: Idle
   - Mode 1: Scan Wi-Fi
   - Mode 2: Scan Bluetooth
   - Mode 3: Monitor Raw RF Traffic

## Legal Note
This device is for monitoring and analysis only. Do not use it to jam or interfere with wireless signals. This is illegal in most jurisdictions. Only scan networks you have permission to test.
