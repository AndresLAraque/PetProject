#!/usr/bin/env python3
"""Convierte PNG/JPG a WebP y los deja listos para la web.
Uso:  python3 scripts/optimizar_imagenes.py CARPETA_DE_ORIGEN assets/img/DESTINO [ancho_max]
Ej.:  python3 scripts/optimizar_imagenes.py ~/Descargas/gatos assets/img/gatos 640
Requiere:  pip install pillow
Nombres: se pasan a minusculas sin tildes ni espacios (Gato Persa.PNG -> gato-persa.webp)."""
import os, re, sys, unicodedata
from PIL import Image
if len(sys.argv) < 3:
    sys.exit(__doc__)
origen, destino = sys.argv[1], sys.argv[2]
ancho = int(sys.argv[3]) if len(sys.argv) > 3 else 1200
os.makedirs(destino, exist_ok=True)
for f in sorted(os.listdir(origen)):
    if not f.lower().endswith((".png", ".jpg", ".jpeg", ".webp")):
        continue
    nombre = unicodedata.normalize("NFKD", os.path.splitext(f)[0]).encode("ascii", "ignore").decode().lower()
    nombre = re.sub(r"[^a-z0-9]+", "-", nombre).strip("-")
    im = Image.open(os.path.join(origen, f))
    im = im.convert("RGBA" if "A" in im.mode else "RGB")
    if im.width > ancho:
        im = im.resize((ancho, round(im.height * ancho / im.width)), Image.LANCZOS)
    salida = os.path.join(destino, nombre + ".webp")
    im.save(salida, "WEBP", quality=80, method=6)
    print(f, "->", salida, os.path.getsize(salida) // 1024, "KB")
