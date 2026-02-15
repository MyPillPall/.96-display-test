#pragma once

// ===== Display Driver (MSP0961 / 0.96" 80x160 ST7735S) =====
#define ST7735_DRIVER

// CRITICAL: 80x160 displays need the 160x80 init variant, NOT generic REDTAB/GREENTAB.
// Generic ST7735_REDTAB is for 128x160 and causes white/grey sputter and no proper colors.
// #define ST7735_GREENTAB160x80   // (BGR, 26 offset) - try if REDTAB shows nothing
#define ST7735_REDTAB160x80   // (24 pixel offset) - try this if backlight on but no image

#define TFT_WIDTH  80
#define TFT_HEIGHT 160

// ===== SPI Pins (ESP32-S3) =====
// Select pinout in PlatformIO via build flags:
// - env:esp32s3_pinA -> -D PINOUT_A
// - env:esp32s3_pinB -> -D PINOUT_B
// - env:esp32s3_pinC -> -D PINOUT_C  (right header, in-order: GND,VCC,SCL,SDA,RES,DC,CS,BLK)
//
// If you didn't set a pinout flag, PINOUT_A is used.
#if defined(PINOUT_B)
  #define USE_HSPI_PORT
  // Pinout B: ESP32-S3 DevKitC-1 (see https://randomnerdtutorials.com/esp32-s3-devkitc-pinout-guide/)
  // HSPI default: CLK=12, MOSI=11, CS=10. DC=9, RST=13. Dual: CS2=8. Wire by GPIO label on board.
  #define TFT_SCLK 12
  #define TFT_MOSI 11
  #define TFT_CS_PIN 10
  #define TFT_DC   9
  #define TFT_RST_PIN 13
#elif defined(PINOUT_C)
  // Pinout C: right header (SCL,SDA,RES,DC,CS = 42,41,40,39,38). BLK = 37.
  // USE_HSPI_PORT = use SPI3 so JTAG pins 39-42 work (FSPI can glitch on these).
  #define USE_HSPI_PORT
  #define TFT_MOSI 41
  #define TFT_SCLK 42
  #define TFT_DC   39
  #define TFT_CS_PIN   38
  #define TFT_RST_PIN  40
  #define TFT_BL   37
  #define TFT_BACKLIGHT_ON HIGH
#else
  // Pinout A (common devkit wiring)
  #define TFT_MOSI 5
  #define TFT_SCLK 4
  #define TFT_DC   7
  #define TFT_CS_PIN   15
  #define TFT_RST_PIN  6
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
#if defined(PINOUT_C) || defined(PINOUT_B)
  #define SPI_FREQUENCY  1000000
#else
  #define SPI_FREQUENCY  4000000
#endif
// #define SPI_FREQUENCY  8000000
// #define SPI_FREQUENCY  16000000

// Optional: If you ever wire BLK to a GPIO for PWM dimming, you’d define it here.
// For now you're feeding BLK with 5V, so don't define TFT_BL.
