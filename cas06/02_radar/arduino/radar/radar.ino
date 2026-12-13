#include <Servo.h>

Servo servo;                  // operacije sa servom
const int servoPin = 9;       // pin za komunikaciju sa servom
const int trigPin = 3;        // pin za trigger output
const int echoPin = 2;        // pin za echo input

void setup() {
  Serial.begin(9600);
  servo.attach(servoPin);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);  
}

void loop() {
  for (int angle = 20; angle <= 160; angle += 2) {    // ograničavamo opseg radi stabilnosti servo motora
    servo.write(angle);
    delay(40);

    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    long duration = pulseIn(echoPin, HIGH, 30000);
    float distance = duration * 0.0343 / 2.0;

    // "angle,distance\n"
    // ovaj par jedinstveno određuje tačku u 2D prostoru
    Serial.print(angle);
    Serial.print(",");
    Serial.println(distance);
  }
}