#include "DisplayUi.h"

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>
#include <string.h>

#include <Fonts/FreeSansBold9pt7b.h>
#include <Fonts/Picopixel.h>

#include "Config.h"
#include "SplashScreen.h"
#include "Theme.h"

#define INITR_BLACKTAB 0x02

class OledWrapper : public Adafruit_SSD1306 {
public:
  uint32_t lastFlush = 0;
  OledWrapper() : Adafruit_SSD1306(128, 64, &Wire, -1) {}

  void initR(uint8_t) {
    Wire.begin();
    Wire.setClock(400000);
    if (!begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
      begin(SSD1306_SWITCHCAPVCC, 0x3D);
    }
    clearDisplay();
    setTextColor(SSD1306_WHITE);
    setTextSize(1);
    setCursor(28, 28);
    print("OLED OK!");
    display();
    delay(1000);
    lastFlush = millis();
  }

  uint16_t mapColor(uint16_t c) {
    return (c == 0x0000 || c == 0x0841) ? SSD1306_BLACK : SSD1306_WHITE;
  }

  void autoFlush() {
    uint32_t now = millis();
    if (now - lastFlush > 40) {
      display();
      lastFlush = now;
    }
  }

  void drawPixel(int16_t x, int16_t y, uint16_t color) override {
    Adafruit_SSD1306::drawPixel(x, y, mapColor(color));
  }

  void fillScreen(uint16_t color) override {
    Adafruit_SSD1306::fillScreen(mapColor(color));
    display();
    lastFlush = millis();
  }

  void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) override {
    Adafruit_SSD1306::fillRect(x, y, w, h, mapColor(color));
    autoFlush();
  }

  void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) override {
    Adafruit_SSD1306::drawRect(x, y, w, h, mapColor(color));
    autoFlush();
  }

  void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) override {
    Adafruit_SSD1306::drawFastHLine(x, y, w, mapColor(color));
    autoFlush();
  }

  void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) override {
    Adafruit_SSD1306::drawFastVLine(x, y, h, mapColor(color));
    autoFlush();
  }

  void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color) override {
    Adafruit_SSD1306::drawLine(x0, y0, x1, y1, mapColor(color));
    autoFlush();
  }

  void drawCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color) {
    Adafruit_SSD1306::drawCircle(x0, y0, r, mapColor(color));
    autoFlush();
  }

  void fillCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color) {
    Adafruit_SSD1306::fillCircle(x0, y0, r, mapColor(color));
    autoFlush();
  }

  void drawRoundRect(int16_t x, int16_t y, int16_t w, int16_t h, int16_t r, uint16_t color) {
    Adafruit_SSD1306::drawRoundRect(x, y, w, h, r, mapColor(color));
    autoFlush();
  }

  void fillRoundRect(int16_t x, int16_t y, int16_t w, int16_t h, int16_t r, uint16_t color) {
    Adafruit_SSD1306::fillRoundRect(x, y, w, h, r, mapColor(color));
    autoFlush();
  }

  size_t write(uint8_t c) override {
    size_t r = Adafruit_SSD1306::write(c);
    autoFlush();
    return r;
  }

  void setTextColor(uint16_t c) {
    Adafruit_SSD1306::setTextColor(mapColor(c));
  }

  void setTextColor(uint16_t c, uint16_t bg) {
    Adafruit_SSD1306::setTextColor(mapColor(c), mapColor(bg));
  }

  void startWrite() override {}
  void endWrite() override { display(); }
};

static OledWrapper tft;

static void splashDraw(OledWrapper &d) {
  d.fillScreen(0x0000);
  d.setTextColor(0xFFFF);
  d.setTextSize(2);
  d.setCursor(10, 18);
  d.print("BWifiKill");
  d.setTextSize(1);
  d.setCursor(18, 42);
  d.print("BW16 OLED 5GHz");
  d.display();
  delay(1200);
  d.fillScreen(0x0000);
}
