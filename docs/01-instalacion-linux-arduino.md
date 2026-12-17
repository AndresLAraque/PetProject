# 01 · Instalación en Linux (Ubuntu) y Arduino IDE

Equipo de referencia: MacBook Pro con Ubuntu, kernel 6.8. Placa: NodeMCU ESP8266 con USB-serie **CH340** (`1a86:7523`).

## 1. Driver USB: no hay que instalar nada
El kernel ya trae `ch341`. El driver de 2014 que venía en la carpeta `CH341SER_LINUX` (kernels 2.6 a 3.13) **no hace falta** y no se incluye en este proyecto.

```bash
modinfo ch341          # el driver existe
lsusb | grep 1a86      # aparece 1a86:7523
```

## 2. brltty quita el puerto (problema resuelto)
`brltty` (pantallas braille) se queda con el CH340 y `/dev/ttyUSB0` desaparece.

```bash
sudo apt remove brltty         # solo si no usas dispositivo braille
# desconecta y vuelve a conectar la placa
ls -l /dev/ttyUSB*             # debe aparecer /dev/ttyUSB0
```

## 3. Permisos del puerto
```bash
sudo usermod -aG dialout $USER   # cerrar sesión y volver a entrar
```

## 4. Arduino IDE (snap) y núcleo ESP8266
1. *Archivo > Preferencias > URLs adicionales*: `https://arduino.esp8266.com/stable/package_esp8266com_index.json`
2. *Herramientas > Placa > Gestor de tarjetas*: instalar **esp8266 3.1.2**.
3. *Gestor de librerías*: instalar **PubSubClient 2.8** (Nick O'Leary). `Servo` y `ESP8266WiFi` vienen con el núcleo.
4. Placa **NodeMCU 1.0 (ESP-12E Module)**, puerto **/dev/ttyUSB0**, Monitor Serie a **115200**.

## 5. Compilar sin abrir el IDE (útil para comprobar)
El snap trae `arduino-builder`:
```bash
B=/snap/arduino/current; P=~/snap/arduino/current/.arduino15/packages
$B/arduino-builder -compile -hardware $B/hardware -hardware $P -tools $B/tools-builder -tools $P \
  -libraries ~/snap/arduino/current/Arduino/libraries -fqbn esp8266:esp8266:nodemcuv2 \
  -build-path /tmp/build firmware/comedero/comedero.ino      # mkdir -p /tmp/build antes
```
Resultado de referencia: ~355 KB de flash (33 %), 36 % de RAM.

## 6. Equipo lento al programar
Compilar el ESP8266 es pesado. Lo que más ayudó a diagnosticar: disco casi lleno (97 %), Chrome y Brave abiertos a la vez y el IDE con ~700 MB de RAM. Libera disco (`~/.cache`, `~/snap`), cierra un navegador y compila con el IDE solo.
