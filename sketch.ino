#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); //pt acasa
//rgb_lcd lcd;  //pt laborator

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  { '>', '<', 'D', 'C' },
  { '9', '6', '3', 'B' },
  { '8', '5', '2', '0' },
  { '7', '4', '1', 'A' }
};
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

const int relayPins[4] = {10, 11, 12, 13};
const int numRelee = 4;

int timpOre[numRelee], timpMin[numRelee], timpSec[numRelee];
int delayOre[numRelee], delayMin[numRelee], delaySec[numRelee];

bool inMeniu = true;

//!!!! DB25 Varianta 1
//const int pinSemnalStart = 0; // RX pin pentru semnal START

//!!!! DB25 Varianta 2
// #define TRIGGER1_PIN A0  // conectat la pinul 7 DB25
// #define TRIGGER2_PIN A1  // conectat la pinul 12 DB25



void setup() {
  //pt acasa
  lcd.init();
  lcd.backlight();

  //pt laborator
  //lcd.begin(16, 2);
  //lcd.setRGB(255, 255, 255);

  for (int i = 0; i < numRelee; i++) {
    pinMode(relayPins[i], OUTPUT);
    digitalWrite(relayPins[i], HIGH);

    timpOre[i] = timpMin[i] = timpSec[i] = 0;
    delayOre[i] = delayMin[i] = delaySec[i] = 0;
  }

  lcd.setCursor(0, 0);
  lcd.print("A for settings");

  //DB25   Varianta 1
  // pinMode(pinSemnalStart, INPUT);
  // optional: pinMode(pinSemnalStart, INPUT_PULLUP) dacă semnalul e LOW activ

  //DB25   Varianta 2
  // pinMode(TRIGGER1_PIN, INPUT);  // sau INPUT_PULLUP dacă semnalul e activ pe LOW
  // pinMode(TRIGGER2_PIN, INPUT);
}

void loop() {
  if (inMeniu) {
    char key = keypad.getKey();
    if (key == 'A') {
      setareTimpuri();

      //DB25  Varianta 1
      //   lcd.clear();
      //   lcd.setCursor(0, 0);
      //   lcd.print("Astept START");
      //   lcd.setCursor(0, 1);
      //   lcd.print("de la DB25");

      //   // Așteaptă semnal HIGH pe pinSemnalStart
      //   while (digitalRead(pinSemnalStart) == LOW) {
      //     delay(100); // evită polling rapid
      //   }

      //   delay(200);  // debounce scurt
      //   lcd.clear();

      //DB25 Varianta 2
      //asteaptaTrigger(); 
      inMeniu = false;
      startProgram();
    }
  } else {
    char key = keypad.getKey();
    if (key == 'A') {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("A for settings");
      inMeniu = true;
    }
  }
}

//Functie pt DB25 Varianta 2
// void asteaptaTrigger() {
//   lcd.clear();
//   lcd.setCursor(0, 0);
//   lcd.print("Astept TRIGGER");

//   // Așteaptă până când unul dintre pini devine HIGH
//   while (digitalRead(TRIGGER1_PIN) == LOW && digitalRead(TRIGGER2_PIN) == LOW) {
//     delay(100);
//   }

//   lcd.clear();
//   lcd.setCursor(0, 0);
//   lcd.print("TRIGGER primit");
//   delay(1000);
// }


void setareTimpuri() {
  for (int i = 0; i < numRelee; i++) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Setari R");
    lcd.print(i + 1);
    delay(1000);

    setareDelay(i);
    setareTimpReleu(i);

    if (timpOre[i] == 0 && timpMin[i] == 0 && timpSec[i] == 0) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("R");
      lcd.print(i + 1);
      lcd.print(" inactiv");
      delay(1500);
    }
  }
}

void setareTimpReleu(int idx) {
  char valori[6] = { '0', '0', '0', '0', '0', '0' };
  int pos = 0;
  bool blinkOn = true;
  unsigned long lastBlinkTime = millis();

  while (true) {
    if (millis() - lastBlinkTime >= 500) {
      blinkOn = !blinkOn;
      lastBlinkTime = millis();
    }

    lcd.setCursor(0, 0);
    lcd.print("Set timp ON R");
    lcd.print(idx + 1);
    lcd.setCursor(0, 1);

    for (int i = 0; i < 6; i++) {
      if (i == pos && !blinkOn) lcd.print(" ");
      else lcd.print(valori[i]);
      if (i == 1 || i == 3) lcd.print(":");
    }
    lcd.print(" B->OK ");

    char k = keypad.getKey();
    if (k) {
      if (k == '<') pos = (pos - 1 + 6) % 6;
      else if (k == '>') pos = (pos + 1) % 6;
      else if (k == 'B') break;
      else if (isDigit(k)) {
        valori[pos] = k;
        pos = min(pos + 1, 5);
      }
    }
  }

  int ore = (valori[0] - '0') * 10 + (valori[1] - '0');
  int minut = (valori[2] - '0') * 10 + (valori[3] - '0');
  int sec = (valori[4] - '0') * 10 + (valori[5] - '0');

  timpOre[idx] = ore + minut / 60;
  timpMin[idx] = minut % 60 + sec / 60;
  timpSec[idx] = sec % 60;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ON:");
  lcd.print(ore); lcd.print("h ");
  lcd.print(minut); lcd.print("m ");
  lcd.print(sec); lcd.print("s");
  delay(1500);
}

void setareDelay(int idx) {
  char valori[6] = { '0', '0', '0', '0', '0', '0' };
  int pos = 0;
  bool blinkOn = true;
  unsigned long lastBlinkTime = millis();

  while (true) {
    if (millis() - lastBlinkTime >= 500) {
      blinkOn = !blinkOn;
      lastBlinkTime = millis();
    }

    lcd.setCursor(0, 0);
    lcd.print("Set TIME OFF R");
    lcd.print(idx + 1);
    lcd.setCursor(0, 1);

    for (int i = 0; i < 6; i++) {
      if (i == pos && !blinkOn) lcd.print(" ");
      else lcd.print(valori[i]);
      if (i == 1 || i == 3) lcd.print(":");
    }
    lcd.print(" B->OK ");

    char k = keypad.getKey();
    if (k) {
      if (k == '<') pos = (pos - 1 + 6) % 6;
      else if (k == '>') pos = (pos + 1) % 6;
      else if (k == 'B') break;
      else if (isDigit(k)) {
        valori[pos] = k;
        pos = min(pos + 1, 5);
      }
    }
  }

  int ore = (valori[0] - '0') * 10 + (valori[1] - '0');
  int minut = (valori[2] - '0') * 10 + (valori[3] - '0');
  int sec = (valori[4] - '0') * 10 + (valori[5] - '0');

  delayOre[idx] = ore + minut / 60;
  delayMin[idx] = minut % 60 + sec / 60;
  delaySec[idx] = sec % 60;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("OFF:");
  lcd.print(ore); lcd.print("h ");
  lcd.print(minut); lcd.print("m ");
  lcd.print(sec); lcd.print("s");
  delay(1500);
}

void startProgram() {
  unsigned long startTime = millis();
  unsigned long timeOffMs[numRelee];
  unsigned long timeOnMs[numRelee];
  bool done[numRelee] = {false};

  for (int i = 0; i < numRelee; i++) {
    timeOffMs[i] = ((long)delayOre[i] * 3600L + delayMin[i] * 60L + delaySec[i]) * 1000L;
    timeOnMs[i] = ((long)timpOre[i] * 3600L + timpMin[i] * 60L + timpSec[i]) * 1000L;
    digitalWrite(relayPins[i], HIGH); // OFF
  }

  int pagina = 0;
  unsigned long ultimaSchimbarePagina = millis();

  while (true) {
    unsigned long current = millis();
    bool allDone = true;

    lcd.clear();

    for (int j = 0; j < 2; j++) {
      int i = pagina * 2 + j;
      if (i >= numRelee) continue;

      lcd.setCursor(0, j);
      lcd.print("R");
      lcd.print(i + 1);
      lcd.print(":");

      if (done[i]) {
        lcd.print("OFF     ");
        continue;
      }

      allDone = false;

      unsigned long elapsed = current - startTime;

      if (elapsed >= timeOffMs[i] + timeOnMs[i]) {
        digitalWrite(relayPins[i], HIGH); // OFF
        done[i] = true;
        lcd.print("OFF     ");
      } else if (elapsed >= timeOffMs[i]) {
        digitalWrite(relayPins[i], LOW); // ON
        unsigned long timeLeft = (timeOffMs[i] + timeOnMs[i] - elapsed) / 1000;
        int hours = timeLeft / 3600;
        int minutes = (timeLeft % 3600) / 60;
        int seconds = timeLeft % 60;

        if (hours < 10) lcd.print("0");
        lcd.print(hours);
        lcd.print(":");
        if (minutes < 10) lcd.print("0");
        lcd.print(minutes);
        lcd.print(":");
        if (seconds < 10) lcd.print("0");
        lcd.print(seconds);
      } else {
        lcd.print("OFF     ");
      }
    }

    // Afișare paginată la fiecare 2 secunde
    if (millis() - ultimaSchimbarePagina >= 2000) {
      pagina = (pagina + 1) % ((numRelee + 1) / 2);
      ultimaSchimbarePagina = millis();
    }

    // Oprire cu A
    char k = keypad.getKey();
    if (k == 'A') {
      for (int i = 0; i < numRelee; i++) digitalWrite(relayPins[i], HIGH);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Oprit manual");
      delay(1500);
      inMeniu = true;
      return;
    }

    if (allDone) break;
    delay(200);
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Program incheiat");
  delay(2000);
  inMeniu = true;
}