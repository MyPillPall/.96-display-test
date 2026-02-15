# 0.96" Display Test (ESP32-S3 + ST7735 80x160)

PlatformIO project for **0.96" 80x160 ST7735/ST7735S** displays (e.g. LCDWIKI MSP0961) on **ESP32-S3 DevKitC-1**. Uses TFT_eSPI with HSPI. Supports single or dual display and optional BMP image from LittleFS.

**Board reference:** [ESP32-S3 DevKitC Pinout (Random Nerd Tutorials)](https://randomnerdtutorials.com/esp32-s3-devkitc-pinout-guide/)

---

## Quick start

1. Clone: `git clone https://github.com/MyPillPall/.96-display-test.git`
2. Open folder in VS Code / Cursor with PlatformIO.
3. Select environment: `esp32s3_pinB` (single) or `esp32s3_pinB_dual` (two displays).
4. Build and Upload (PlatformIO Upload button or `pio run -t upload`).
5. Optional: put 24-bit BMP as `data/image.bmp` (max 160x80), then Upload Filesystem Image.

---

## Wiring (ESP32-S3 DevKitC-1, Pinout B)

| Display pin | Connect to   | GPIO   |
|-------------|-------------|--------|
| GND         | GND         | -      |
| VCC         | 3.3 V       | -      |
| SCL         | GPIO 12     | HSPI CLK |
| SDA         | GPIO 11     | HSPI MOSI |
| RES         | GPIO 13     | Reset  |
| DC          | GPIO 9      |        |
| CS          | GPIO 10     | CS1    |
| BLK         | 3.3 V       |        |

Dual display: same lines; Display 1 CS = GPIO 10, Display 2 CS = GPIO 8. Use env `esp32s3_pinB_dual`.

---

## Environments

- **esp32s3_pinB** - Single display (default). HSPI: 8,9,10,11,12,13.
- **esp32s3_pinB_dual** - Two displays, CS1=10, CS2=8.
- **esp32s3_pinA** / **esp32s3_pinC** - Alternate pinouts.

---

## Requirements

- ESP32-S3 DevKitC-1, 0.96" 80x160 ST7735 display, PlatformIO / VS Code.
