#include <Servo.h>

Servo servo;          // preko ovoga komuniciramo sa servo motorom
int angle = 0;        // na koji ugao želimo da se servo okrene (0°-180°)
int dir = 0;          // smer - levo/desno

void setup() {
  Serial.begin(9600);
  servo.attach(9);    // vezujemo se za digitalni pin 9
  servo.write(0);     // inicijalno na uglu od 0° - početni položaj
}

void loop() {
  angle += dir;
  if (angle >= 180) {
    angle = 180;
    dir = -1;
  }
  if (angle <= 0) {
    angle = 0;
    dir = 1;
  }

  servo.write(angle);
  delay(20);          // delay određuje brzinu rotiranja
}