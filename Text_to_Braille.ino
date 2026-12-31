#include <Servo.h>
#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Text-to-Braille Converter Using Servo-Based Tactile Display
// Arduino UNO | Keypad 4x4 | I2C LCD 16x2 | 6 servos

LiquidCrystal_I2C lcd(0x27, 16, 2);

const byte SERVO_COUNT = 6;
const byte servoPins[SERVO_COUNT] = {3, 5, 6, 9, 10, 11};
const int HOME_ANGLE = 50;    // Dot lowered
const int RAISED_ANGLE = 90;  // Dot raised

Servo brailleServos[SERVO_COUNT];
bool currentPattern[SERVO_COUNT] = {false, false, false, false, false, false};

const byte ROWS = 4, COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

// Confirmed prototype wiring
byte rowPins[ROWS] = {A2, A1, A0, 13};
byte colPins[COLS] = {12, 8, 7, 4};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Pattern order: Dot 1, Dot 2, Dot 3, Dot 4, Dot 5, Dot 6.
// 1 = raised, 0 = lowered. English Grade 1 alphabet.
const bool brailleMap[26][6] = {
  {1,0,0,0,0,0}, // A
  {1,1,0,0,0,0}, // B
  {1,0,0,1,0,0}, // C
  {1,0,0,1,1,0}, // D
  {1,0,0,0,1,0}, // E
  {1,1,0,1,0,0}, // F
  {1,1,0,1,1,0}, // G
  {1,1,0,0,1,0}, // H
  {0,1,0,1,0,0}, // I
  {0,1,0,1,1,0}, // J
  {1,0,1,0,0,0}, // K
  {1,1,1,0,0,0}, // L
  {1,0,1,1,0,0}, // M
  {1,0,1,1,1,0}, // N
  {1,0,1,0,1,0}, // O
  {1,1,1,1,0,0}, // P
  {1,1,1,1,1,0}, // Q
  {1,1,1,0,1,0}, // R
  {0,1,1,1,0,0}, // S
  {0,1,1,1,1,0}, // T
  {1,0,1,0,0,1}, // U
  {1,1,1,0,0,1}, // V
  {0,1,0,1,1,1}, // W
  {1,0,1,1,0,1}, // X
  {1,0,1,1,1,1}, // Y
  {1,0,1,0,1,1}  // Z
};

// Current demonstration mapping: physical key -> letter.
// This is software-defined, not a standard keypad convention.
char keyToLetter(char key) {
  switch (key) {
    case '1': return 'A'; case '2': return 'B';
    case '3': return 'C'; case '4': return 'D';
    case '5': return 'E'; case '6': return 'F';
    case '7': return 'G'; case '8': return 'H';
    case '9': return 'I'; case '0': return 'J';
    case 'A': return 'K'; case 'B': return 'L';
    case 'C': return 'M'; case 'D': return 'N';
    case '*': return 'O'; case '#': return 'P';
    default: return '\0';
  }
}

void showLetter(char letter, const bool pattern[6]) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("LETTER: ");
  lcd.print(letter);
  lcd.setCursor(0, 1);
  lcd.print("DOTS:");
  bool first = true;
  for (byte i = 0; i < SERVO_COUNT; i++) {
    if (pattern[i]) {
      if (!first) lcd.print(',');
      lcd.print(i + 1);
      first = false;
    }
  }
  if (first) lcd.print(" none");
}

void displayBraille(char letter) {
  if (letter < 'A' || letter > 'Z') return;
  byte index = letter - 'A';
  bool nextPattern[SERVO_COUNT];

  for (byte i = 0; i < SERVO_COUNT; i++) {
    nextPattern[i] = brailleMap[index][i];
    // Only command a servo if its dot state changes.
    if (nextPattern[i] != currentPattern[i]) {
      brailleServos[i].write(nextPattern[i] ? RAISED_ANGLE : HOME_ANGLE);
      currentPattern[i] = nextPattern[i];
    }
  }

  showLetter(letter, nextPattern);
  Serial.print("Letter: ");
  Serial.print(letter);
  Serial.print(" | Raised dots: ");
  bool first = true;
  for (byte i = 0; i < SERVO_COUNT; i++) {
    if (nextPattern[i]) {
      if (!first) Serial.print(", ");
      Serial.print(i + 1);
      first = false;
    }
  }
  if (first) Serial.print("none");
  Serial.println();
}

void setup() {
  Serial.begin(9600);
  for (byte i = 0; i < SERVO_COUNT; i++) {
    brailleServos[i].attach(servoPins[i]);
    brailleServos[i].write(HOME_ANGLE);
  }

  Wire.begin();
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("TEXT TO BRAILLE");
  lcd.setCursor(0, 1);
  lcd.print("System Ready");
  Serial.println("Text-to-Braille system ready.");
}

void loop() {
  char pressedKey = keypad.getKey();
  if (pressedKey) {
    Serial.print("Key pressed: ");
    Serial.println(pressedKey);
    char letter = keyToLetter(pressedKey);
    if (letter != '\0') {
      displayBraille(letter);
    } else {
      lcd.clear();
      lcd.print("Key not mapped");
      Serial.println("Key not mapped in current demo.");
    }
  }
}
