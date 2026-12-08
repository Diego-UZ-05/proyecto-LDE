#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

constexpr int TFT_SCLK = 13;
constexpr int TFT_MOSI = 11;
constexpr int TFT_RST  = 10;
constexpr int TFT_DC   = 9;
constexpr int TFT_CS   = 46;

SPIClass spi(FSPI);
Adafruit_ST7789 tft(&spi, TFT_CS, TFT_DC, TFT_RST);

void setup() {
  spi.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);

  // Pantalla de 240 x 320 píxeles
  tft.init(240, 320);
  tft.setRotation(0);

  tft.fillScreen(ST77XX_WHITE);
  tft.setTextColor(ST77XX_BLACK);
  tft.setTextSize(3);

  const char* texto = "BSH";
  int16_t x1, y1;
  uint16_t ancho, alto;

  tft.getTextBounds(texto, 0, 0, &x1, &y1, &ancho, &alto);
  int16_t x = (tft.width() - ancho) / 2 - x1;
  int16_t y = (tft.height() - alto) / 2 - y1;

  tft.setCursor(x, y);
  tft.print(texto);
}

void loop() {
}