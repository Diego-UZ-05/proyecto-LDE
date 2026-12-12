#include <OneWire.h>
#include <DallasTemperature.h>

// GPIO 4 es seguro en la ESP32-S3-DevKitC-1-N32R16V
const int PIN_DS18B20 = 4;

OneWire oneWire(PIN_DS18B20);
DallasTemperature sensors(&oneWire);

void setup() {
  Serial.begin(9600);
  delay(1000); // Pausa breve para estabilizar el Monitor Serie

  Serial.println("Iniciando sensor DS18B20...");
  sensors.begin();

  if (sensors.getDeviceCount() == 0) {
    Serial.println("AVISO: No se detecto ningun sensor DS18B20. Revisa el cableado y la resistencia de 4.7 kOhm.");
  } else {
    Serial.print("Sensores detectados: ");
    Serial.println(sensors.getDeviceCount());
  }
}

void loop() {
  sensors.requestTemperatures();
  float tempC = sensors.getTempCByIndex(0);

  if (tempC == DEVICE_DISCONNECTED_C) {
    Serial.println("Error: No se puede leer la temperatura (sensor desconectado).");
  } else {
    Serial.print("Temperatura: ");
    Serial.print(tempC, 2); // Muestra 2 decimales
    Serial.println(" °C");
  }

  delay(2000); // Espera 2 segundos entre lecturas
}
