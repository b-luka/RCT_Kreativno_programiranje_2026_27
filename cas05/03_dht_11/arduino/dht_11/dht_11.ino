#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
}

// the loop function runs over and over again forever
void loop() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT!");
    delay(2000);
    return;
  }

  // temp,hum\n     22.0,30.0\n
  Serial.print(temperature);
  Serial.print(",");
  Serial.println(humidity);
  delay(2000);
}