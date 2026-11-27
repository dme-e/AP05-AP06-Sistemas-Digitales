#include <Arduino.h>
#include <Wire.h>

constexpr uint8_t PIN_SDA = 21;
constexpr uint8_t PIN_SCL = 22;

void setup() {
  Serial.begin(115200);
  delay(1000);
  if (!Wire.begin(PIN_SDA, PIN_SCL, 100000)) {
    Serial.println("No se pudo iniciar I2C.");
    return;
  }

  Serial.println("Escaneando direcciones I2C de 1 a 126...");
  unsigned encontrados = 0;
  for (uint8_t direccion = 1; direccion <= 126; ++direccion) {
    Wire.beginTransmission(direccion);
    if (Wire.endTransmission() == 0) {
      Serial.printf("Dispositivo I2C en 0x%02X\n", static_cast<unsigned>(direccion));
      ++encontrados;
    }
  }

  Serial.printf("Dispositivos encontrados: %u\n", encontrados);
  Serial.println("Presiona EN/RESET para repetir el escaneo.");
}

void loop() {
  delay(100);
}
