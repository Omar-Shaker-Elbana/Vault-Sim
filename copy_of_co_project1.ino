

// Vault Protection System - PIN Authentication
// Computer Organization Project - Spring 2026
// German International University
//
// Array index convention (left to right):
//   index 0 = B3 (leftmost button)  = P3 (most significant digit)
//   index 1 = B2
//   index 2 = B1
//   index 3 = B0 (rightmost button) = P0 (least significant digit)
//
// LCD: 16x2 with I2C module (SDA=A4, SCL=A5)

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// I2C LCD address is usually 0x27 or 0x3F — try 0x27 first
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin assignments
#define BTN_B0    3    // Leftmost digit button
#define BTN_B1    4
#define BTN_B2    5
#define BTN_B3    6    // Rightmost digit button
#define BTN_ENTER 7    // Enter/Submit button

#define LED_GREEN 8    // Green LED (correct PIN)
#define LED_RED   9    // Red LED (wrong PIN / alarm)
#define BUZZER    10   // Buzzer (alarm)

// ---- SET YOUR PIN HERE (left to right, as you'd read it) ----
const int SECRET_PIN[4] = {1, 2, 3, 4};
// ------------------------------------------------------------

// enteredPIN[0]=leftmost digit, enteredPIN[3]=rightmost digit
int enteredPIN[4] = {0, 0, 0, 0};

// Button array in left-to-right order (matches enteredPIN indices)
const int digitBtns[4] = {BTN_B3, BTN_B2, BTN_B1, BTN_B0};

// Previous button states for edge detection
bool prevState[5] = {HIGH, HIGH, HIGH, HIGH, HIGH};

// System state
int  incorrectTrials = 0;
bool isBlocked       = false;
bool isAccepted      = false;

// Hold-to-increment timing
unsigned long lastIncrementTime[4] = {0, 0, 0, 0};
const unsigned long HOLD_INTERVAL  = 300;

// Red LED blink state
bool          isBlinking   = false;
unsigned long blinkStart   = 0;
const unsigned long BLINK_DURATION = 2000;
const unsigned long BLINK_INTERVAL = 200;

void setup() {
  for (int i = 0; i < 4; i++) pinMode(digitBtns[i], INPUT_PULLUP);
  pinMode(BTN_ENTER, INPUT_PULLUP);

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED,   OUTPUT);
  pinMode(BUZZER,    OUTPUT);

  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_RED,   LOW);
  digitalWrite(BUZZER,    LOW);

  // Init LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Vault System");
  lcd.setCursor(0, 1);
  lcd.print("Enter PIN:");
  delay(1500);
  updateLCD();

  Serial.begin(9600);
  Serial.println("Vault Protection System Ready");
}

void loop() {
  if (isBlocked) {
    digitalWrite(LED_RED, HIGH);
    digitalWrite(BUZZER,  HIGH);
    return;
  }
  if (isAccepted) {
    digitalWrite(LED_GREEN, HIGH);
    return;
  }
  if (isBlinking) {
    handleBlink();
    return;
  }

  // Read digit buttons
  for (int i = 0; i < 4; i++) {
    bool cur = digitalRead(digitBtns[i]);

    if (prevState[i] == HIGH && cur == LOW) {
      enteredPIN[i] = (enteredPIN[i] + 1) % 10;
      lastIncrementTime[i] = millis();
      updateLCD();
      Serial.print("PIN: ");
      for (int j = 0; j < 4; j++) Serial.print(enteredPIN[j]);
      Serial.println();
    } else if (cur == LOW) {
      if (millis() - lastIncrementTime[i] >= HOLD_INTERVAL) {
        enteredPIN[i] = (enteredPIN[i] + 1) % 10;
        lastIncrementTime[i] = millis();
        updateLCD();
      }
    }

    prevState[i] = cur;
  }

  // Enter button — trigger on release
  bool enterCur = digitalRead(BTN_ENTER);
  if (prevState[4] == LOW && enterCur == HIGH) {
    checkPIN();
  }
  prevState[4] = enterCur;
}

void checkPIN() {
  bool correct = true;
  for (int i = 0; i < 4; i++) {
    if (enteredPIN[i] != SECRET_PIN[i]) {
      correct = false;
      break;
    }
  }

  if (correct) {
    Serial.println("PIN Correct! Vault opened.");
    isAccepted = true;
    digitalWrite(LED_GREEN, HIGH);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Pin Accepted");
    lcd.setCursor(0, 1);
    lcd.print("Vault Opened!");
  } else {
    incorrectTrials++;
    Serial.print("Wrong PIN. Trials: ");
    Serial.println(incorrectTrials);

    if (incorrectTrials >= 3) {
      Serial.println("BLOCKED! Too many incorrect attempts.");
      isBlocked = true;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Alarm!");
      lcd.setCursor(0, 1);
      lcd.print("System Locked");
    } else {
      isBlinking = true;
      blinkStart = millis();
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Pin Rejected");
      lcd.setCursor(0, 1);
      lcd.print("Try: ");
      lcd.print(3 - incorrectTrials);
      lcd.print(" left");
      for (int i = 0; i < 4; i++) enteredPIN[i] = 0;
    }
  }
}

void handleBlink() {
  unsigned long elapsed = millis() - blinkStart;

  if (elapsed >= BLINK_DURATION) {
    digitalWrite(LED_RED, LOW);
    isBlinking = false;
    updateLCD();
    Serial.println("Re-enter PIN:");
    return;
  }

  digitalWrite(LED_RED, (elapsed / BLINK_INTERVAL) % 2 == 0 ? HIGH : LOW);
}

// Updates LCD to show current entered PIN during entry stage
void updateLCD() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter PIN:");
  lcd.setCursor(0, 1);
  for (int i = 0; i < 4; i++) lcd.print(enteredPIN[i]);
}
