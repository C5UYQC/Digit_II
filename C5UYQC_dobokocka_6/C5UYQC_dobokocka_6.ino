// C++ code
//
// LED pinek
const int ledPins[] = {2, 3, 4, 5, 6, 7};
const int numLEDs = sizeof(ledPins) / sizeof(ledPins[0]);

// Gomb pin
const int buttonPin = 8;

// Gomb állapotkezelés
int lastButtonState = HIGH;
int buttonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

void setup() {
  // LED-ek inicializálása
  for (int i = 0; i < numLEDs; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }

  // Gomb pin inicializálása
  pinMode(buttonPin, INPUT_PULLUP);

  // Véletlenszám-generátor inicializálása
  randomSeed(analogRead(A0));
}

void loop() {
  int reading = digitalRead(buttonPin);

  // Ha változott a beolvasott állapot, debounce időzítő újraindítása
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  // Csak stabil állapotváltozást fogadunk el
  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;

      // Csak a lenyomás pillanatában dobjon
      if (buttonState == LOW) {
        int diceResult = random(1, 7);

        // Minden LED lekapcsolása
        for (int i = 0; i < numLEDs; i++) {
          digitalWrite(ledPins[i], LOW);
        }

        // A dobott értéknek megfelelő számú LED bekapcsolása
        for (int i = 0; i < diceResult; i++) {
          digitalWrite(ledPins[i], HIGH);
          delay(250);
        }
      }
    }
  }

  lastButtonState = reading;
}