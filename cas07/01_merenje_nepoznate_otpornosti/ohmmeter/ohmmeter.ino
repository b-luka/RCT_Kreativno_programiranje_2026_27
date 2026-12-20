const int analogPin = A0;   // sa pina čitamo vrednost u opsegu 0-1023, 0 - 0V, 1023 - 5V
const float R1 = 2000.0;    // vrednost poznatog otpornika

/*
Kako računamo nepoznatu otpornost?
U kolu imamo na red vezane: idealni naponski generator napona E = 5V,
poznati otpornik R1 = 2kohm, nepoznati otpornik Rx. U kolu teče struja I.
Napon na otporniku R1 je U1 = I * R1, na Rx je Ux = I * Rx. Mi merimo Ux.
Poznate veličine su nam E, R1 i Ux, tražimo Rx.

E = U1 + Ux = I * R1 + I * Rx = I * (R1 + Rx)
=> I = E / (R1 + Rx)
Ux = I * Rx = E / (R1 + Rx) * Rx
Ux * (R1 + Rx) = E * Rx
Ux * R1 + Ux * Rx = E * Rx
E * Rx - Ux * Rx = Ux * R1
=> Rx = Ux * R1 / (E - Ux)

Pošto i množimo i delimo naponom, mogu ostati u obliku signala vrednosti 0-1023.
*/


void setup() {
  Serial.begin(9600);
}

void loop() {
  int raw = analogRead(analogPin);  // Ux

  if (raw >= 1022) {  // nismo dobro povezali kolo, 1 kraj visi
    Serial.println("Otvoreno kolo (nema nepoznatog otpornika)");
  } else if (raw == 0) {  // dobijamo napon od 0V, a računamo napon od tačke GND - 0V => kratak spoj
    Serial.println("Kratak spoj (0 oma)");
  } else {
    float Rx = R1 * (raw / (1023.0 - raw));
    Serial.print("Otpornost Rx = ");
    Serial.print(Rx, 1);
    Serial.println(" oma");
  }

  delay(500);
}