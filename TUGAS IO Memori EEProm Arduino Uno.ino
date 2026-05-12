#include <EEPROM.h>

// LED
int ledTerang = 8;
int ledRedup  = 9;
int ledBlink  = 10;

// Push Button INPUT_PULLUP
int buttonPin = 2;

// Variabel mode/state
int mode = 0;
int lastButton = HIGH;

// Variabel millis untuk blinking
unsigned long previousMillis = 0;
const long interval = 500;

bool blinkState = false;

void setup() {

  pinMode(ledTerang, OUTPUT);
  pinMode(ledRedup, OUTPUT);
  pinMode(ledBlink, OUTPUT);

  // INPUT_PULLUP
  pinMode(buttonPin, INPUT_PULLUP);

  Serial.begin(9600);

  // Membaca mode terakhir dari EEPROM
  mode = EEPROM.read(0);

  Serial.print("Mode awal EEPROM: ");
  Serial.println(mode);
}

void loop() {

  // Membaca tombol
  int buttonState = digitalRead(buttonPin);

  // Jika tombol ditekan
  if (buttonState == LOW && lastButton == HIGH) {

    mode++;

    if (mode > 3) {
      mode = 0;
    }

    // Simpan mode ke EEPROM
    EEPROM.update(0, mode);

    Serial.print("Mode berubah menjadi: ");
    Serial.println(mode);

    delay(200); // debounce sederhana
  }

  lastButton = buttonState;

  // =========================
  // MODE / STATE PROGRAM
  // =========================

  // MODE 0 -> Semua mati
  if (mode == 0) {

    digitalWrite(ledTerang, LOW);
    analogWrite(ledRedup, 0);
    digitalWrite(ledBlink, LOW);
  }

  // MODE 1 -> LED terang
  else if (mode == 1) {

    digitalWrite(ledTerang, HIGH);
    analogWrite(ledRedup, 0);
    digitalWrite(ledBlink, LOW);
  }

  // MODE 2 -> LED terang + redup
  else if (mode == 2) {

    digitalWrite(ledTerang, HIGH);
    analogWrite(ledRedup, 50);
    digitalWrite(ledBlink, LOW);
  }

  // MODE 3 -> LED blinking dengan millis
  else if (mode == 3) {

    digitalWrite(ledTerang, HIGH);
    analogWrite(ledRedup, 50);

    unsigned long currentMillis = millis();

    // Blinking tanpa delay
    if (currentMillis - previousMillis >= interval) {

      previousMillis = currentMillis;

      blinkState = !blinkState;

      digitalWrite(ledBlink, blinkState);

      // Output Serial
      if (blinkState == true) {
        Serial.println("LED Blink MENYALA");
      } else {
        Serial.println("LED Blink MATI");
      }
    }
  }
}