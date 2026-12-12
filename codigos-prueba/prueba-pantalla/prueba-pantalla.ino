#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include "bsh_inicio_320x240.h"

// Pines conectados a la pantalla GMT020-02.
constexpr int TFT_SCLK = 13;  // SCL: reloj SPI
constexpr int TFT_MOSI = 11;  // SDA: datos que van del ESP32 a la pantalla
constexpr int TFT_RST  = 10;  // RST: reinicio de la pantalla
constexpr int TFT_DC   = 9;   // DC: distingue comandos de datos
constexpr int TFT_CS   = 46;  // CS: selecciona la pantalla en el bus SPI

// El controlador tiene 240x320 pixeles. La rotacion 1 deja 320x240 en horizontal.
Adafruit_ST7789 tft(&SPI, TFT_CS, TFT_DC, TFT_RST);

// Reconstruye y dibuja la imagen, una fila de pixeles cada vez.
void mostrarImagenInicio() {
  // Posicion del siguiente byte que se leera del arreglo comprimido splashRle.
  uint32_t indice = 0;

  // Memoria temporal para una fila completa. Cada elemento es un color RGB565.
  // 320 elementos de 16 bits ocupan 640 bytes de RAM.
  uint16_t linea[SPLASH_WIDTH];

  // Recorre las 240 filas de la imagen, desde arriba hacia abajo.
  for (uint16_t y = 0; y < SPLASH_HEIGHT; ++y) {
    uint16_t x = 0;  // Proxima posicion que se rellenara en la fila actual.

    // La fila esta codificada como una secuencia de tramos de color.
    // Cada tramo ocupa 3 bytes: [cantidad de pixeles, color bajo, color alto].
    // Se leen tramos hasta completar los 320 pixeles de esta fila.
    while (x < SPLASH_WIDTH) {
      // Byte 1: cuantos pixeles consecutivos tienen el mismo color.
      // pgm_read_byte permite leer el dato desde PROGMEM (memoria flash).
      uint8_t cantidad = pgm_read_byte(&splashRle[indice++]);

      // Bytes 2 y 3: el color de esos pixeles, en formato RGB565.
      // Primero se lee la parte baja; despues la alta y se desplaza 8 bits.
      uint16_t color = pgm_read_byte(&splashRle[indice++]);
      color |= (uint16_t)pgm_read_byte(&splashRle[indice++]) << 8;

      // Expande el tramo: copia el mismo color 'cantidad' veces en la fila.
      for (uint8_t i = 0; i < cantidad; ++i) {
        linea[x++] = color;
      }
    }

    // La fila ya esta descomprimida en RAM; se envia a la pantalla en una llamada.
    tft.drawRGBBitmap(0, y, linea, SPLASH_WIDTH, 1);
  }
}

void setup() {
  // SPI.begin(SCK, MISO, MOSI, SS). MISO no se usa porque la pantalla solo recibe datos.
  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);

  // Inicializa el controlador como panel 240x320 y selecciona orientacion horizontal.
  tft.init(240, 320);
  tft.setRotation(1);

  // Dibuja la imagen de inicio. Despues permanece fija en pantalla.
  mostrarImagenInicio();
}

void loop() {
  // No hay acciones repetitivas: se muestra unicamente la imagen fija.
}
