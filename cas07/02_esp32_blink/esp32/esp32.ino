const int ledPin = 2; // pin 2 je led dioda

void setup() {
  Serial.begin(115200); // ESP32 koristi 115200 (~14.4kB/s) bps umesto Arduinovih 9600bps (~1.2kB/s)
  pinMode(ledPin, OUTPUT);
  Serial.println("Starting ESP32...");
}

void loop() {
  digitalWrite(ledPin, HIGH);
  Serial.println("LED ON");
  delay(1000);

  digitalWrite(ledPin, LOW);
  Serial.println("LED OFF");
  delay(1000);
}
