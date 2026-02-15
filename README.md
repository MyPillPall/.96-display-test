# 0.96" Display Test (ESP32-S3 + ST7735 80x160)

PlatformIO project for **0.96" 80x160 ST7735/ST7735S** displays on **ESP32-S3 DevKitC-1**. Dual display (linear or Pin B) with TFT_eSPI (HSPI). Optional BMP from LittleFS.

**Board reference:** [ESP32-S3 DevKitC Pinout (Random Nerd Tutorials)](https://randomnerdtutorials.com/esp32-s3-devkitc-pinout-guide/)

---

## Quick start

1. Clone and open in VS Code / Cursor with PlatformIO.
2. **Pick environment** in the status bar (or platformio.ini):
   - **esp32s3_pinB_safe** (default) – one display, Pin B wiring below. Use this first to confirm the board works.
   - **esp32s3_linear_dual** – two displays on J1 pins 9–14 (single-layer PCB).
3. Build → Upload. Optional: add `data/image.bmp` (24-bit, max 160×80) and run **Upload Filesystem Image**.

---

## Environments

| Environment | Use |
|-------------|-----|
| **esp32s3_pinB_safe** | Single display. Pin B: SCL=12, SDA=11, RES=13, DC=9, CS=10 (or tie CS to GND). CS/RST not toggled (hard-tie if wiring is flaky). |
| **esp32s3_linear_dual** | Two displays. J1 pins 9–14 = SCL, SDA, RES, DC, CS1, CS2 (no crossover). 3V3=J1-1, GND=J1-22. |

---

## Wiring

**esp32s3_pinB_safe (one display):**  
GND, 3V3, SCL→GPIO12, SDA→GPIO11, RES→GPIO13, DC→GPIO9, CS→GPIO10 (or GND), BLK→3V3.

**esp32s3_linear_dual (two displays, J1 left):**  
GND→J1-22, VCC→J1-1/2, SCL→J1-9, SDA→J1-10, RES→J1-11, DC→J1-12, CS1→J1-13, CS2→J1-14, BLK→3V3.

---

## Troubleshooting (display not working)

1. **Confirm env and upload**
   - In PlatformIO, select **esp32s3_pinB_safe**.
   - Build, then **Upload** (not only “Upload Filesystem”). The firmware pinout is chosen at build time; wrong env = wrong pins.

2. **Try Pin B first**
   - Wire **one** display with Pin B (SCL=12, SDA=11, RES=13, DC=9, CS=10). Use **esp32s3_pinB_safe**. If this works, the board and upload are fine.

3. **If linear_dual doesn’t work but Pin B does**
   - GPIO 9–14 are the ESP32-S3 **FSPI** pins; on some DevKitC-1 boards they are tied to onboard flash. Using them for the display can cause no image, garbage, or crashes. So **esp32s3_linear_dual** can be unreliable on those boards.
   - For a reliable dual-display setup, you’d need a different pin set (not 9–14); that would no longer be a single 6-pin consecutive block for a one-layer PCB.

4. **Flaky image**
   - With **esp32s3_pinB_safe**, you can hard-tie CS to GND and RST to 3.3 V; the build already disables toggling them.

5. **Wrong colors or crash pattern (1/3 left + 1/3 right garbage, good in middle)**
   - We use **ST7735_REDTAB160x80** in `User_Setup.h` for correct RGB colors. Do a **full Build** then **Upload**. If you had GREENTAB before, colors were wrong (BGR); REDTAB fixes that.
   - If the image looks **rotated wrong** or has **big garbage bands on left/right**, change **TFT_ROTATION** in `src/main.cpp` (top of file): try **0**, **1**, **2**, or **3** and re-upload. REDTAB: 0 and 2 = portrait 80×160; 1 and 3 = landscape 160×80.
   - If sides are still wrong with all four rotations, your panel may need 26-pixel offset (GREENTAB) but then colors are BGR; you can try GREENTAB in `User_Setup.h` and `tft.invertDisplay(true)` in code to correct colors on some panels.

6. **Only one display works (linear_dual)**
   - In code, “display 1” is on **GPIO 14** and “display 2” on **GPIO 13**. So the panel connected to J1-14 is the one that gets the main content. If the panel on 13 never shows an image, GPIO 13 can be unreliable on this board (FSPI pin); that’s a hardware limitation.

---

## Requirements

- ESP32-S3 DevKitC-1, 0.96" 80×160 ST7735 display(s), PlatformIO / VS Code.
