/*
* @ File:   Sketch_10.2_WiFiServer.ino
* @ Author: [Eason Shen]
* @ Date:   [2026-12-10]
*/

#include <WiFi.h>

const char *SSID_ROUTER = "FYI_2.4G";
const char *PASSWORD_ROUTER = "freenove208";

// Must match sketchWiFi TCP Client Remote PORT (default 80)
const uint16_t PORT = 80;

const uint32_t CONNECT_TIMEOUT_MS = 30000;

WiFiServer server(PORT);

void setup() {
  Serial.begin(115200);
  delay(300);

  Serial.printf("Connecting to \"%s\"\n", SSID_ROUTER);
  WiFi.disconnect(true, true);
  delay(100);
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID_ROUTER, PASSWORD_ROUTER);

  const uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - start > CONNECT_TIMEOUT_MS) {
      Serial.printf("\nWi-Fi timeout, status %d (SSID correct? 2.4 GHz?)\n",
                    (int)WiFi.status());
      return;
    }
    delay(500);
    Serial.print('.');
  }

  Serial.println();
  Serial.println("WiFi connected.");
  Serial.printf("IP address: %s\n", WiFi.localIP().toString().c_str());
  Serial.printf("IP port:    %u\n", PORT);
  Serial.println("In sketchWiFi: TCP Client -> Remote IP = address above, Remote PORT = 80");

  server.begin();
  server.setNoDelay(true);
  WiFi.setAutoReconnect(true);
  Serial.println("TCP server listening, waiting for a client...");
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    return;
  }

  WiFiClient client = server.accept();  // listen for incoming clients
  if (!client) {
    delay(10);
    return;
  }

  Serial.printf("Client connected from %s:%u\n",
                client.remoteIP().toString().c_str(), client.remotePort());

  while (client.connected()) {
    if (client.available()) {
      Serial.println(client.readStringUntil('\n'));
      while (client.read() > 0) {
        // clear any leftover bytes in this burst
      }
    }
    if (Serial.available()) {
      client.print(Serial.readStringUntil('\n'));
      while (Serial.read() > 0) {
        // clear any leftover bytes in this burst
      }
    }
    delay(1);
  }

  client.stop();
  Serial.println("Client Disconnected.");
}
