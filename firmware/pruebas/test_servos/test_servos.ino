// Prueba de servos: mueve UN pin a la vez y dice cual en el Monitor Serie (115200).
// Fuente externa de 5 V encendida y GND comun con la NodeMCU.
#include <Servo.h>

const int PINES[] = {D2, D3};
const char* NOMBRES[] = {"D2 (agua)", "D3 (croquetas)"};
Servo s;

void probar(int angulo, const char* texto) {
  Serial.println(texto);
  s.write(angulo);
  delay(1500);
}

void setup() {
  Serial.begin(115200);
  delay(500);
}

void loop() {
  for (int i = 0; i < 2; i++) {
    Serial.print("\n=== Probando ");
    Serial.println(NOMBRES[i]);
    s.attach(PINES[i], 500, 2400);
    probar(90, "90: servo normal va al centro / servo continuo SE DETIENE");
    probar(0,  "0: servo normal va a un extremo / servo continuo gira a un lado");
    probar(90, "90 otra vez");
    probar(180, "180: el otro extremo / servo continuo gira al otro lado");
    probar(90, "90: parar");
    s.detach();
    delay(1000);
  }
}
