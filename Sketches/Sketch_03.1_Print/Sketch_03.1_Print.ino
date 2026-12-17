/*
* @ File:   Sketch_03.1_Print.ino
* @ Author: [Eason Shen]
* @ Date:   [2026-11-24]
*/

// the setup function runs once when you press reset or power the board
void setup() {
  Serial.begin(115200);                       // initialize serial communication at 115200 bps
  while (!Serial);
  Serial.println("Freenove ESP32-P4 Board initialization completed!");
}

// the loop function runs over and over again forever
void loop() {
  Serial.println("Freenove Print Test");     // print text with a new line
  delay(1500);
}