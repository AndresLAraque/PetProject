# 03 · Probar primero en el Arduino UNO

El sketch `firmware/pruebas/arduino_uno/arduino_uno.ino` tiene **la misma lógica** que el del ESP8266 (antirrebote, croquetas con servo normal, agua con servo continuo, sin límites) pero sin WiFi ni MQTT. Si funciona aquí, el hardware está bien y solo queda la red.

## Conexiones (UNO)
| Pin | Uso |
|---|---|
| 2 | LED |
| 3 | Servo de agua (continuo) |
| 5 | TRIG |
| 6 | ECHO (el UNO es de 5 V: sin divisor) |
| 7 | Servo de croquetas |

Servos y sensor a 5 V de fuente externa con GND común. Diagrama: `img/diagrama_comedero_arduino.png`.

## Simulación en Tinkercad
`firmware/pruebas/arduino_uno/simulacion-tinkercad-arduino-uno.brd` es el circuito exportado de Tinkercad Circuits (formato EAGLE): Arduino UNO, HC-SR04, LED con resistencia y servos SG90. Sirve para revisar el cableado y probar `arduino_uno.ino` sin hardware. Se abre con EAGLE/Fusion o se vuelve a montar en Tinkercad con los pines de la tabla de arriba.

## Pasos
1. IDE: placa **Arduino Uno**, puerto del UNO (`/dev/ttyACM0`), Monitor Serie a **9600**.
2. Subir `arduino_uno.ino`.
3. Cada 2 s verás `dist=… presencia=… auto=… porciones=…`.
4. Comandos por el Monitor Serie: `c` croquetas, `a` agua, `m` modo automático on/off.
5. Acerca la mano a menos de 30 cm: el LED se enciende y, en modo auto, sale **una** porción de croquetas por visita y, 3 s después, el agua (`AGUA_EN_AUTO`).

## Antes, prueba solo los servos
`firmware/pruebas/test_servos/test_servos.ino` (para ESP8266, 115200) mueve D2 y D3 uno a uno e indica cuál. Sirve para saber qué servo es continuo y calibrar el centro.

## Del UNO al ESP
Los tiempos (`TIEMPO_CROQUETAS`, `TIEMPO_AGUA`, `TIEMPO_GIRO_90`, `DISTANCIA_PRESENCIA`) son los mismos: cópialos al sketch del ESP si los ajustaste. Cambian los pines (tabla en el doc 02) y que en el ESP el ECHO necesita divisor.

Comprobado: compila para `arduino:avr:uno` (6,4 KB de flash, 23 % de RAM).
