// Version antigua: servidor web local en el ESP8266 (sin MQTT). Ya no se usa; se conserva como referencia.
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Servo.h>

const char* WIFI_NOMBRE = "tu_red_2.4GHz";   // cambia esto
const char* WIFI_CLAVE  = "tu_clave_wifi";   // cambia esto

const int LED_PIN   = D1;   // se enciende al detectar presencia
const int TRIG_PIN  = D5;
const int ECHO_PIN  = D6;   // con divisor 1k / 2k
const int CROQUETAS_PIN = D3;   // D3 = GPIO0: si no sube el codigo, desconecta este cable al subir
const int AGUA_PIN      = D2;

const int DISTANCIA_PRESENCIA = 30;          // cm

// Modo automatico: al detectar algo cerca se sirven croquetas y agua.
const bool AUTO_INICIAL = true;
const int LECTURAS_PARA_CONFIRMAR = 3;                     // lecturas seguidas (~1 s) para aceptar una deteccion
const unsigned long ESPERA_ENTRE_PORCIONES = 10000;        // ms minimos entre porciones automaticas (sube este valor en uso real)

// Croquetas: servo normal (posicion). Cerrado 0, abierto 90.
const int CROQUETAS_CERRADO = 0;
const int CROQUETAS_ABIERTO = 90;
const unsigned long TIEMPO_CROQUETAS = 700;  // ms abierto: mas tiempo = mas comida

// Agua: servo de ROTACION CONTINUA (no tiene posicion, solo gira por tiempo).
// 90 = detenido, 0 = gira a un lado, 180 = al otro. Hace lo mismo que el de croquetas:
// gira 90 grados, espera, y vuelve girando al reves otros 90 grados.
const int AGUA_DETENIDO = 90;
const int AGUA_IDA      = 0;
const int AGUA_VUELTA   = 180;
const unsigned long TIEMPO_GIRO_90 = 250;    // ms que tarda en girar 90 grados (1000 ms ~ una vuelta)
const unsigned long TIEMPO_AGUA    = 700;    // ms que se queda abierto: mas tiempo = mas agua

struct Dispensador {
  Servo servo;
  int pin;
  bool continuo;
  int fase = 0;                // 0 quieto, 1 abriendo/abierto, 2 abierto (espera), 3 cerrando
  unsigned long inicio = 0;

  bool activo() { return fase != 0; }

  void parar() {
    servo.write(continuo ? AGUA_DETENIDO : CROQUETAS_CERRADO);
  }
  void iniciar() {
    if (continuo) return;      // sin senal = quieto
    servo.attach(pin, 500, 2400);
    servo.write(CROQUETAS_CERRADO);
  }
  void servir() {
    if (fase) return;
    inicio = millis();
    fase = 1;
    if (continuo) { servo.attach(pin, 500, 2400); servo.write(AGUA_IDA); }
    else servo.write(CROQUETAS_ABIERTO);
  }
  void revisar() {
    if (!fase) return;
    unsigned long t = millis() - inicio;
    if (!continuo) {
      if (t >= TIEMPO_CROQUETAS) { servo.write(CROQUETAS_CERRADO); fase = 0; }
      return;
    }
    if (fase == 1 && t >= TIEMPO_GIRO_90) { servo.write(AGUA_DETENIDO); fase = 2; }
    else if (fase == 2 && t >= TIEMPO_GIRO_90 + TIEMPO_AGUA) { servo.write(AGUA_VUELTA); fase = 3; }
    else if (fase == 3 && t >= 2 * TIEMPO_GIRO_90 + TIEMPO_AGUA) {
      servo.write(AGUA_DETENIDO); delay(50); servo.detach(); fase = 0;
    }
  }
};

ESP8266WebServer server(80);
Dispensador croquetas, agua;
float distancia = -1;                        // -1 = sin lectura
bool automatico = AUTO_INICIAL;
bool detectado = false;                      // deteccion confirmada (con antirrebote)
int aVista = 0, sinVista = 0;
unsigned long ultimaPorcion = 0;
int porcionesAuto = 0;

const char PAGINA[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Comedero</title>
<style>
  *{box-sizing:border-box;margin:0}
  body{min-height:100vh;display:grid;place-items:center;padding:20px;
    font-family:system-ui,sans-serif;background:#0f172a;color:#e2e8f0}
  section{width:100%;max-width:420px;padding:28px 24px;text-align:center;
    background:#1e293b;border-radius:24px;box-shadow:0 20px 50px #0006}
  h1{font-size:1.2rem;font-weight:600;opacity:.85}
  #valor{font-size:4.2rem;font-weight:700;margin:14px 0 2px;font-variant-numeric:tabular-nums}
  #valor small{font-size:1.4rem;font-weight:400;opacity:.7;margin-left:6px}
  #estado{display:inline-block;padding:8px 18px;border-radius:99px;background:#334155;font-weight:600}
  #estado.si{background:#22c55e;color:#052e16}
  #estado.error{background:#ef4444;color:#fff}
  #barra{height:14px;margin:22px 0 6px;border-radius:99px;background:#334155;position:relative;overflow:hidden}
  #relleno{height:100%;width:0;background:#38bdf8;border-radius:99px;transition:width .25s}
  #umbral{position:absolute;top:0;bottom:0;width:2px;background:#fbbf24}
  .escala{display:flex;justify-content:space-between;font-size:.75rem;opacity:.6}
  canvas{width:100%;height:150px;margin-top:20px;background:#0f172a;border-radius:12px}
  .datos{display:flex;justify-content:space-around;margin-top:16px;font-size:.85rem}
  .datos b{display:block;font-size:1.2rem;font-variant-numeric:tabular-nums}
  .datos span{opacity:.65}
  button{width:100%;margin-top:12px;padding:16px;border:0;border-radius:14px;
    font-size:1.05rem;font-weight:600;cursor:pointer;background:#fbbf24;color:#0f172a}
  #agua{background:#38bdf8}
  .auto{background:#334155;color:#e2e8f0}
  .auto.on{background:#22c55e;color:#052e16}
  button:disabled{background:#475569;color:#94a3b8;cursor:default}
</style>
</head>
<body>
<section>
  <h1>Comedero</h1>
  <div id="valor">--<small>cm</small></div>
  <div id="estado">Conectando...</div>
  <div id="barra"><div id="relleno"></div><div id="umbral"></div></div>
  <div class="escala"><span>0</span><span>50</span><span>100 cm</span></div>
  <canvas id="grafica" width="420" height="150"></canvas>
  <div class="datos">
    <div><b id="min">--</b><span>minimo</span></div>
    <div><b id="prom">--</b><span>promedio</span></div>
    <div><b id="max">--</b><span>maximo</span></div>
  </div>
  <button id="comida">Servir croquetas</button>
  <button id="agua">Servir agua</button>
  <button id="auto" class="auto">Modo automático</button>
</section>
<script>
  const MAX_CM = 100, PUNTOS = 60;
  const $ = id => document.getElementById(id);
  const historial = [];

  function dibujar() {
    const c = $('grafica'), g = c.getContext('2d'), w = c.width, h = c.height;
    g.clearRect(0, 0, w, h);
    const y = v => h - 8 - (Math.min(v, MAX_CM) / MAX_CM) * (h - 16);
    g.strokeStyle = '#fbbf24'; g.setLineDash([4, 4]); g.beginPath();
    g.moveTo(0, y(umbral)); g.lineTo(w, y(umbral)); g.stroke(); g.setLineDash([]);
    g.strokeStyle = '#38bdf8'; g.lineWidth = 2; g.beginPath();
    let abierto = false;
    historial.forEach((v, i) => {
      const x = i * w / (PUNTOS - 1);
      if (v < 0) { abierto = false; return; }
      abierto ? g.lineTo(x, y(v)) : g.moveTo(x, y(v));
      abierto = true;
    });
    g.stroke();
  }

  let umbral = 30;
  async function actualizar() {
    try {
      const d = await (await fetch('/estado', {cache: 'no-store'})).json();
      umbral = d.umbral;
      $('umbral').style.left = (umbral / MAX_CM * 100) + '%';
      const ok = d.distancia >= 0;
      $('valor').innerHTML = (ok ? d.distancia.toFixed(1) : '--') + '<small>cm</small>';
      $('relleno').style.width = (ok ? Math.min(d.distancia, MAX_CM) : 0) + '%';
      $('estado').className = !ok ? 'error' : d.presencia ? 'si' : '';
      $('estado').textContent = !ok ? 'Sin lectura (revisa cables)' :
        d.presencia ? 'Mascota presente' : 'Nadie cerca';
      historial.push(d.distancia);
      comida.disabled = d.sirviendo;
      agua.disabled = d.sirviendoAgua;
      auto.className = 'auto' + (d.auto ? ' on' : '');
      auto.textContent = 'Modo automático: ' + (d.auto ? 'ACTIVADO' : 'apagado') + ' (' + d.porciones + ' porciones)';
    } catch (e) {
      $('estado').className = 'error';
      $('estado').textContent = 'Sin conexión con la placa';
      historial.push(-1);
    }
    if (historial.length > PUNTOS) historial.shift();
    const v = historial.filter(x => x >= 0);
    if (v.length) {
      $('min').textContent = Math.min(...v).toFixed(1);
      $('max').textContent = Math.max(...v).toFixed(1);
      $('prom').textContent = (v.reduce((a, b) => a + b) / v.length).toFixed(1);
    }
    dibujar();
  }
  const comida = $('comida'), agua = $('agua'), auto = $('auto');
  async function servir(boton, ruta) {
    boton.disabled = true;
    try { await fetch(ruta, {method: 'POST'}); } catch (e) {}
  }
  comida.onclick = () => servir(comida, '/croquetas');
  agua.onclick = () => servir(agua, '/agua');
  auto.onclick = () => fetch('/auto', {method: 'POST'});
  actualizar();
  setInterval(actualizar, 300);
</script>
</body>
</html>
)HTML";

bool hayPresencia() {
  return distancia > 0 && distancia <= DISTANCIA_PRESENCIA;
}

void medirDistancia() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long duracion = pulseIn(ECHO_PIN, HIGH, 25000);
  distancia = duracion ? duracion / 58.0 : -1;
  digitalWrite(LED_PIN, hayPresencia());

  // Antirrebote: hacen falta varias lecturas seguidas para entrar o salir
  if (hayPresencia()) { aVista++; sinVista = 0; } else { sinVista++; aVista = 0; }
  if (!detectado && aVista >= LECTURAS_PARA_CONFIRMAR) {
    detectado = true;                        // nueva deteccion
    bool listo = porcionesAuto == 0 || millis() - ultimaPorcion >= ESPERA_ENTRE_PORCIONES;
    if (automatico && listo && !croquetas.activo() && !agua.activo()) {
      croquetas.servir();
      agua.servir();
      ultimaPorcion = millis();
      porcionesAuto++;
      Serial.println("Deteccion: sirviendo croquetas y agua");
    }
  }
  if (detectado && sinVista >= LECTURAS_PARA_CONFIRMAR) detectado = false;
}

void enviarEstado() {
  String json = "{\"distancia\":" + String(distancia, 1) +
                ",\"umbral\":" + String(DISTANCIA_PRESENCIA) +
                ",\"auto\":" + (automatico ? "true" : "false") +
                ",\"porciones\":" + String(porcionesAuto) +
                ",\"presencia\":" + (hayPresencia() ? "true" : "false") +
                ",\"sirviendo\":" + (croquetas.activo() ? "true" : "false") +
                ",\"sirviendoAgua\":" + (agua.activo() ? "true" : "false") + "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  croquetas.pin = CROQUETAS_PIN; croquetas.continuo = false;
  agua.pin = AGUA_PIN;           agua.continuo = true;
  croquetas.iniciar();
  agua.iniciar();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NOMBRE, WIFI_CLAVE);
  Serial.print("\nConectando");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  server.on("/", []() { server.send_P(200, "text/html", PAGINA); });
  server.on("/estado", enviarEstado);
  server.on("/croquetas", HTTP_POST, []() { croquetas.servir(); server.send(204); });
  server.on("/auto", HTTP_POST, []() { automatico = !automatico; server.send(204); });
  server.on("/agua", HTTP_POST, []() { agua.servir(); server.send(204); });
  server.begin();
}

void loop() {
  static unsigned long ultimaMedida = 0, ultimoAviso = 0;
  server.handleClient();

  croquetas.revisar();
  agua.revisar();
  if (millis() - ultimaMedida >= 300) {
    ultimaMedida = millis();
    medirDistancia();
  }
  if (millis() - ultimoAviso >= 5000) {
    ultimoAviso = millis();
    Serial.print("\nAbre en el navegador: http://");
    Serial.println(WiFi.localIP());
  }
}
