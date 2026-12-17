// Prueba del comedero en Arduino UNO ANTES de pasar al ESP8266.
// Misma logica que firmware/comedero/comedero.ino (sin WiFi ni MQTT): si aqui funciona, en el ESP tambien.
// Monitor Serie a 9600. Ordenes: c = croquetas, a = agua, m = alternar modo automatico.
// Sin limites de porciones: solo se espera a que el servo termine la porcion en curso.
#include <Servo.h>

const int LED_PIN         = 2;   // se enciende al detectar presencia
const int SERVO_AGUA_PIN  = 3;   // servo de rotacion continua
const int TRIG_PIN        = 5;
const int ECHO_PIN        = 6;   // el UNO trabaja a 5 V: no necesita divisor
const int SERVO_COMIDA_PIN = 7;  // servo normal (posicion)

const int DISTANCIA_PRESENCIA = 30;          // cm
const bool AUTO_INICIAL = true;
const bool AGUA_EN_AUTO = true;              // al detectar: croquetas y, despues, agua
const unsigned long RETRASO_AGUA_AUTO = 3000;  // ms entre las croquetas y el agua
const int LECTURAS_PARA_CONFIRMAR = 2;       // lecturas seguidas para aceptar una deteccion
const unsigned long INTERVALO_MEDIDA = 200;  // ms

// Croquetas: servo normal. Cerrado 0, abierto 90.
const int CROQUETAS_CERRADO = 0;
const int CROQUETAS_ABIERTO = 90;
const unsigned long TIEMPO_CROQUETAS = 700;  // ms abierto: mas tiempo = mas comida

// Agua: servo de rotacion continua. 90 = detenido, 0 = un lado, 180 = el otro.
const int AGUA_DETENIDO = 90;
const int AGUA_IDA      = 0;
const int AGUA_VUELTA   = 180;
const unsigned long TIEMPO_GIRO_90 = 250;    // ms para girar ~90 grados
const unsigned long TIEMPO_AGUA    = 700;    // ms abierto: mas tiempo = mas agua

Servo servoComida, servoAgua;
float distancia = -1;                        // -1 = sin lectura
bool automatico = AUTO_INICIAL;
bool detectado = false;
int aVista = 0, sinVista = 0, porciones = 0;
bool comidaActiva = false;
unsigned long inicioComida = 0;
int faseAgua = 0;                            // 0 quieto, 1 ida, 2 abierto, 3 vuelta
unsigned long inicioAgua = 0;
bool aguaPendiente = false;
unsigned long inicioEsperaAgua = 0;

bool hayPresencia() { return distancia > 0 && distancia <= DISTANCIA_PRESENCIA; }

void servirCroquetas(const char* origen) {
  if (comidaActiva) return;
  comidaActiva = true; inicioComida = millis(); porciones++;
  servoComida.write(CROQUETAS_ABIERTO);
  Serial.print("Croquetas ("); Serial.print(origen); Serial.print(") porcion #"); Serial.println(porciones);
}

void servirAgua(const char* origen) {
  if (faseAgua) return;
  faseAgua = 1; inicioAgua = millis();
  servoAgua.attach(SERVO_AGUA_PIN, 500, 2400);
  servoAgua.write(AGUA_IDA);
  Serial.print("Agua ("); Serial.print(origen); Serial.println(")");
}

void revisarServos() {
  if (comidaActiva && millis() - inicioComida >= TIEMPO_CROQUETAS) {
    servoComida.write(CROQUETAS_CERRADO); comidaActiva = false;
  }
  if (!faseAgua) return;
  unsigned long t = millis() - inicioAgua;
  if (faseAgua == 1 && t >= TIEMPO_GIRO_90) { servoAgua.write(AGUA_DETENIDO); faseAgua = 2; }
  else if (faseAgua == 2 && t >= TIEMPO_GIRO_90 + TIEMPO_AGUA) { servoAgua.write(AGUA_VUELTA); faseAgua = 3; }
  else if (faseAgua == 3 && t >= 2 * TIEMPO_GIRO_90 + TIEMPO_AGUA) {
    servoAgua.write(AGUA_DETENIDO); delay(50); servoAgua.detach(); faseAgua = 0;
  }
}

void medirDistancia() {
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long duracion = pulseIn(ECHO_PIN, HIGH, 18000);
  distancia = duracion ? duracion / 58.0 : -1;
  digitalWrite(LED_PIN, hayPresencia());

  // Antirrebote: varias lecturas seguidas para entrar o salir (una porcion por visita)
  if (hayPresencia()) { aVista++; sinVista = 0; } else { sinVista++; aVista = 0; }
  if (!detectado && aVista >= LECTURAS_PARA_CONFIRMAR) {
    detectado = true;
    Serial.println("Deteccion");
    if (automatico) {
      servirCroquetas("auto");
      if (AGUA_EN_AUTO) { aguaPendiente = true; inicioEsperaAgua = millis(); }
    }
  }
  if (detectado && sinVista >= LECTURAS_PARA_CONFIRMAR) detectado = false;
}

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  servoComida.attach(SERVO_COMIDA_PIN, 500, 2400);
  servoComida.write(CROQUETAS_CERRADO);        // el de agua se conecta solo al servir
  Serial.println("== Comedero (prueba Arduino UNO, 9600 baud) ==");
  Serial.println("c = croquetas, a = agua, m = modo automatico on/off");
}

void loop() {
  static unsigned long ultimaMedida = 0, ultimoInforme = 0;
  if (Serial.available()) {
    char orden = Serial.read();
    if (orden == 'c') servirCroquetas("serie");
    else if (orden == 'a') servirAgua("serie");
    else if (orden == 'm') { automatico = !automatico; Serial.println(automatico ? "Auto: ON" : "Auto: OFF"); }
  }
  revisarServos();
  if (aguaPendiente && millis() - inicioEsperaAgua >= RETRASO_AGUA_AUTO) { aguaPendiente = false; servirAgua("auto"); }
  if (millis() - ultimaMedida >= INTERVALO_MEDIDA) { ultimaMedida = millis(); medirDistancia(); }
  if (millis() - ultimoInforme >= 2000) {
    ultimoInforme = millis();
    Serial.print("dist="); Serial.print(distancia, 1); Serial.print(" cm  presencia="); Serial.print(hayPresencia());
    Serial.print("  auto="); Serial.print(automatico); Serial.print("  porciones="); Serial.println(porciones);
  }
}
