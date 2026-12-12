#include <Adafruit_NeoPixel.h>

const int PIN_LED = 4;

// Número total de direcciones (píxeles lógicos) de tu tira.
// Pon al menos 2, o el total de tu tira para asegurar que el resto quede apagado.
const int NUM_DIRECCIONES = 10;

// Al desconocer el chip exacto, NEO_GRB + NEO_KHZ800 es el punto de partida más común.
// Si los colores salen cambiados, prueba con NEO_BRG o NEO_RGB.
Adafruit_NeoPixel tira(NUM_DIRECCIONES, PIN_LED, NEO_BRG + NEO_KHZ800);

void setup() {
  tira.begin();
  tira.setBrightness(100); // Brillo moderado (rango de 0 a 255)
  tira.clear();            // Apaga todas las direcciones

  // Dirección 0 (primera): Azul (R=0, G=0, B=255)
  tira.setPixelColor(0, tira.Color(0, 0, 255));

  // Dirección 1 (segunda): Rojo (R=255, G=0, B=0)
  tira.setPixelColor(1, tira.Color(255, 0, 0));

  tira.show(); // Envía los datos a la tira
}

void loop() {
  // No es necesario repetir nada en el loop porque los colores son fijos
}