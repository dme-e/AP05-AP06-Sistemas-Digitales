# AP05–AP06 | Sistemas Digitales

**Sistema de monitoreo de temperatura con ESP32, sensor LM35, pantalla OLED SSD1306 y alarma LED.**

Proyecto desarrollado como parte de las prácticas AP05 y AP06 de la asignatura **Sistemas Digitales**, correspondiente al quinto ciclo de la carrera de Computación de la Universidad Nacional de Loja (UNL).

**Fecha:** 27 de noviembre de 2026.

---

## Descripción del proyecto

El proyecto consiste en implementar un sistema de monitoreo de temperatura utilizando un microcontrolador **ESP32 DevKit V1** y un sensor analógico **LM35**.

El sistema permite adquirir mediciones de temperatura, aplicar un filtro de media móvil para reducir fluctuaciones en las lecturas y visualizar los resultados mediante una pantalla OLED SSD1306. Además, incorpora una alarma visual mediante un LED que se activa o desactiva según los límites de temperatura establecidos, utilizando histéresis.

La práctica se divide en tres partes: adquisición y filtrado de datos, detección de dispositivos I2C e integración del sistema completo.

> **Nota:** La guía original contempla una pantalla LCD 16x2. Sin embargo, para este montaje se utilizó una pantalla OLED SSD1306 de 128x64 píxeles, con comunicación I2C y dirección 0x3C.

## Tecnologías y componentes

| Elemento | Descripción |
|---|---|
| Microcontrolador | ESP32 DevKit V1 |
| Sensor de temperatura | LM35 |
| Pantalla | OLED SSD1306 (128x64) |
| Comunicación | I2C |
| Dirección I2C | 0x3C |
| Indicador de alarma | LED |
| Resistencia | 330 Ω |
| Condensador | 100 nF |
| Entorno de desarrollo | Arduino IDE |
| Velocidad serial | 115200 baudios |

### Librerías utilizadas

- `Arduino.h`: funciones principales de Arduino.
- `Wire.h`: comunicación mediante protocolo I2C.
- `Adafruit_GFX.h`: funciones gráficas para la pantalla.
- `Adafruit_SSD1306.h`: control de la pantalla OLED SSD1306.

## Estructura del repositorio

```text
AP05-AP06-Sistemas-Digitales/
│
├── parte_a/
│   └── parte_a.ino
│
├── parte_b/
│   └── parte_b.ino
│
├── parte_c/
│   └── parte_c.ino
│
├── evidencias/
│   ├── circuito_temperatura.jpeg
│   ├── esquema_circuito.png
│   └── montaje.jpg
│
├── tablas.md
└── README.md
```

## Desarrollo de las prácticas

### Parte A. Adquisición y filtrado de temperatura

Se implementa la lectura analógica del sensor LM35 mediante el pin GPIO34 del ESP32.

**Características:**
- Intervalo de muestreo: 100 ms.
- Resolución de filtrado: media móvil de 10 muestras (N = 10).
- Atenuación ADC: 0 dB.
- Visualización de resultados mediante el monitor serial.

**Formato de salida serial:**

```text
T_cruda:xx.xx,T_filtrada:xx.xx
```

### Parte B. Detección de dispositivos I2C

Se desarrolla un escáner I2C para identificar los dispositivos conectados al bus y mostrar sus direcciones mediante el monitor serial.

**Características:**
- Rango de exploración: direcciones 1 a 126.
- SDA: GPIO21.
- SCL: GPIO22.
- Frecuencia de comunicación: 100 kHz.
- Velocidad serial: 115200 baudios.

### Parte C. Integración del sistema de monitoreo

Se integran los componentes y funcionalidades desarrollados en las partes anteriores para construir el sistema completo de monitoreo de temperatura.

**Características:**
- Lectura del sensor LM35 cada 100 ms.
- Filtrado mediante media móvil de 10 muestras.
- Visualización de temperatura en pantalla OLED SSD1306.
- Actualización de la pantalla cada 500 ms.
- Activación y desactivación de alarma mediante histéresis.
- Indicador visual mediante LED conectado al GPIO19.

**Umbrales de alarma:**

| Condición | Temperatura | Estado del LED |
|---|---:|---|
| Activación | 28 °C o superior | Encendido |
| Desactivación | 26 °C o inferior | Apagado |
| Zona de histéresis | Entre 26 °C y 28 °C | Conserva el estado anterior |

**Formato de salida serial:**

```text
T_cruda:xx.xx,T_filtrada:xx.xx,Alarma:0/1
```

Donde `Alarma:1` indica que la alarma está activa y `Alarma:0` indica que está desactivada.

## Conexiones del circuito

La siguiente tabla presenta las conexiones utilizadas para implementar el sistema:

| Componente | Pin o terminal | Conexión ESP32 |
|---|---|---|
| LM35 | +Vs | VIN (5 V) |
| LM35 | Vout | GPIO34 |
| LM35 | GND | GND |
| Condensador 100 nF | Terminales | Entre +Vs y GND del LM35 |
| OLED SSD1306 | VCC | VIN |
| OLED SSD1306 | GND | GND |
| OLED SSD1306 | SDA | GPIO21 |
| OLED SSD1306 | SCL | GPIO22 |
| LED | Ánodo | GPIO19 mediante resistencia de 330 Ω |
| LED | Cátodo | GND |

### Consideraciones de seguridad

- Realizar las conexiones con el ESP32 desconectado de la alimentación USB.
- Verificar la polaridad de los componentes antes de energizar el circuito.
- Conectar el LM35 a VIN (5 V), de acuerdo con el montaje implementado.
- Comprobar las conexiones de alimentación y tierra común antes de iniciar las pruebas.

## Evidencias del proyecto

En el directorio `evidencias/` se encuentran los archivos gráficos correspondientes al desarrollo y montaje de la práctica:

| Archivo | Descripción |
|---|---|
| `circuito_temperatura.jpeg` | Evidencia del circuito de monitoreo. |
| `esquema_circuito.png` | Esquema de conexiones de los componentes. |
| `montaje.jpg` | Fotografía del montaje físico. |

## Integrantes del equipo

| Integrante | Responsabilidad |
|---|---|
| Jaime Alejandro Landázuri Roman | Montaje del circuito. |
| Alejandro Enmanuel Padilla | Desarrollo de la Parte A. |
| Ivett Anahí Zaragocín Mora | Desarrollo de las Partes B y C. |
| Domenica Anahí Rojas Curimilma | Evidencias, tablas y gestión del repositorio en GitHub. |
| Katheryn Melissa Contento Maldonado | Elaboración del informe. |

---

**Universidad Nacional de Loja (UNL)**  
Carrera de Computación · Quinto ciclo  
Asignatura: Sistemas Digitales  
Prácticas: AP05–AP06 · 2026