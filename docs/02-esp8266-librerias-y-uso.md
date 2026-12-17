# 02 · ESP8266: pines, librerías y uso

## Pines (NodeMCU)
| Pin | Uso |
|---|---|
| D1 | LED (con 220 Ω): se enciende al detectar presencia |
| D2 | Servo de **agua** (rotación continua) |
| D3 | Servo de **croquetas** (posición, 0°–90°) |
| D5 | TRIG del sensor HC-SR04 |
| D6 | ECHO, **con divisor 1 kΩ / 2 kΩ** (el ESP8266 es de 3,3 V) |
| D4 | libre |

Sensor y servos a 5 V de fuente externa, **GND común** con la NodeMCU. Condensador 470 µF / 25 V entre rieles. Diagramas: `img/diagrama_comedero.png`, `img/esp8266-pinout.webp`.

## Consideraciones importantes
- **D3 = GPIO0**: si no sube el código o la placa no arranca, desconecta el cable de D3, sube y reconecta.
- **Servo de agua continuo**: no tiene posición. 90 = parado, 0 = un sentido, 180 = el otro. El código gira ~90°, espera, vuelve y hace `detach()` para que no se mueva solo. Si aún se mueve un poco, ajusta el potenciómetro de «centro» del servo.
- **Memoria**: TLS (BearSSL) consume mucho. Por eso el firmware final **no incluye** servidor web local, usa `setBufferSizes(512, 512)` y `PubSubClient`.
- **Sin bloqueos**: WiFi y MQTT reintentan sin esperar (cada 10 s) y el MQTT tiene `setSocketTimeout(4)`. Antes, esperar al WiFi o al broker congelaba el sensor y el LED tardaba en encender.
- **TLS en pruebas**: `red.setInsecure()` no valida el certificado. Antes de uso real: poner el certificado raíz de EMQX y hora por NTP.
- **WiFi**: solo 2.4 GHz. Con hotspot de iPhone activar *Maximizar compatibilidad*.
- `WiFi.persistent(false)` evita escribir la red en flash en cada arranque.

## Librerías
| Librería | Versión | Nota |
|---|---|---|
| núcleo esp8266 | 3.1.2 | placa `nodemcuv2` |
| PubSubClient | 2.8 | cliente MQTT; buffer por defecto 256 B, los mensajes de estado caben |
| Servo | del núcleo | en el ESP usa un timer por software |
| mqtt.js (web) | 5.10.1 | en `assets/vendor/`, no es del firmware |

## Sin límites de porciones
El firmware sirve croquetas y agua **sin tope diario ni espera entre porciones**; solo ignora una orden mientras el servo termina la porción en curso. Una detección = una porción (antirrebote: 2 lecturas con objeto para entrar, 2 sin objeto para salir; lectura cada 200 ms). En modo automático se sirven croquetas y, si `AGUA_EN_AUTO = true`, agua `RETRASO_AGUA_AUTO` ms después (3 s). El agua también se pide siempre con el botón de la web. Para que el agua sea solo manual, pon `AGUA_EN_AUTO = false`.

Ajustes en `firmware/comedero/comedero.ino`: `DISTANCIA_PRESENCIA` (30 cm), `TIEMPO_CROQUETAS`, `TIEMPO_AGUA`, `TIEMPO_GIRO_90`, `LECTURAS_PARA_CONFIRMAR`, `INTERVALO_MEDIDA`, `AGUA_EN_AUTO`, `RETRASO_AGUA_AUTO`.

## Subir el sketch
1. `python3 scripts/generar_secrets.py` (crea `secrets.h` desde `.env`).
2. Abrir `firmware/comedero/comedero.ino`, placa NodeMCU 1.0, puerto `/dev/ttyUSB0`.
3. Cerrar cualquier Monitor Serie abierto (`Device or resource busy`).
4. Subir y abrir el Monitor Serie a **115200**. Debe verse:
```
== Comedero: arrancando (115200 baud) ==
WiFi conectado, IP 172.x.x.x
MQTT conectado
dist=12.3 cm  presencia=1  auto=1  porciones=0  wifi=1  mqtt=1
```
Si ves símbolos raros justo al encender es normal (el arranque del chip va a 74880 baud).
