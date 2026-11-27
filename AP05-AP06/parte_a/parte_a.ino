#include <Arduino.h>

constexpr uint8_t PIN_LM35 = 34;
constexpr uint32_t MUESTREO_MS = 100;
constexpr size_t N = 10;  // Repetir la prueba con 1 y 30.
static_assert(N > 0, "N debe ser mayor que cero");

float muestras[N] = {};
float suma = 0.0f;
size_t indice = 0;
size_t muestrasValidas = 0;
uint32_t ultimaMuestra = 0;

float filtrar(float temperatura) {
  suma -= muestras[indice];
  muestras[indice] = temperatura;
  suma += temperatura;
  indice = (indice + 1) % N;
  if (muestrasValidas < N) {
    ++muestrasValidas;
  }
  return suma / muestrasValidas;
}

void setup() {
  Serial.begin(115200);
  analogSetAttenuation(ADC_0db);
  ultimaMuestra = millis();
}

void loop() {
  const uint32_t ahora = millis();
  if (ahora - ultimaMuestra < MUESTREO_MS) {
    return;
  }
  ultimaMuestra = ahora;

  const float cruda = analogReadMilliVolts(PIN_LM35) / 10.0f;
  const float filtrada = filtrar(cruda);
  Serial.print("T_cruda:");
  Serial.print(cruda, 2);
  Serial.print(",T_filtrada:");
  Serial.println(filtrada, 2);
}
