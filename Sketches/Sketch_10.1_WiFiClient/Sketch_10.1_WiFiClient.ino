/*
* @ File:   Sketch_10.1_WiFiClient.ino
* @ Author: [Eason Shen]
* @ Date:   [2026-12-10]
*/

#include <WiFi.h>

const char *SSID_ROUTER = "********";
const char *PASSWORD_ROUTER = "********";

// Must match sketchWiFi TCP Server: Local IP + Local PORT (default 8888)
const char *REMOTE_IP = "192.168.1.24";
const uint16_t REMOTE_PORT = 8888;

const uint32_t CONNECT_TIMEOUT_MS = 30000;
const uint32_t RECONNECT_DELAY_MS = 2000;

WiFiClient client;

static bool connectWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID_ROUTER, PASSWORD_ROUTER);
  Serial.printf("Waiting for Wi-Fi \"%s\" ", SSID_ROUTER);

  const uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - start > CONNECT_TIMEOUT_MS) {
      Serial.printf("\nWi-Fi timeout, status %d (SSID correct? 2.4 GHz?)\n",
                    (int)WiFi.status());
      return false;
    }
    delay(500);
    Serial.print('.');
  }
  Serial.println();
  Serial.println("WiFi connected");
  Serial.printf("IP address: %s\n", WiFi.localIP().toString().c_str());
  return true;
}

static bool connectServer() {
  Serial.printf("Connecting to %s:%u\n", REMOTE_IP, REMOTE_PORT);
  if (client.connect(REMOTE_IP, REMOTE_PORT)) {
    Serial.println("Connected");
    client.print("Hello\n");
    client.print("This is my IP.\n");
    return true;
  }
  Serial.println("Connection failed.");
  return false;
}

void setup() {
  Serial.begin(115200);
  delay(300);

  if (!connectWifi()) {
    return;
  }
  delay(500);

  while (!connectServer()) {
    Serial.println("Waiting a moment before retrying...");
    delay(RECONNECT_DELAY_MS);
  }
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    return;
  }

  if (!client.connected()) {
    client.stop();
    Serial.println("Server disconnected, retrying...");
    delay(RECONNECT_DELAY_MS);
    connectServer();
    return;
  }

  if (client.available() > 0) {
    delay(20);
    String line = client.readString();
    Serial.print(REMOTE_IP);
    Serial.print(": ");
    Serial.println(line);
  }

  if (Serial.available() > 0) {
    delay(20);
    String line = Serial.readString();
    client.print(line);
  }
}
