#include <Servo.h>
bool simMode = true;
// Button pins
int buttonOnePin = 13;
int buttonTwoPin = 8;a
//Apartment Scene 1 (Lights)
const int redOne = 12;
const int greenOne = 11;
const int redTwo = 9;
const int greenTwo = 10;
//Puppet Scene 2 (Servos) [L Servo is Linguini's left arm]
const int servoLPin = 5;
const int servoRPin = 6;
const int servoLStart = 140;
const int servoRStart = 30;
const int servoLEnd = 70;
const int servoREnd = 100;
//Office Scene 3 (Servos)
//Table Scene 4 ()

//Sign Scene 5 ()

const int ledPin = 4;
const unsigned long ledDuration = 4000;

bool ledOn = false;
unsigned long ledStart = 0;



// MISC
Servo servoL;
Servo servoR;
const int greenLight = A0;
const int greenState = false;

void setup() {

  Serial.begin(9600);

  pinMode(greenLight, OUTPUT);
  digitalWrite(greenLight, LOW);

  pinMode(buttonOnePin, INPUT_PULLUP);
  pinMode(buttonTwoPin, INPUT_PULLUP);

  pinMode(redOne, OUTPUT);
  pinMode(greenOne, OUTPUT);
  pinMode(redTwo, OUTPUT);
  pinMode(greenTwo, OUTPUT);

  servoL.attach(servoLPin);
  servoL.write(servoLStart);
  servoR.attach(servoRPin);
  servoR.write(servoRStart);

  digitalWrite(redOne, LOW);
  analogWrite(greenOne, 0);
  digitalWrite(redTwo, LOW);
  analogWrite(greenTwo, 0);

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
}

void loop() {
  //Button states
  int buttonStateOne = digitalRead(buttonOnePin);
  int buttonStateTwo = digitalRead(buttonTwoPin);

  // If the button reads LOW, it means contact has been made to GND
  if (buttonStateOne != LOW) {
    digitalWrite(redOne, HIGH);
    analogWrite(greenOne, 150);
    digitalWrite(redTwo, HIGH);
    analogWrite(greenTwo, 150);
    Serial.println("Button Pushed.");

    digitalWrite(ledPin, HIGH);
    ledOn = true;
    ledStart = millis();
  } else {
    digitalWrite(redOne, LOW);
    analogWrite(greenOne, 0);
    digitalWrite(redTwo, LOW);
    analogWrite(greenTwo, 0);
    Serial.println("Button Released.");
  }
  if (buttonStateTwo != LOW) {
    servoL.write(servoLEnd);
    servoR.write(servoREnd);
    Serial.println("Button Pushed.");

    digitalWrite(ledPin, HIGH);
    ledOn = true;
    ledStart = millis();
  } else {
    servoL.write(servoLStart);
    servoR.write(servoRStart);
    Serial.println("Button Released.");
  }
}

void greenButton() {
  digitalWrite(greenLight, HIGH);
  delay(200);
  digitalWrite(greenLight, LOW);
  delay(400);
  digitalWrite(greenLight, HIGH);
  delay(200);
  digitalWrite(greenLight, LOW);
}