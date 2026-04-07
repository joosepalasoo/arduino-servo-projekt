/*
 * ============================================================
 *  Servo mootor + potentsiomeeter — Arduino projekt
 * ============================================================
 *  Kirjeldus:
 *    Potentsiomeetri pööramisel liigub servomootor
 *    vastavalt 0–179 kraadi vahemikus.
 *
 *  Ühendused:
 *    Potentsiomeeter → A0 (analoogsisend)
 *    Servomootor     → pin 9 (PWM väljund)
 * ============================================================
 */

#include <Servo.h>   // Arduino Servo teek — võimaldab juhtida servomootoreid

Servo myServo;       // Loo Servo objekt, mille kaudu saadame käsklusi mootorile

// ── Konstandid ja muutujad ───────────────────────────────────
const int potPin = A0;   // Potentsiomeetri andmejuhe on ühendatud analoogpinni A0 külge
int potVal;              // Hoiab potentsiomeetri toornäitu (0–1023)
int angle;               // Hoiab arvutatud nurka (0–179 kraadi)

// ── Setup: käivitub üks kord, kui Arduino lülitub sisse ─────
void setup() {
  myServo.attach(9);    // Ühenda servomootor digitaalpinni 9 külge
  Serial.begin(9600);   // Käivita jadaühendus 9600 baud kiirusel (Serial Monitor jaoks)
}

// ── Loop: käivitub pidevalt, lõputus tsüklis ────────────────
void loop() {

  // 1. Loe potentsiomeetri pinge väärtus (0 = 0V, 1023 = 5V)
  potVal = analogRead(potPin);

  // 2. Prindi potentsiomeetri väärtus Serial Monitorisse
  Serial.print("potVal: ");
  Serial.print(potVal);

  // 3. Teisenda 0–1023 vahemik → 0–179 kraadiks (servo pöördenurk)
  //    map(väärtus, sisend_min, sisend_max, väljund_min, väljund_max)
  angle = map(potVal, 0, 1023, 0, 179);

  // 4. Prindi arvutatud nurk Serial Monitorisse
  Serial.print(", angle: ");
  Serial.println(angle);

  // 5. Saada nurgakäsklus servomootorale
  myServo.write(angle);

  // 6. Oota 15 millisekundit — annab servomootorale aega liikuda
  //    ja stabiliseerib PWM signaali
  delay(15);
}
