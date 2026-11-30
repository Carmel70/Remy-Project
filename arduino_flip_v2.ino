#include <Servo.h>

Servo myServo;
const int cardboardPin = 2;
const int servoPin = 9;

bool flipped = false;

void setup() {
  pinMode(cardboardPin, INPUT);
  myServo.attach(servoPin);
  myServo.write(0);
}

void loop() {
  if (digitalRead(cardboardPin) == HIGH) {
    flipped = true;
  }

  if (flipped) {
    myServo.write(180);
  }

  delay(15);
}