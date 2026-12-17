/*
* @ File:   Sketch_10.1_BLE_Data.ino
* @ Author: [Eason Shen]
* @ Date:   [2026-11-28]
*/

#include <BLE.h>

#define BLE_DEVICE_NAME  "Freenove ESP32-P4 Board"

BLEStream bleSerial;

void setup() {
  Serial.begin(115200);

  // Register BLE connection and disconnection callbacks
  bleSerial.onConnect([](const BLEConnInfo &connInfo) {
    Serial.printf("BLE connected: %s\n", connInfo.getAddress().toString().c_str());
  });
  bleSerial.onDisconnect([](const BLEConnInfo &connInfo, uint8_t reason) {
    Serial.printf("BLE disconnected (reason: 0x%02X), waiting for reconnection...\n", reason);
  });

  // Start BLE UART service and advertising
  BTStatus status = bleSerial.begin(BLE_DEVICE_NAME);
  if (!status) {
    Serial.printf("BLE start failed! (%s)\n", status.toString());
    while (true) {
      delay(1000);
    }
  }

  Serial.printf("BLE ready! Device name: %s\n", BLE.getDeviceName().c_str());
}

void loop() {
  // 1. Client -> Serial Monitor
  if (bleSerial.available()) {
    int lastChar = -1;
    while (bleSerial.available()) {
      int c = bleSerial.read();
      if (c >= 0) {
        Serial.write((uint8_t)c);
        lastChar = c;
      }
    }
    if (lastChar != '\n') {
      Serial.println();
    }
  }

  // 2. Serial Monitor -> Client
  if (Serial.available()) {
    uint8_t buf[128];
    int len = Serial.available();
    if (len > (int)sizeof(buf)) {
      len = sizeof(buf);
    }
    size_t bytesRead = Serial.readBytes((char *)buf, len);
    if (bytesRead > 0) {
      bleSerial.write(buf, bytesRead);
    }
  }

  delay(10);
}