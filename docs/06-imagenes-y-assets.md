# 06 · Imágenes y recursos (peso del sitio)

Al reorganizar, las imágenes pasaron de **58,7 MB (PNG/JPEG) a 5,9 MB (WebP)**; el proyecto de 115 MB quedó en ~66 MB (la mayoría es el historial `.git`).

## Actualizar o añadir imágenes
```bash
pip install pillow
python3 scripts/optimizar_imagenes.py ORIGEN assets/img/gatos 640      # fichas de mascotas: 640 px
python3 scripts/optimizar_imagenes.py ORIGEN assets/img/vlog/tema 1200 # vlog: 1200 px
```
Convierte a WebP (calidad 80), baja el ancho máximo y pone el nombre en minúsculas sin tildes ni espacios. Después referencia en el HTML `/assets/img/…/archivo.webp` con `loading="lazy" decoding="async"`.

## Reglas para no pesar de más
- Una sola página: solo se muestra la ruta activa; las imágenes `loading="lazy"` de rutas ocultas no se descargan.
- Lo pesado se carga **bajo demanda**: modelos 3D (botón «Ver modelos 3D»), juegos (botón «Jugar»), asistentes 3D (al terminar la carga y con el navegador libre; no se cargan con ahorro de datos ni en pantallas pequeñas).
- Imágenes del vlog en paneles ocultos no se descargan hasta abrir el panel.
- Los modelos y juegos son HTML sueltos con Three.js; los modelos usan `three.min.js` local (`assets/modelos3d/`), los juegos lo traen de cdnjs.

## Añadir un juego o modelo
- Juego: `assets/juegos/<autor>/<nombre-en-minusculas>.html` y un botón `.game-btn` con `data-game-src` en `index.html` (ruta juegos-3d).
- Modelo de museo: `assets/modelos3d/museo/<nombre>.html` y un botón en `index.html` (ruta museo-3d).
- Animal: `assets/modelos3d/<animal>-3d.html` + `comedero-link.js` (hace que coma/beba cuando el comedero real sirve).

## Añadir una ruta nueva
1. En `index.html`: un `<div class="ruta" data-ruta="mi-ruta" data-titulo="Mi ruta" hidden>…</div>` dentro de `<main id="app">` y un `<li><a href="#/mi-ruta" data-nav="mi-ruta">` en el menú.
2. Su CSS en `assets/css/` (enlazado en el `<head>`) y su JS en `assets/js/` (con `defer`, al final del `<body>`).
3. Un iframe pesado: ponle `data-ruta-src="…"` en vez de `src`; el router lo carga al entrar a la ruta.
