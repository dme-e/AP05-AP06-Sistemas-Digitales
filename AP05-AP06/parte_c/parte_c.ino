#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

constexpr uint8_t PIN_LM35 = 34;
constexpr uint8_t PIN_LED = 19;
constexpr uint8_t PIN_SDA = 21;
constexpr uint8_t PIN_SCL = 22;
constexpr uint32_t MUESTREO_MS = 100;
constexpr uint32_t OLED_MS = 500;
constexpr uint8_t OLED_ANCHO = 128;
constexpr uint8_t OLED_ALTO = 64;
constexpr int8_t OLED_RESET = -1;  // Modulo I2C de cuatro pines.
constexpr size_t N = 10;
constexpr float TEMP_ENCENDIDO = 28.0f;
constexpr float TEMP_APAGADO = 26.0f;
static_assert(N > 0, "N debe ser mayor que cero");
static_assert(TEMP_APAGADO < TEMP_ENCENDIDO, "Revisa los umbrales");

float muestras[N] = {};
float suma = 0.0f;
size_t indice = 0;
size_t muestrasValidas = 0;
float filtrada = 0.0f;
bool alarma = false;
uint32_t ultimaMuestra = 0;
uint32_t ultimaPantalla = 0;
Adafruit_SSD1306 oled(OLED_ANCHO, OLED_ALTO, &Wire, OLED_RESET);
bool oledDisponible = false;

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

uint8_t buscarPantalla() {
  const uint8_t direcciones[] = {0x3C, 0x3D};
  for (const uint8_t direccion : direcciones) {
    Wire.beginTransmission(direccion);
    if (Wire.endTransmission() == 0) {
      return direccion;
    }
  }
  return 0;
}

void actualizarAlarma() {
  if (!alarma && filtrada >= TEMP_ENCENDIDO) {
    alarma = true;
  } else if (alarma && filtrada <= TEMP_APAGADO) {
    alarma = false;
  }
  digitalWrite(PIN_LED, alarma ? HIGH : LOW);
}

void actualizarPantalla() {
  oled.clearDisplay();  // Limpia el bufer. La pantalla cambia solo con display().
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.print("Temperatura");

  oled.setTextSize(3);
  oled.setCursor(0, 14);
  oled.print(filtrada, 1);
  oled.write(uint8_t{0xF8});  // Simbolo de grado en CP437.
  oled.print('C');

  oled.setTextSize(2);
  oled.setCursor(0, 46);
  oled.print(alarma ? "Alarma: SI" : "Alarma: NO");
  oled.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);
  analogSetAttenuation(ADC_0db);

  if (Wire.begin(PIN_SDA, PIN_SCL, 100000)) {
    const uint8_t direccion = buscarPantalla();
    if (direccion != 0) {
      // Wire ya se inicio con los pines del ESP32.
      oledDisponible = oled.begin(SSD1306_SWITCHCAPVCC, direccion, false, false);
    }
  }
  if (oledDisponible) {
    oled.setTextColor(SSD1306_WHITE);
    oled.setTextWrap(false);
    oled.cp437(true);
  } else {
    Serial.println("OLED no disponible. Revisa el cableado y ejecuta el escaner I2C.");
  }

  ultimaMuestra = millis();
  ultimaPantalla = ultimaMuestra;
}

void loop() {
  const uint32_t ahora = millis();
  if (ahora - ultimaMuestra >= MUESTREO_MS) {
    ultimaMuestra = ahora;
    const float cruda = analogReadMilliVolts(PIN_LM35) / 10.0f;
    filtrada = filtrar(cruda);
    actualizarAlarma();

    Serial.print("T_cruda:");
    Serial.print(cruda, 2);
    Serial.print(",T_filtrada:");
    Serial.print(filtrada, 2);
    Serial.print(",Alarma:");
    Serial.println(alarma ? 1 : 0);
  }

  if (oledDisponible && ahora - ultimaPantalla >= OLED_MS) {
    ultimaPantalla = ahora;
    actualizarPantalla();
  }
}
