# 🔧 Arduino Servo + Potentsiomeeter

Lihtne Arduino projekt, kus potentsiomeetriga juhitakse servomootori pöördenurka reaalajas.

---

## 📋 Kirjeldus

Potentsiomeetrit pöörates muutub analoogsisendi pinge. Arduino loeb selle väärtuse, teisendab selle nurgaks vahemikus **0–179 kraadi** ja saadab käskluse servomootorale. Tulemus on otseülekanne: sina pöördud, mootor pöördub.

---

## 🛒 Vajalikud komponendid

| Komponent | Kogus |
|---|---|
| Arduino UNO (või Nano) | 1 |
| Servomootor (nt SG90) | 1 |
| Potentsiomeeter (10 kΩ) | 1 |
| Hüppejuhtmed | ~6 |
| Leivaplaat (breadboard) | 1 |

---

## 🔌 Ühendused

```
Potentsiomeeter:
  Vasak jalg  →  GND
  Keskel jalg →  A0 (Arduino)
  Parem jalg  →  5V

Servomootor:
  Pruun / must →  GND
  Punane        →  5V
  Oranž / kollane →  Pin 9
```

---

## 💻 Koodi paigaldamine

1. Ava [Arduino IDE](https://www.arduino.cc/en/software)
2. Kopeeri `servo_potentiometer.ino` sisu IDE-sse
3. Ühenda Arduino USB kaabliga arvutiga
4. Vali `Tools → Board → Arduino UNO`
5. Vali `Tools → Port → COMx` (Windows) või `/dev/ttyUSBx` (Linux/Mac)
6. Kliki **Upload** (nool-nupp)

---

## 🖥️ Serial Monitor

Koodi töötamise ajal saad näha reaalajas väärtusi:

```
potVal: 512, angle: 89
potVal: 0,   angle: 0
potVal: 1023, angle: 179
```

Ava Serial Monitor: `Tools → Serial Monitor` → kiirus **9600 baud**

---

## 📖 Kuidas see kood on kirjutatud — samm-sammult õpetus

### 1. Servo teegi lisamine

```cpp
#include <Servo.h>
```

Arduino-l ei ole servojuhtimist vaikimisi sisse ehitatud. `#include` lisab teegi, mis oskab genereerida **PWM signaali** (impulsilaiusmodulatsiooni), mida servomootor mõistab.

---

### 2. Servo objekti loomine

```cpp
Servo myServo;
```

See loob objekti nimega `myServo`. Kõik servojuhtimise käsklused käivad läbi selle muutuja.

---

### 3. Muutujate deklareerimine

```cpp
const int potPin = A0;
int potVal;
int angle;
```

- `const int` — konstant, mille väärtus ei muutu programmi töötamise ajal
- `potVal` — salvestab potentsiomeetri lugemuse (0–1023)
- `angle` — salvestab arvutatud servonurga (0–179)

---

### 4. Setup funktsioon

```cpp
void setup() {
  myServo.attach(9);
  Serial.begin(9600);
}
```

`setup()` käivitub **üks kord** käivitumisel:
- `.attach(9)` — ütleb Arduino-le, millist pinni servo kasutab
- `Serial.begin(9600)` — avab jadaühenduse arvutiga, et saaksime väärtusi jälgida

---

### 5. Loop funktsioon

```cpp
void loop() {
  potVal = analogRead(potPin);
  ...
}
```

`loop()` käivitub **lõputult** — umbes 60+ korda sekundis. Igal tsüklil:

**a) Lugemine**
```cpp
potVal = analogRead(potPin);
```
`analogRead()` mõõdab pinge A0 pinnilt ja tagastab väärtuse **0** (0V) kuni **1023** (5V).

**b) Teisendamine**
```cpp
angle = map(potVal, 0, 1023, 0, 179);
```
`map()` on sisseehitatud funktsioon, mis teisendab ühe vahemiku teiseks:
- Sisend: 0–1023
- Väljund: 0–179 (servo max pöördenurk)

**c) Servo liigutamine**
```cpp
myServo.write(angle);
```
Saadab nurgakäskluse servomootorale.

**d) Viivitus**
```cpp
delay(15);
```
15 ms paus — annab servole aega liikuda ja hoiab signaali stabiilsena.

---

## ⚠️ Levinud vead

| Probleem | Lahendus |
|---|---|
| Servo ei liigu | Kontrolli, et pin 9 ühendus on õige ja servo on toidetud |
| Servo väriseb | Lisa kondensaator (100–470 µF) 5V ja GND vahele |
| Serial Monitor näitab tühja | Kontrolli, et baud rate on 9600 |
| Kood ei uploadi | Tee lahti Serial Monitor enne uploadimist |

---

## 📄 Litsents

MIT — kasuta vabalt, muuda, jaga.
