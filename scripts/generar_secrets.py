#!/usr/bin/env python3
"""Crea firmware/comedero/secrets.h a partir de .env (una sola fuente de claves)."""
import pathlib, sys
raiz = pathlib.Path(__file__).resolve().parent.parent
env = {}
for linea in (raiz / ".env").read_text(encoding="utf-8").splitlines():
    linea = linea.split("#", 1)[0].strip() if not linea.strip().startswith(("WIFI", "MQTT")) else linea.strip()
    if "=" not in linea:
        continue
    k, v = linea.split("=", 1)
    env[k.strip()] = v.split("  #", 1)[0].split(" #", 1)[0].strip().strip('"')
faltan = [k for k in ("WIFI_NOMBRE", "WIFI_CLAVE", "MQTT_HOST", "MQTT_USUARIO_PLACA", "MQTT_CLAVE_PLACA") if not env.get(k)]
if faltan:
    sys.exit("Faltan en .env: " + ", ".join(faltan))
esc = lambda s: s.replace("\\", "\\\\").replace('"', '\\"')
destino = raiz / "firmware" / "comedero" / "secrets.h"
destino.write_text(
    "// Generado por scripts/generar_secrets.py desde .env. NO se sube a ningun repositorio.\n"
    "#pragma once\n"
    f'const char* WIFI_NOMBRE  = "{esc(env["WIFI_NOMBRE"])}";\n'
    f'const char* WIFI_CLAVE   = "{esc(env["WIFI_CLAVE"])}";\n'
    f'const char* MQTT_HOST    = "{esc(env["MQTT_HOST"])}";\n'
    f'const char* MQTT_USUARIO = "{esc(env["MQTT_USUARIO_PLACA"])}";\n'
    f'const char* MQTT_CLAVE   = "{esc(env["MQTT_CLAVE_PLACA"])}";\n',
    encoding="utf-8")
destino.chmod(0o600)
print("Escrito", destino.relative_to(raiz))
