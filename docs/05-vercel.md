# 05 · Despliegue en Vercel

Sitio 100 % estático: no hay build ni variables de entorno en Vercel (las claves se escriben en el navegador al entrar).

## Primera vez
1. Sube el proyecto a GitHub (repo en `.env` → `GITHUB_REPO`). Comprueba antes: `git status` no debe mostrar `.env` ni `secrets.h`.
2. vercel.com → *Add New > Project* → importa el repositorio.
3. *Framework Preset*: **Other**. *Build Command* y *Output Directory*: vacíos. *Root Directory*: la raíz de este proyecto.
4. Deploy. Anota la URL en `.env` → `VERCEL_URL`.

## Qué hacen los archivos de la raíz
- `vercel.json`: caché de 7 días para `/assets/*` (con revalidación) y cabeceras `nosniff` y `Referrer-Policy`.
- `.vercelignore`: deja fuera `.env`, `firmware/`, `docs/`, `scripts/` y los `.md`.

## Cada cambio
`git push` → Vercel publica solo. Cada rama genera una vista previa.

## Rutas
Una sola página: `https://TU-PROYECTO.vercel.app/#/academia`, `#/petworld`, `#/modelos-3d`, `#/museo-3d`, `#/juegos-3d`, `#/vlog`, `#/creditos`; `#/comedero` es un atajo que abre `#/modelos-3d` y despliega el panel. Como el hash no llega al servidor, **no hacen falta rewrites** en `vercel.json`. El panel del comedero es `assets/panel-comedero.html`, cargado en un iframe debajo de los animales (ruta Modelos 3D).

## Comprobaciones
- Cada ruta abre con su hash (prueba también recargando la página estando en `#/vlog`).
- Desde el celular con datos móviles se sirve comida: valida el camino completo web → EMQX → placa.
- `/.env` y `/firmware/comedero/secrets.h` deben dar 404 en la URL pública.
- Si cambias archivos de `assets/` con el mismo nombre y no se ve, es la caché de 7 días: renómbralos o recarga forzada.
