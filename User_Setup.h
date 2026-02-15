#pragma once

// ===== Display Driver (MSP0961 / 0.96" 80x160 ST7735S) =====
#define ST7735_DRIVER

// CRITICAL: 80x160 displays need the 160x80 init variant, NOT generic REDTAB/GREENTAB.
// Generic ST7735_REDTAB is for 128x160 and causes white/grey sputter and no proper colors.
// #define ST7735_GREENTAB160x80   // (BGR, 26 offset) - wrong colors / crash on sides for some panels
#define ST7735_REDTAB160x80   // (24 offset, RGB) - correct colors; if sides are bad try rotation 0 or 2

#define TFT_WIDTH  80
#define TFT_HEIGHT 160

// ===== SPI Pins (ESP32-S3) =====
// - esp32s3_linear_dual -> PINOUT_LINEAR + DUAL_DISPLAY (J1 pins 9-14)
// - esp32s3_pinB_safe  -> PINOUT_B + DISABLE_CS + DISABLE_RST
#if defined(PINOUT_LINEAR)
  #define USE_HSPI_PORT
  // Linear dual: J1 pins 9-14 = GPIO 9,10,11,12,13,14. SCL,SDA,RES,DC,CS1,CS2. 3V3=J1-1, GND=J1-22.
  #define TFT_SCLK 9
  #define TFT_MOSI 10
  #define TFT_RST_PIN 11
  #define TFT_DC   12
  #define TFT_CS_PIN 13
#else
  // Pin B (pinB_safe): CLK=12, MOSI=11, CS=10, DC=9, RST=13.
  #define USE_HSPI_PORT
  #define TFT_SCLK 12
  #define TFT_MOSI 11
  #define TFT_CS_PIN 10
  #define TFT_DC   9
  #define TFT_RST_PIN 13
#endif

// Optional hardening:
// If your wiring is flaky and you see black/white flicker, you can hard-tie:
// - CS to GND, and build with -D DISABLE_CS (library won't toggle CS)
// - RST to 3.3V, and build with -D DISABLE_RST (library won't toggle RST)
#if defined(DISABLE_CS) || defined(DUAL_DISPLAY)
  #define TFT_CS   -1
#else
  #define TFT_CS   TFT_CS_PIN
#endif

#if defined(DISABLE_RST)
  #define TFT_RST  -1
#else
  #define TFT_RST  TFT_RST_PIN
#endif

// ===== SPI Speed =====
// Use 1MHz for reliability (4MHz if display is stable).
#define SPI_FREQUENCY  1000000
// #define SPI_FREQUENCY  8000000
// #define SPI_FREQUENCY  16000000

// Optional: If you ever wire BLK to a GPIO for PWM dimming, you’d define it here.
// For now you're feeding BLK with 5V, so don't define TFT_BL.
