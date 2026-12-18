#include <WiFi.h>
#include <WebServer.h>
#include "environment.h"

WebServer server(80);
int counter = 0;

void handleRoot() {
  String html = "<html>";
  html += "<head><meta http-equiv='refresh' content='5'><title>ESP32 WEB</title></head><body>";
  html += "<h1>Hello World!</h1>";
  html += "<p>Counter: ";
  html += counter;
  html += "</p>";
  html += "</body></html>";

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
  Serial.print("Open in browser: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();
  counter++;
  delay(5000);
}