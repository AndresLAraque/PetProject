# 07 · Problemas comunes

| Síntoma | Causa / solución |
|---|---|
| `/dev/ttyUSB0` no aparece | `brltty` instalado: `sudo apt remove brltty` y reconectar |
| `Permission denied` en el puerto | `sudo usermod -aG dialout $USER` y reiniciar sesión |
| `Device or resource busy` | cerrar el Monitor Serie del IDE (o Arduino Cloud) |
| No sube / la placa no arranca | desconectar el cable de D3 (GPIO0), subir, reconectar |
| `OTA upload not supported` | elegir `/dev/ttyUSB0`, no el puerto de red |
| `SyntaxWarning: "\s"` al compilar | se puede ignorar |
| Monitor Serie vacío | velocidad 115200 (ESP) o 9600 (UNO); pulsar RST; probar otro cable USB (no solo carga) |
| LED tarda en encender | era WiFi/MQTT bloqueando el `loop`; ya no bloquean (doc 02) |
| LED tenue | cable y código deben usar el mismo pin (D1) |
| No conecta al hotspot iPhone | activar *Maximizar compatibilidad* (2.4 GHz) |
| `MQTT fallo, estado 4` | usuario o clave de `placa` mal en `.env`; regenerar `secrets.h` |
| La web dice «Sin conexión al servidor» | host/usuario/clave, puerto 8084 (WSS) y que el usuario `web` exista |
| Servo de agua se mueve solo | ajustar el centro del servo; el código ya hace `detach()` |
| Servos reinician la placa | fuente externa de 5 V, GND común y condensador de 470 µF |
| Compilar/subir muy lento | disco casi lleno, dos navegadores abiertos, IDE con mucha RAM (doc 01 §6) |
