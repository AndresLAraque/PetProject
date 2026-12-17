# IA LAB · PetWorld + Comedero inteligente

Sitio estático (Vercel) con la exposición de IA LAB y el panel de un **comedero real**: un ESP8266 con sensor ultrasónico y dos servos que habla por MQTT con el navegador.

```
Navegador (Vercel, estático) <-- WSS 8084 -->  EMQX Cloud  <-- TLS 8883 -->  ESP8266
```

## Estructura: un solo `index.html`

Sin servidor, sin backend y sin build. Las «rutas» son secciones de **una sola página** que se muestran según el hash de la URL: `index.html#/academia`, `#/petworld`… (`assets/js/router.js`).

```
index.html               TODA la web: cabecera, 8 rutas (<div class="ruta" data-ruta="…">), pie
assets/css/              base.css (común) + un CSS por ruta
assets/js/               router.js, nav.js, un JS por ruta, asistentes.js, comedero-relay.js
assets/panel-comedero.html  panel MQTT (iframe al final de la ruta Modelos 3D; no es una ruta)
assets/img/              imágenes en WebP (perros, gatos, vlog)
assets/modelos3d/        animales y museo 3D (Three.js), en iframes bajo demanda
assets/juegos/           juegos 3D del equipo (cargan al pulsar «Jugar»)
assets/vendor/           mqtt.min.js 5.10.1 local (sin CDN)
firmware/comedero/       sketch FINAL del ESP8266 (MQTT)     <- el que se sube a la placa
firmware/pruebas/        arduino_uno (sketch + simulación Tinkercad, probar antes del ESP) y test_servos
firmware/legado/         versión antigua con página web local (ya no se usa)
docs/                    guías paso a paso (empieza por 01)
scripts/                 generar_secrets.py, optimizar_imagenes.py
.env / .env.example      claves de WiFi, EMQX, GitHub y Vercel (el .env NO se sube)
vercel.json  .vercelignore
```

| Ruta | URL |
|---|---|
| Inicio | `index.html` o `index.html#/` |
| Academia IA | `#/academia` |
| PetWorld | `#/petworld` |
| Modelos 3D + panel del comedero | `#/modelos-3d` |
| Museo 3D | `#/museo-3d` |
| Juegos 3D | `#/juegos-3d` |
| Comedero | `#/comedero` (atajo: abre Modelos 3D y despliega el panel) |
| Vlog | `#/vlog` |
| Créditos | `#/creditos` |

## Arranque rápido (proyecto nuevo en ~15 min)

1. `cp .env.example .env` y rellena WiFi + EMQX ([docs/04](docs/04-mqtt-emqx.md)).
2. `python3 scripts/generar_secrets.py` → crea `firmware/comedero/secrets.h`.
3. Prepara el equipo y el IDE: [docs/01](docs/01-instalacion-linux-arduino.md) y [docs/02](docs/02-esp8266-librerias-y-uso.md).
4. Prueba la lógica en el Arduino UNO: [docs/03](docs/03-prueba-con-arduino-uno.md).
5. Sube `firmware/comedero/comedero.ino` al ESP8266 y mira el Monitor Serie (115200).
6. Publica en Vercel: [docs/05](docs/05-vercel.md). Abre `#/comedero` y entra con usuario `web`.

## Ver la web en local
Abre `index.html` con doble clic (o `xdg-open index.html`). No hace falta ningún servidor: todas las rutas son relativas.

## Documentación

| Archivo | Contenido |
|---|---|
| [01-instalacion-linux-arduino.md](docs/01-instalacion-linux-arduino.md) | driver CH340, brltty, permisos, Arduino IDE, núcleo ESP8266 |
| [02-esp8266-librerias-y-uso.md](docs/02-esp8266-librerias-y-uso.md) | pines, librerías, memoria, servos, TLS, subir el sketch |
| [03-prueba-con-arduino-uno.md](docs/03-prueba-con-arduino-uno.md) | probar sensor y servos en el UNO antes del ESP |
| [04-mqtt-emqx.md](docs/04-mqtt-emqx.md) | cómo se conectó MQTT, temas, usuarios y qué archivos intervienen |
| [05-vercel.md](docs/05-vercel.md) | despliegue, caché, comprobaciones |
| [06-imagenes-y-assets.md](docs/06-imagenes-y-assets.md) | actualizar imágenes, juegos y modelos sin pesar de más |
| [07-problemas-comunes.md](docs/07-problemas-comunes.md) | síntomas y soluciones |

## Seguridad en una línea
`.env` y `secrets.h` están en `.gitignore`; `.vercelignore` impide que firmware, docs y claves lleguen a Vercel. La web pide servidor, usuario y clave al entrar y los guarda solo en `sessionStorage`.
