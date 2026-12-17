/*
* @ File:   Sketch_09.3_AP_Station.ino
* @ Author: [Eason Shen]
* @ Date:   [2026-12-10]
*/

#include <Arduino.h>
#include <WiFi.h>

// Router (Station side). Only 2.4 GHz is supported by the ESP32-C6.
const char *SSID_ROUTER = "********";
const char *PASSWORD_ROUTER = "********";

// SoftAP side: phone/PC can join this hotspot to talk to the board directly
const char *SSID_AP = "Freenove ESP32-P4 Board";
const char *PASSWORD_AP = "freenove";  // WPA2: use at least 8 characters

const uint32_t CONNECT_TIMEOUT_MS = 30000;

void setup() {
  Serial.begin(115200);
  while (!Serial);

  Serial.println("Starting Wi-Fi AP + Station (radio side: on-board ESP32-C6)");

  delay(100);

  // Concurrent SoftAP + Station (not WIFI_AP alone, or Station would replace AP)
  WiFi.mode(WIFI_AP_STA);

  Serial.println("Setting soft-AP ...");
  const bool apOk = WiFi.softAP(SSID_AP, PASSWORD_AP);
  if (apOk) {
    Serial.println("Soft-AP ready");
    Serial.printf("Soft-AP SSID:       %s\n", SSID_AP);
    Serial.printf("Soft-AP IP address: %s\n", WiFi.softAPIP().toString().c_str());
    Serial.printf("Soft-AP MAC:        %s\n", WiFi.softAPmacAddress().c_str());
  } else {
    Serial.println("Soft-AP failed");
  }

  Serial.printf("\nSetting Station, connecting to \"%s\" ...\n", SSID_ROUTER);
  WiFi.begin(SSID_ROUTER, PASSWORD_ROUTER);

  const uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - start > CONNECT_TIMEOUT_MS) {
      Serial.printf("Station timeout after %u ms, status %d\n",
                    (unsigned)CONNECT_TIMEOUT_MS, (int)WiFi.status());
      Serial.println("Check SSID/password, and that the AP is 2.4 GHz");
      Serial.println("Setup End (AP may still be up)");
      return;
    }
    delay(500);
    Serial.print('.');
  }

  Serial.println();
  Serial.println("Station connected");
  Serial.printf("Station IP address: %s\n", WiFi.localIP().toString().c_str());
  Serial.printf("Gateway:            %s\n", WiFi.gatewayIP().toString().c_str());
  Serial.printf("RSSI:               %d dBm\n", WiFi.RSSI());
  Serial.println("Setup End");
}

void loop() {

}