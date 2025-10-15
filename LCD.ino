#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#define TFT_CS   5
#define TFT_DC   2
#define TFT_RST  4

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  tft.begin();
  tft.fillScreen(ILI9341_BLACK);

  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(20, 20);
  tft.println("TFT Display Test!");

  delay(2000);
}

void loop() {

  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 8; x++) {
      uint16_t color = tft.color565(x * 30, y * 20, 255 - x * 30);
      tft.fillRect(x * 30, y * 30, 30, 30, color);
    }
  }
  delay(1000);
}
