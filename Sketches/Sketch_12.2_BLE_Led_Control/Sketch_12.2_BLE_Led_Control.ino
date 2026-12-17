/*
* @ File:   Sketch_10.2_BLE_Led_Control.ino
* @ Author: [Eason Shen]
* @ Date:   [2026-11-30]
*/

#include <BLE.h>

#define PIN_LED          27             
#define BLE_DEVICE_NAME  "Freenove ESP32-P4 Board"

BLEStream bleSerial;

void setup() {
  Serial.begin(115200);

  // Initialize LED pin and turn it off initially
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);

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
  Serial.println("Send \"LED_ON\" or \"LED_OFF\" from your BLE client.");
}

void loop() {
  // Check if any BLE command has arrived
  if (bleSerial.available()) {
    delay(10);  // Wait briefly for the complete message to arrive
    String cmd = "";
    while (bleSerial.available()) {
      int c = bleSerial.read();
      if (c >= 0) {
        cmd += (char)c;
      }
    }
    cmd.trim();  // Remove leading/trailing spaces, '\r', and '\n'

    if (cmd.length() > 0) {
      Serial.printf("Received command: %s\n", cmd.c_str());

      if (cmd == "LED_ON") {
        digitalWrite(PIN_LED, HIGH);
        bleSerial.println("LED is ON");
      } else if (cmd == "LED_OFF") {
        digitalWrite(PIN_LED, LOW);
        bleSerial.println("LED is OFF");
      } else {
        bleSerial.println("Invalid command! Use LED_ON or LED_OFF.");
      }
    }
  }

  delay(10);
}