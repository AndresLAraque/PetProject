# 04 · Cómo se conectó MQTT (EMQX Cloud)

```
Navegador (Vercel) <-- WSS :8084 -->  EMQX Cloud  <-- TLS :8883 -->  ESP8266
```
Historia corta: se probó Arduino Cloud (descartado) y HiveMQ (quedan notas sueltas fuera del proyecto) y se terminó con **EMQX Cloud Serverless**. Vercel solo sirve archivos; no hay backend.

## 1. Crear el broker
1. Cuenta en emqx.com/cloud → **Serverless** → crear deployment (región `eu-central-1` en este proyecto).
2. En la vista del deployment anota el **host** (`xxxx.ala.REGION.emqxsl.com` o `…aka…`) y los puertos: **8883** (MQTT/TLS) y **8084** (WebSocket seguro).
3. *Access Control > Authentication > Add*: crea dos usuarios:
   - `placa`: la usa el ESP8266.
   - `web`: la usa el navegador.
4. (Recomendado) *Access Control > Authorization (ACL)*: `placa` publica `comedero/estado|evento|conexion` y lee `comedero/orden`; `web` hace lo contrario. Si no restringes temas, trata la clave de `web` como acceso total.
5. Guarda host, usuarios y claves en `.env`.

## 2. Temas
| Tema | Publica | Contenido |
|---|---|---|
| `comedero/orden` | web | `{"accion":"croquetas"}`, `{"accion":"agua"}` o `{"accion":"auto","valor":true}` (QoS 0, **sin retener**) |
| `comedero/estado` | placa, cada 1 s, retenido | `{"distancia":12.3,"umbral":30,"auto":true,"porciones":4,"presencia":true,"croquetas":false,"agua":false}` |
| `comedero/evento` | placa | `{"tipo":"deteccion"}` / `{"tipo":"porcion","origen":"auto"}` / `{"tipo":"agua","origen":"web"}` |
| `comedero/conexion` | placa / broker | `online` / `offline` (retenido, **última voluntad**) |

La placa decide: el modo automático corre aunque no haya internet; MQTT solo sirve para ver el estado y pedir cosas.

## 3. Archivos que intervienen
| Archivo | Papel |
|---|---|
| `.env` | única fuente de claves (WiFi, host, usuarios) |
| `scripts/generar_secrets.py` | de `.env` genera `firmware/comedero/secrets.h` |
| `firmware/comedero/secrets.h` | `WIFI_*`, `MQTT_HOST/USUARIO/CLAVE` (ignorado por git) |
| `firmware/comedero/comedero.ino` | conecta por TLS 8883, publica estado, recibe órdenes, última voluntad |
| `assets/panel-comedero.html` | login + `mqtt.connect('wss://HOST:8084/mqtt')`, gráfica y botones |
| `assets/vendor/mqtt.min.js` | mqtt.js 5.10.1 |
| `assets/js/comedero-relay.js` | recibe del panel (postMessage) el chip «Comedero en línea» y abre y hace comer/beber a los animales 3D si estás en `#/modelos-3d` (si estás en otra ruta, la acción espera 20 s) |

## 4. Cómo se usa la web
Abre `#/comedero` (Modelos 3D, bajando al panel), escribe servidor (host), usuario `web` y su clave. Se guardan solo en `sessionStorage` (se borran al cerrar la pestaña). Nunca van en el código ni en el repositorio.

## 5. Comprobar la conexión
- Monitor Serie de la placa: `MQTT conectado`. Si falla: `MQTT fallo, estado N` (−2 sin red/host, 4 usuario o clave mal, 5 sin permiso).
- Cliente de prueba de EMQX (WebSocket): suscribirse a `comedero/#` y ver llegar el estado cada segundo.
- Quedan pendientes antes de uso real: certificado raíz en vez de `setInsecure()` y ACL por usuario.
