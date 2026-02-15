#include <Arduino.h>
#include <TFT_eSPI.h>

#define MINIMAL_DISPLAY_TEST  0
#define TFT_ROTATION  1

#ifdef DUAL_DISPLAY
  #ifdef PINOUT_LINEAR
    #define TFT_CS1  13
    #define TFT_CS2  14
  #else
    #define TFT_CS1  10
    #define TFT_CS2  8
  #endif
  static inline void selectDisplay1() {
    digitalWrite(TFT_CS1, LOW);
    digitalWrite(TFT_CS2, HIGH);
  }
  static inline void selectDisplay2() {
    digitalWrite(TFT_CS1, HIGH);
    digitalWrite(TFT_CS2, LOW);
  }
#endif

#if !MINIMAL_DISPLAY_TEST
#include <FS.h>
#include <LittleFS.h>
#endif

TFT_eSPI tft = TFT_eSPI();

#if !MINIMAL_DISPLAY_TEST
static uint16_t read16(fs::File& f) {
  uint16_t result;
  ((uint8_t*)&result)[0] = (uint8_t)f.read();
  ((uint8_t*)&result)[1] = (uint8_t)f.read();
  return result;
}
static uint32_t read32(fs::File& f) {
  uint32_t result;
  ((uint8_t*)&result)[0] = (uint8_t)f.read();
  ((uint8_t*)&result)[1] = (uint8_t)f.read();
  ((uint8_t*)&result)[2] = (uint8_t)f.read();
  ((uint8_t*)&result)[3] = (uint8_t)f.read();
  return result;
}
#endif

#if !MINIMAL_DISPLAY_TEST
static void drawBmp(const char* filename, int16_t x, int16_t y) {
  if ((x >= tft.width()) || (y >= tft.height())) return;
  fs::File bmpFS = LittleFS.open(filename, "r");
  if (!bmpFS) { Serial.println("Image not found"); return; }
  uint32_t seekOffset; uint16_t w, h, row;
  if (read16(bmpFS) != 0x4D42) { bmpFS.close(); return; }
  read32(bmpFS); read32(bmpFS); seekOffset = read32(bmpFS);
  read32(bmpFS); w = read32(bmpFS); h = read32(bmpFS);
  if (read16(bmpFS) != 1 || read16(bmpFS) != 24 || read32(bmpFS) != 0) { bmpFS.close(); return; }
  if (w > 160) w = 160;
  if (h > 160) h = 160;
  int16_t drawW = w <= (uint16_t)tft.width()  ? w : tft.width();
  int16_t drawH = h <= (uint16_t)tft.height() ? h : tft.height();
  x = (tft.width() - drawW) / 2;
  int16_t y0 = (tft.height() - drawH) / 2;
  y = y0 + drawH - 1;
  uint16_t padding = (4 - ((w * 3) & 3)) & 3;
  uint8_t lineBuffer[160 * 3 + 4];
  bool oldSwap = tft.getSwapBytes();
  tft.setSwapBytes(true);
  bmpFS.seek(seekOffset);
  uint16_t colSkip = (w > (uint16_t)drawW) ? (w - drawW) / 2 : 0;
  for (row = 0; row < h; row++) {
    if (bmpFS.read(lineBuffer, (size_t)(w * 3 + padding)) != (size_t)(w * 3 + padding)) break;
    uint8_t* bptr = lineBuffer;
    uint16_t* tptr = (uint16_t*)lineBuffer;
    for (uint16_t col = 0; col < w; col++) {
      uint8_t b = *bptr++, g = *bptr++, r = *bptr++;
      *tptr++ = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
    }
    tft.pushImage(x, y--, drawW, 1, (uint16_t*)lineBuffer + colSkip);
  }
  tft.setSwapBytes(oldSwap);
  bmpFS.close();
}
#endif

static void colorBars() {
  const uint16_t colors[8] = { TFT_BLACK, TFT_BLUE, TFT_RED, TFT_GREEN, TFT_CYAN, TFT_MAGENTA, TFT_YELLOW, TFT_WHITE };
  int barW = tft.width() / 8;
  for (int i = 0; i < 8; i++) tft.fillRect(i * barW, 0, barW, tft.height(), colors[i]);
}

static void solidCycle() {
  const uint16_t colors[6] = { TFT_RED, TFT_GREEN, TFT_BLUE, TFT_WHITE, TFT_BLACK, TFT_YELLOW };
  for (int i = 0; i < 6; i++) { tft.fillScreen(colors[i]); delay(400); }
}

void setup() {
  Serial.begin(115200);
  delay(200);
#ifdef PINOUT_C
  pinMode(37, OUTPUT); digitalWrite(37, HIGH);
#endif
#ifdef DUAL_DISPLAY
  pinMode(TFT_CS1, OUTPUT); pinMode(TFT_CS2, OUTPUT);
  digitalWrite(TFT_CS1, HIGH); digitalWrite(TFT_CS2, HIGH);
  selectDisplay1(); tft.init(); delay(100);
  selectDisplay2(); tft.init(); delay(100);
#else
  tft.init();
#endif
  delay(400);
  tft.setRotation(TFT_ROTATION);
  tft.invertDisplay(false);
#if MINIMAL_DISPLAY_TEST
#ifdef DUAL_DISPLAY
  selectDisplay1(); tft.fillScreen(TFT_RED);
  selectDisplay2(); tft.fillScreen(TFT_RED);
#else
  tft.fillScreen(TFT_RED);
#endif
#else
#ifdef DUAL_DISPLAY
  selectDisplay1(); tft.fillScreen(TFT_BLACK); tft.setCursor(0,0); tft.println("1");
  if (LittleFS.begin(true)) drawBmp("/image.bmp",0,0);
  selectDisplay2(); tft.fillScreen(TFT_BLACK); tft.setCursor(0,0); tft.println("2");
  if (LittleFS.begin(true)) drawBmp("/image.bmp",0,0);
#else
  tft.fillScreen(TFT_BLACK); tft.setCursor(0,0); tft.println("ST7735 Test");
  if (LittleFS.begin(true)) drawBmp("/image.bmp",0,0);
#endif
  delay(2000);
#endif
}

void loop() {
#if MINIMAL_DISPLAY_TEST
#ifdef DUAL_DISPLAY
  selectDisplay1(); tft.fillScreen(TFT_RED);
  selectDisplay2(); tft.fillScreen(TFT_RED);
  delay(1500);
  selectDisplay1(); tft.fillScreen(TFT_GREEN);
  selectDisplay2(); tft.fillScreen(TFT_GREEN);
  delay(1500);
  selectDisplay1(); tft.fillScreen(TFT_BLUE);
  selectDisplay2(); tft.fillScreen(TFT_BLUE);
  delay(1500);
#else
  tft.fillScreen(TFT_RED); delay(1500); tft.fillScreen(TFT_GREEN); delay(1500); tft.fillScreen(TFT_BLUE); delay(1500);
#endif
#else
#ifdef DUAL_DISPLAY
  selectDisplay1(); colorBars();
  selectDisplay2(); colorBars();
  delay(1200);
  selectDisplay1(); solidCycle();
  selectDisplay2(); solidCycle();
  selectDisplay1(); tft.fillScreen(TFT_BLACK);
  selectDisplay2(); tft.fillScreen(TFT_BLACK);
  if (LittleFS.begin(true)) {
    selectDisplay1(); drawBmp("/image.bmp",0,0);
    selectDisplay2(); drawBmp("/image.bmp",0,0);
  }
#else
  colorBars(); delay(1200); solidCycle(); tft.fillScreen(TFT_BLACK);
  if (LittleFS.begin(true)) drawBmp("/image.bmp",0,0);
  delay(2000);
  tft.fillScreen(TFT_BLACK); tft.setCursor(0,0); tft.println("Repeat...");
#endif
  delay(500);
#endif
}
