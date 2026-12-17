/*
* @ File:   Sketch_09.2_WiFi_AP.ino
* @ Author: [Eason Shen]
* @ Date:   [2026-11-27]
*/

#include <WiFi.h>
#include <WebServer.h>

const char *ap_ssid     = "Freenove ESP32-P4 Board";
const char *ap_password = "";

WebServer server(80);  // Create an HTTP web server on port 80

// Handle HTTP requests to the root path "/"
void handleRoot() {
  const char *html =
    "<!DOCTYPE html>"
    "<html>"
    "<head>"
    "<meta charset='UTF-8'>"
    "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
    "<title>ESP32-P4 AP</title>"
    "</head>"
    "<body style='text-align:center; margin-top:60px; font-family:Arial,sans-serif;'>"
    "<h1>Wi-Fi Text</h1>"
    "</body>"
    "</html>";
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);

  // Set Wi-Fi to Access Point mode and start the hotspot
  WiFi.mode(WIFI_AP);
  if (!WiFi.softAP(ap_ssid, ap_password)) {
    Serial.println("SoftAP start failed!");
    while (true) {
      delay(1000);
    }
  }

  // Register route handler and start the web server
  server.on("/", handleRoot);
  server.begin();

  Serial.println("Wi-Fi AP started!");
  Serial.printf("AP SSID: %s\n", ap_ssid);
  Serial.print("AP IP  : ");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  server.handleClient();  // Listen for and handle incoming client requests
}