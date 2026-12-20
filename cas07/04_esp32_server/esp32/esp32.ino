#include <WiFi.h>
#include <WebServer.h>
#include "environment.h"

WebServer server(80);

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
  Serial.print("Open in browser: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();
}