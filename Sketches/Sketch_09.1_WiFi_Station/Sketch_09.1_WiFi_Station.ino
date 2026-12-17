/*
* @ File:   Sketch_09.1_WiFi_Station.ino
* @ Author: [Eason Shen]
* @ Date:   [2026-11-27]
*/

#include <WiFi.h>

const char *ssid     = "******";
const char *password = "******";

void setup() {
  Serial.begin(115200);
  while (!Serial);

  // Set Wi-Fi to Station (STA) mode and start connecting
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.printf("Connecting to %s", ssid);
  unsigned long startTime = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (millis() - startTime > 20000) {
      Serial.println("\nConnection timeout! Check SSID, password, or ensure 2.4 GHz Wi-Fi.");
      return;
    }
  }

  // Print the assigned local IP address
  Serial.println("\nWiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {

}