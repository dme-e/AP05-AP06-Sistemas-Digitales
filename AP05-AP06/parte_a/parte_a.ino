// AP05-AP06 - Parte A: lectura del LM35 con media móvil (ESP32 DevKit V1)
// Salida para el Serial Plotter: T_cruda:valor,T_filtrada:valor
// N se cambia sin recargar: escribir 1, 10 o 30 en el Monitor Serie o en la
// caja de texto del Serial Plotter (final de línea: "Nueva línea").

const int LM35_PIN = 34;            // Vout del LM35 en GPIO34
const unsigned long SAMPLE_MS = 100; // periodo de muestreo Ts = 100 ms
const int MAX_N = 30;               // tamaño máximo del búfer circular

float samples[MAX_N];               // búfer circular de muestras (°C)
int windowSize = 10;                // N actual de la media móvil
int head = 0;                       // posición donde entra la muestra nueva
int count = 0;                      // muestras válidas en el búfer (<= N)
float sum = 0;                      // suma de las muestras dentro de la ventana
unsigned long lastSample = 0;
String input = "";                  // texto recibido por el puerto serie

// Vacía el búfer al cambiar N para que la media no mezcle ventanas distintas
void resetFilter(int newN) {
  windowSize = newN;
  head = 0;
  count = 0;
  sum = 0;
}

// Agrega una muestra: la nueva reemplaza a la más antigua y devuelve la media
float movingAverage(float value) {
  if (count == windowSize) {
    sum -= samples[head];           // sale la muestra más antigua
  } else {
    count++;
  }
  samples[head] = value;
  sum += value;
  head = (head + 1) % windowSize;
  return sum / count;
}

// Lee números enviados por serie sin bloquear el muestreo
void readSerialN() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      int n = input.toInt();
      if (n >= 1 && n <= MAX_N) {
        resetFilter(n);
      }
      input = "";
    } else if (isDigit(c)) {
      input += c;
    }
  }
}

void setup() {
  Serial.begin(115200);
  analogSetAttenuation(ADC_0db);    // rango útil 100-950 mV = 10-95 °C
}

void loop() {
  readSerialN();

  unsigned long now = millis();
  if (now - lastSample >= SAMPLE_MS) {
    lastSample = now;

    int mv = analogReadMilliVolts(LM35_PIN); // mV calibrados
    float rawC = mv / 10.0;                  // LM35: 10 mV por °C
    float filteredC = movingAverage(rawC);

    Serial.print("T_cruda:");
    Serial.print(rawC, 1);
    Serial.print(",T_filtrada:");
    Serial.println(filteredC, 1);
  }
}
