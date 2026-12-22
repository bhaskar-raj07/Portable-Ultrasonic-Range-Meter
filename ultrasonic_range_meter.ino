#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD address and dimensions
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Ultrasonic sensor pins
const int trigPin = 9;
const int echoPin = 10;

// Buzzer and push button pins
const int buzzerPin = 3;
const int buttonPin = 2;

// Variables
long duration;
float distance;

// Measurement control
bool measuring = false;
bool lastButtonState = HIGH;

void setup() {

  // Sensor pin configuration
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Buzzer and button configuration
  pinMode(buzzerPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);

  digitalWrite(buzzerPin, LOW);

  // Initialize LCD
  lcd.init();
  lcd.backlight();

  // Starting message
  lcd.setCursor(0, 0);
  lcd.print("ULTRASONIC");
  lcd.setCursor(0, 1);
  lcd.print("DISTANCE SYSTEM");

  Serial.begin(9600);

  delay(2000);
  lcd.clear();

  // Initial display
  lcd.setCursor(0, 0);
  lcd.print("Press Button");
}

void loop() {

  // Read push button (Active LOW)
  bool buttonState = digitalRead(buttonPin);

  // Detect button press
  if (buttonState == LOW && lastButtonState == HIGH) {

    delay(50); // Debounce

    if (digitalRead(buttonPin) == LOW) {

      // Toggle measurement state
      measuring = !measuring;

      if (measuring) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Measuring...");
        Serial.println("Measurement Started");
      }
      else {
        digitalWrite(buzzerPin, LOW);

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Press Button");

        Serial.println("Measurement Stopped");
      }
    }
  }

  lastButtonState = buttonState;

  // Measure distance continuously when active
  if (measuring) {

    // Send ultrasonic pulse
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);

    digitalWrite(trigPin, LOW);

    // Read echo duration
    duration = pulseIn(echoPin, HIGH, 30000);

    lcd.clear();

    if (duration == 0) {

      lcd.setCursor(0, 0);
      lcd.print("No Object Found");

      lcd.setCursor(0, 1);
      lcd.print("Check Distance");

      Serial.println("No echo received");

      digitalWrite(buzzerPin, LOW);

    } else {

      // Calculate distance in centimeters
      distance = duration * 0.0343 / 2;

      lcd.setCursor(0, 0);
      lcd.print("Distance:");

      lcd.setCursor(0, 1);
      lcd.print(distance, 1);
      lcd.print(" cm");

      Serial.print("Distance: ");
      Serial.print(distance, 1);
      Serial.println(" cm");

      // Activate buzzer at 5 cm or below
      if (distance <= 5.0) {
        digitalWrite(buzzerPin, LOW);
      } else {
        digitalWrite(buzzerPin, HIGH);
      }
    }

    delay(500);
  }
}