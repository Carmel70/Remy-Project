#include <Servo.h>

Servo myServo;
Servo myServo2;
Servo myServo3;

const int switchPin = 2;
const int servoPin = 9;

const int switchPin_sign = 7;
const int servoPin_sign = 11;

const int switchPin_chef = 5;
const int servoPin_chef = 12; 

const int ledPin = 4;

const unsigned long ledDuration = 4000; 

bool lastSwitch = LOW;
bool lastSwitch_sign = LOW;
bool lastSwitch_chef = LOW;

bool ledOn = false;
unsigned long ledStart = 0;

void setup() {
  pinMode(switchPin, INPUT);
  myServo.attach(servoPin);
  myServo.write(0);

  pinMode(switchPin_sign, INPUT);
  myServo2.attach(servoPin_sign);
  myServo2.write(0);

  pinMode(switchPin_chef, INPUT);
  myServo3.write(0); 
  myServo3.attach(servoPin_chef);
  myServo3.write(0);

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  //LED self-test: should light for 1 second at startup
  Serial.println("Startup: LED test ON");
  digitalWrite(ledPin, HIGH);
  delay(1000);
  digitalWrite(ledPin, LOW);
  Serial.println("Startup: LED test OFF");
  Serial.println("Ready");
  

}

void loop() {

  // Plate
  bool switchState = digitalRead(switchPin);
  if (switchState == HIGH && lastSwitch == LOW) {
    myServo.write(180); 

    digitalWrite(ledPin, HIGH);
    ledOn = true;
    ledStart = millis();
  }
  lastSwitch = switchState;

  // Sign
  bool switchState_sign = digitalRead(switchPin_sign);
  if (switchState_sign == HIGH && lastSwitch_sign == LOW) {
    myServo2.write(180);  

    digitalWrite(ledPin, HIGH);
    ledOn = true;
    ledStart = millis();
  }
  lastSwitch_sign = switchState_sign;

  // Chef
  bool switchState_chef = digitalRead(switchPin_chef);
  if (switchState_chef == HIGH && lastSwitch_chef == LOW) {
    myServo3.write(180);  
    digitalWrite(ledPin, HIGH);
    ledOn = true;
    ledStart = millis();

  }
  // LED off timer
  if (ledOn && millis() - ledStart >= ledDuration) {
    digitalWrite(ledPin, LOW);
    Serial.println("LED OFF (timer finished)");
    ledOn = false;
  }



  delay(15);
}