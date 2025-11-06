#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define ENB 10
#define IN3 8
#define IN4 9
#define LEFT_BTN 2
#define RIGHT_BTN 3
#define STOP_BTN 4
#define POT A0

volatile bool leftPressed = false;
volatile bool rightPressed = false;
String direction = "STOP";

// Create LCD object at I2C address 0x27
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(LEFT_BTN, INPUT_PULLUP);
  pinMode(RIGHT_BTN, INPUT_PULLUP);
  pinMode(STOP_BTN, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(LEFT_BTN), leftISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(RIGHT_BTN), rightISR, CHANGE);

  lcd.setCursor(0, 0);
  lcd.print("DC Motor Ready");
  lcd.setCursor(0, 1);
  lcd.print("Dir: STOP  Duty:0%");
  delay(1500);
  lcd.clear();
}

void loop() {
  int potValue = analogRead(POT);
  int speed = map(potValue, 0, 1023, 0, 255);
  int dutyCycle = map(speed, 0, 255, 0, 100);

  // Stop button
  if (digitalRead(STOP_BTN) == LOW) {
    stopMotor();
    direction = "STOP";
  }
  // Left button
  else if (leftPressed && !rightPressed) {
    rotateLeft(speed);
    direction = "LEFT";
  }
  // Right button
  else if (rightPressed && !leftPressed) {
    rotateRight(speed);
    direction = "RIGHT";
  }

  // Display info on LCD
  lcd.setCursor(0, 0);
  lcd.print("Dir:");
  lcd.print(direction);
  lcd.print("    "); // Clear tail if text shorter

  lcd.setCursor(0, 1);
  lcd.print("Duty:");
  lcd.print(dutyCycle);
  lcd.print("%   ");

  delay(100);
}

void leftISR() {
  leftPressed = !digitalRead(LEFT_BTN);
}

void rightISR() {
  rightPressed = !digitalRead(RIGHT_BTN);
}

void rotateLeft(int speed) {
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, speed);
  Serial.print("Rotating Left | Speed: ");
  Serial.println(speed);
}

void rotateRight(int speed) {
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENB, speed);
  Serial.print("Rotating Right | Speed: ");
  Serial.println(speed);
}

void stopMotor() {
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, 0);
  Serial.println("Motor Stopped");
}
