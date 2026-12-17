// Comedero con MQTT (EMQX Cloud). Las claves van en secrets.h (genera con scripts/generar_secrets.py o copia secrets.example.h).
// Librerias: PubSubClient (Nick O'Leary). Placa: NodeMCU 1.0 (ESP8266).
#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <Servo.h>
#include "secrets.h"

const int LED_PIN   = D1;   // se enciende al detectar presencia
const int TRIG_PIN  = D5;
const int ECHO_PIN  = D6;   // con divisor 1k / 2k
const int CROQUETAS_PIN = D3;   // D3 = GPIO0: si no sube el codigo, desconecta este cable al subir
const int AGUA_PIN      = D2;

const char* T_ORDEN    = "comedero/orden";
const char* T_ESTADO   = "comedero/estado";
const char* T_EVENTO   = "comedero/evento";
const char* T_CONEXION = "comedero/conexion";

const int DISTANCIA_PRESENCIA = 30;          // cm

// Modo automatico: al detectar algo cerca se sirven croquetas y, si AGUA_EN_AUTO es true, agua unos segundos despues.
// El agua tambien se puede pedir siempre desde la web (boton Agua), este o no el modo automatico.
// Sin limites de porciones: solo se espera a que el servo termine la porcion en curso.
const bool AUTO_INICIAL = true;
const bool AGUA_EN_AUTO = true;                            // false = el agua solo por orden desde la web
const unsigned long RETRASO_AGUA_AUTO = 3000;              // ms entre las croquetas y el agua (modo automatico)
const int LECTURAS_PARA_CONFIRMAR = 2;                     // lecturas seguidas (~0.4 s) para aceptar una deteccion
const unsigned long INTERVALO_MEDIDA = 200;                // ms entre lecturas del sensor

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


WiFiClientSecure red;
PubSubClient mqtt(red);
Dispensador croquetas, agua;
float distancia = -1;                        // -1 = sin lectura
bool automatico = AUTO_INICIAL;
bool detectado = false;                      // deteccion confirmada (con antirrebote)
int aVista = 0, sinVista = 0;
int porciones = 0;                           // porciones de croquetas servidas desde que arranco la placa
bool aguaPendiente = false;                  // agua automatica en espera
unsigned long inicioEsperaAgua = 0;

bool hayPresencia() {
  return distancia > 0 && distancia <= DISTANCIA_PRESENCIA;
}

void evento(const char* tipo, const char* origen = nullptr) {
  String j = String("{\"tipo\":\"") + tipo + "\"";
  if (origen) j += String(",\"origen\":\"") + origen + "\"";
  j += "}";
  if (mqtt.connected()) mqtt.publish(T_EVENTO, j.c_str());
}

bool servirCroquetas(const char* origen) {
  if (croquetas.activo()) return false;      // el servo aun esta en una porcion
  porciones++;
  croquetas.servir();
  evento("porcion", origen);
  return true;
}

void medirDistancia() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long duracion = pulseIn(ECHO_PIN, HIGH, 18000);
  distancia = duracion ? duracion / 58.0 : -1;
  digitalWrite(LED_PIN, hayPresencia());

  // Antirrebote: hacen falta varias lecturas seguidas para entrar o salir
  if (hayPresencia()) { aVista++; sinVista = 0; } else { sinVista++; aVista = 0; }
  if (!detectado && aVista >= LECTURAS_PARA_CONFIRMAR) {
    detectado = true;
    evento("deteccion");
    if (automatico) {
      servirCroquetas("auto");
      if (AGUA_EN_AUTO) { aguaPendiente = true; inicioEsperaAgua = millis(); }
    }
  }
  if (detectado && sinVista >= LECTURAS_PARA_CONFIRMAR) detectado = false;
}

void publicarEstado() {
  if (!mqtt.connected()) return;
  String j = "{\"distancia\":" + String(distancia, 1) +
             ",\"umbral\":" + String(DISTANCIA_PRESENCIA) +
             ",\"auto\":" + (automatico ? "true" : "false") +
             ",\"porciones\":" + String(porciones) +
             ",\"presencia\":" + (hayPresencia() ? "true" : "false") +
             ",\"croquetas\":" + (croquetas.activo() ? "true" : "false") +
             ",\"agua\":" + (agua.activo() ? "true" : "false") + "}";
  mqtt.publish(T_ESTADO, j.c_str(), true);
}

void alRecibir(char* tema, byte* datos, unsigned int largo) {
  String t; for (unsigned int i = 0; i < largo && i < 200; i++) t += (char)datos[i];
  if (t.indexOf("\"croquetas\"") >= 0) servirCroquetas("web");
  else if (t.indexOf("\"agua\"") >= 0) { if (!agua.activo()) { agua.servir(); evento("agua", "web"); } }
  else if (t.indexOf("\"auto\"") >= 0) automatico = t.indexOf("true") >= 0;
}

// No bloquea: el LED y el sensor siguen funcionando mientras la placa busca la red.
void conectarWiFi() {
  static unsigned long ultimoIntento = 0;
  if (WiFi.status() == WL_CONNECTED) return;
  if (ultimoIntento && millis() - ultimoIntento < 10000) return;
  ultimoIntento = millis();
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NOMBRE, WIFI_CLAVE);
}

void conectarMQTT() {
  static unsigned long ultimoIntento = 0;
  if (mqtt.connected() || WiFi.status() != WL_CONNECTED) return;
  if (ultimoIntento && millis() - ultimoIntento < 10000) return;
  ultimoIntento = millis();
  String id = "placa-" + String(ESP.getChipId(), HEX);
  // ultima voluntad: si la placa cae, el broker publica "offline"
  if (mqtt.connect(id.c_str(), MQTT_USUARIO, MQTT_CLAVE, T_CONEXION, 0, true, "offline")) {
    mqtt.publish(T_CONEXION, "online", true);
    mqtt.subscribe(T_ORDEN, 0);
    Serial.println("MQTT conectado");
  } else {
    Serial.print("MQTT fallo, estado "); Serial.println(mqtt.state());
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("== Comedero: arrancando (115200 baud) ==");
  pinMode(LED_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  croquetas.pin = CROQUETAS_PIN; croquetas.continuo = false;
  agua.pin = AGUA_PIN;           agua.continuo = true;
  croquetas.iniciar();
  agua.iniciar();

  red.setInsecure();                 // PRUEBAS: pasar a certificado raiz (con hora NTP) antes de uso real
  red.setBufferSizes(512, 512);      // ahorra memoria
  mqtt.setServer(MQTT_HOST, 8883);
  mqtt.setSocketTimeout(4);          // s: un broker caido no congela la placa
  mqtt.setCallback(alRecibir);
  WiFi.persistent(false);            // no desgasta la flash guardando la red en cada arranque
  WiFi.setAutoReconnect(true);
  conectarWiFi();
}

void diagnostico() {
  static unsigned long ultimo = 0;
  static wl_status_t previo = WL_NO_SHIELD;
  wl_status_t ahora = WiFi.status();
  if (ahora != previo) {
    previo = ahora;
    if (ahora == WL_CONNECTED) { Serial.print("WiFi conectado, IP "); Serial.println(WiFi.localIP()); }
    else Serial.println("WiFi sin conexion (buscando la red 2.4 GHz)...");
  }
  if (millis() - ultimo >= 2000) {
    ultimo = millis();
    Serial.printf("dist=%.1f cm  presencia=%d  auto=%d  porciones=%d  wifi=%d  mqtt=%d\n",
                  distancia, hayPresencia(), automatico, porciones, ahora == WL_CONNECTED, mqtt.connected());
  }
}

void loop() {
  static unsigned long ultimaMedida = 0, ultimoEstado = 0;
  diagnostico();
  conectarWiFi();        // el modo automatico sigue aunque no haya internet
  conectarMQTT();
  mqtt.loop();

  croquetas.revisar();
  agua.revisar();
  if (aguaPendiente && millis() - inicioEsperaAgua >= RETRASO_AGUA_AUTO) {
    aguaPendiente = false;
    if (!agua.activo()) { agua.servir(); evento("agua", "auto"); }
  }
  if (millis() - ultimaMedida >= INTERVALO_MEDIDA) {
    ultimaMedida = millis();
    medirDistancia();
  }
  if (millis() - ultimoEstado >= 1000) {
    ultimoEstado = millis();
    publicarEstado();
  }
}
