# AP05-AP06-Sistemas-Digitales

Sistema inteligente de monitoreo de temperatura: sensor **LM35**, pantalla **OLED SSD1306 (I2C)** y alarma con LED sobre **ESP32 DevKit V1**. Práctica AP05-AP06 de Sistemas Digitales — Quinto ciclo de Computación, UNL (27/11/2026). La guía pide LCD 16x2; el montaje usa un módulo OLED SSD1306 (dirección 0x3C).

## Estructura del repositorio

```
AP05-AP06/
├── parte_a/parte_a.ino   # Lectura del LM35 con filtro de media móvil
├── parte_b/parte_b.ino   # Escáner I2C para el módulo de la pantalla
├── parte_c/parte_c.ino   # Monitor con pantalla, alarma y LED
├── evidencias/           # Fotos y capturas de la práctica
│   ├── montaje.jpg
│   ├── serial_plotter.png
│   ├── lcd_alarma.jpg
│   └── esquema_circuito.png
└── tablas.md             # Tablas A, B y C (mediciones)
```

## Carga rápida

1. Abrí `parte_x.ino` en el Arduino IDE (cada sketch vive en su carpeta homónima).
2. Instalá la librería del display **SSD1306** (por ejemplo **Adafruit SSD1306** + Adafruit GFX) desde el Gestor de librerías.
3. Placa: **ESP32 Dev Module** (core esp32 3.x) · Monitor Serie / Serial Plotter a **115200** baudios.

## Las partes

### Parte A — Lectura del LM35 con filtro
- Muestreo cada 100 ms con `millis()` + `analogReadMilliVolts()` y **media móvil** en búfer circular.
- Salida para el Serial Plotter: `T_cruda:xx.x,T_filtrada:xx.x`.
- El tamaño **N** del filtro se cambia sin recargar: escribir `1`, `10` o `30` (final de línea: *Nueva línea*). Arranca con N = 10.
- Esperado: con N = 1 la filtrada sigue a la cruda (ruidosa y rápida); con N = 30 queda estable y tarda ≈ 3 s.

### Parte B — Escáner I2C
- Recorre las direcciones 1–126 del bus (SDA → GPIO21, SCL → GPIO22) e imprime la dirección del módulo de la pantalla.
- Dirección medida en la práctica: **0x3C** (chip **SSD1306**). La guía asume 0x27 o 0x3F (PCF8574) para la LCD 16x2.

### Parte C — Monitor con pantalla y alarma
| Requisito | Detalle |
|---|---|
| Fila 0 | `Temp:` + temperatura filtrada con 1 decimal + °C |
| Fila 1 | `Alarma:` + `SI` / `NO`, LED en **GPIO19** |
| Histéresis | Enciende a **28 °C**, apaga a **26 °C** |
| Refresco | Cada 500 ms con `millis()`, sin borrar toda la pantalla en el loop |

## Materiales y conexiones

| Componente | ESP32 |
|---|---|
| LM35 +Vs | **VIN (5 V)** |
| LM35 Vout | **GPIO34** |
| LM35 GND | GND |
| Condensador 100 nF («104») | entre +Vs y GND del LM35 |
| OLED SSD1306 VCC | **VIN** |
| OLED SSD1306 GND | GND |
| OLED SSD1306 SDA / SCL | **GPIO21 / GPIO22** |
| LED + resistencia 330 Ω | **GPIO19** (ánodo) · GND (cátodo) |

> **Atención:** armar siempre con el USB desconectado. El LM35 va a **VIN (5 V)**, nunca a 3V3. Si el LM35 se calienta, está al revés: desconectar ya. Si la pantalla no muestra texto, revisar SDA/SCL y la dirección I2C.

## Evidencias

Las evidencias viven en [`AP05-AP06/evidencias/`](AP05-AP06/evidencias/) y las mediciones en [`AP05-AP06/tablas.md`](AP05-AP06/tablas.md):

- [ ] `montaje.jpg` — foto del circuito completo
- [ ] `serial_plotter.png` — captura del Serial Plotter (Parte A, ideal con N = 30 sujetando el sensor)
- [ ] `lcd_alarma.jpg` — Pantalla con `Alarma:SI` y el LED encendido en la misma foto
- [ ] `tablas.md` completo — Tabla A (LM35), Tabla B (dirección I2C), Tabla C (alarma)

El esquema eléctrico vive en `evidencias/esquema_circuito.png` (Figura 2 del informe).

## Equipo

| Integrante | Rol |
|---|---|
| Jaime | Montaje |
| Alejo | Parte A (programa y mediciones) |
| Ivett | Partes B y C (programas) |
| Dome | Evidencias, tablas y GitHub |
| Melissa | Informe |
