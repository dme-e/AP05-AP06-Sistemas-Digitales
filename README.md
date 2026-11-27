# AP05-AP06-Sistemas-Digitales

Sistema de monitoreo de temperatura con LM35, OLED SSD1306 (I2C, dirección 0x3C) y alarma con LED sobre ESP32 DevKit V1. Práctica AP05-AP06 de Sistemas Digitales, 5to ciclo de Computación, UNL (27/11/2026). La guía especifica LCD 16x2; el montaje usa el OLED SSD1306.

## Estructura del repositorio

```
parte_a/parte_a.ino
parte_b/parte_b.ino
parte_c/parte_c.ino
evidencias/
  circuito_temperatura.jpeg
  esquema_circuito.png
  montaje.jpg
tablas.md
```

## Las partes

Parte A: muestreo LM35 cada 100 ms (GPIO34, ADC 0 dB), media móvil N=10, salida serial 115200 baud "T_cruda:xx.xx,T_filtrada:xx.xx".
Parte B: escáner I2C direcciones 1–126 (SDA=GPIO21, SCL=GPIO22, 100 kHz), reporta dispositivos encontrados por serial 115200 baud.
Parte C: lectura LM35 (100 ms) + filtro N=10 + histéresis alarma 28 °C encendido / 26 °C apagado (LED GPIO19) + OLED SSD1306 128x64 refresco 500 ms, serial "T_cruda:xx.xx,T_filtrada:xx.xx,Alarma:0/1".
Librerías: Arduino.h, Wire.h, Adafruit_GFX.h, Adafruit_SSD1306.h. Placa: ESP32 DevKit V1, baud 115200.

## Conexiones

| Componente | Conexión |
|---|---|
| LM35 +Vs | VIN (5 V) |
| LM35 Vout | GPIO34 |
| LM35 GND | GND |
| Condensador 100 nF | entre +Vs y GND del LM35 |
| OLED SSD1306 VCC | VIN |
| OLED SSD1306 GND | GND |
| OLED SSD1306 SDA | GPIO21 |
| OLED SSD1306 SCL | GPIO22 |
| LED + resistencia 330 Ω | GPIO19 (ánodo), cátodo → GND |

Seguridad: armar con USB desconectado; LM35 a VIN (5 V), nunca a 3V3.

## Equipo

| Integrante | Rol |
|---|---|
| Jaime Alejandro Landázuri Roman | Montaje |
| Alejandro Enmanuel Padilla | Parte A |
| Ivett Anahí Zaragocín Mora | Partes B y C |
| Domenica Anahí Rojas Curimilma | Evidencias, tablas y GitHub |
| Katheryn Melissa Contento Maldonado | Informe |