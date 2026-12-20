#include <WiFi.h>         // wifi biblioteka za uspostavljanje wifi konekcije
#include <WebServer.h>    // webserver nam otvara server sa kojim vrsimo komunikaciju
#include "environment.h"  // naš definisan header fajl sa WIFI_SSID i WIFI_PASS

/*
Header (.h) fajl služi da se u njemu definišu funkcije i konstante koje se kasnije
implementiraju u odgovarajućem izvornom (.c) fajlu. Pošto se mogu uvoziti na više
mesta, potrebno je zaštititi se od redefinicije funkcija ako bismo više od jednom
uključili isti header fajl, što radimo preko header guarda. environment.h ima strukturu:

#ifndef ESP32_WIFI_ENV
#define ESP32_WIFI_ENV

#define WIFI_SSID "SSID"
#define WIFI_PASS "PASS"

#endif // ESP32_WIFI_ENV
*/

WebServer server(80); // otvaramo server na portu 80 (port 80 znači da koristimo HTTP)

// funkcija koja se zove kada neko gađa / (bilo koju rutu)
void handleRoot() {
  String html = "<html>";
  html += "<h1>Hello World!</h1>";
  html += "<p>Hello from ESP32 Web Server!</p>";
  html += "</html>";

  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  Serial.print("Connecting to WiFi");

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected!");
  Serial.print("Open in browser: http://"); // konekcija preko lokalnog IP-a,
  Serial.println(WiFi.localIP());           // pristupamo uređajem u istoj mreži

  server.on("/", handleRoot); // kada neko gađa rutu /, zovemo funkciju handleRoot
  server.begin();
}

void loop() {
  server.handleClient();  // funkcija definisana u WebServer.h koja sama
                          // obrađuje klijentske zahteve
}