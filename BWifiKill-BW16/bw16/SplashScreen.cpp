#include "SplashScreen.h"
#include <Adafruit_SSD1306.h>

template <typename T>
void splashShow(T &tft) {
  tft.fillScreen(0x0000);
  tft.setTextColor(0xFFFF);
  tft.setTextSize(2);
  tft.setCursor(10, 18);
  tft.print("BWifiKill");
  tft.setTextSize(1);
  tft.setCursor(18, 42);
  tft.print("BW16 OLED 5GHz");
  tft.display();
  delay(1200);
  tft.fillScreen(0x0000);
}

template void splashShow<Adafruit_SSD1306>(Adafruit_SSD1306 &);
