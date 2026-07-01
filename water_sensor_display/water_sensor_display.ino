#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Common ROHS-labeled 16x2 I2C LCD backpack address.
// If your display stays blank, try 0x3F instead of 0x27.
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int WATER_SENSOR_PIN = A3;   // Signal pin (S) from water sensor board
const int LED_PIN = 13;            // Built-in UNO LED as status indicator

// Tune this threshold after observing dry/wet values from Serial Monitor.
const int WATER_THRESHOLD = 300;

// Hysteresis avoids rapid toggling around threshold.
const int HYSTERESIS = 20;

bool waterDetected = false;
unsigned long lastUpdateMs = 0;

void showWelcomeMessage() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Welcome!");
  lcd.setCursor(0, 1);
  lcd.print("Water Monitor");
  delay(1600);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Arduino UNO");
  lcd.setCursor(0, 1);
  lcd.print("Init Sensor...");
  delay(1200);
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  showWelcomeMessage();
}

void loop() {
  int sensorValue = analogRead(WATER_SENSOR_PIN);

  // Update detection state with hysteresis band.
  if (!waterDetected && sensorValue >= WATER_THRESHOLD + HYSTERESIS) {
    waterDetected = true;
  } else if (waterDetected && sensorValue <= WATER_THRESHOLD - HYSTERESIS) {
    waterDetected = false;
  }

  digitalWrite(LED_PIN, waterDetected ? HIGH : LOW);

  // Refresh LCD/Serial 4 times per second.
  if (millis() - lastUpdateMs >= 250) {
    lastUpdateMs = millis();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Value: ");
    lcd.print(sensorValue);

    lcd.setCursor(0, 1);
    if (waterDetected) {
      lcd.print("Water: DETECTED");
    } else {
      lcd.print("Water: NONE   ");
    }

    Serial.print("Raw=");
    Serial.print(sensorValue);
    Serial.print(" | Water=");
    Serial.println(waterDetected ? "DETECTED" : "NONE");
  }
}
