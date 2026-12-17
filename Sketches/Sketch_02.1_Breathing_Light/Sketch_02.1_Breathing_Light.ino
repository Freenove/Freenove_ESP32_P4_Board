/*
* @ File:   Sketch_02.1_PWM.ino
* @ Author: [Eason Shen]
* @ Date:   [2026-11-24]
*/

#define PIN_LED  27

// the setup function runs once when you press reset or power the board
void setup() {
  pinMode(PIN_LED, OUTPUT);
}

// the loop function runs over and over again forever
void loop() {
  // gradually increase the LED brightness
  for (int brightness = 0; brightness <= 255; brightness++) {
    analogWrite(PIN_LED, brightness);
    delay(5);
  }
  delay(100);
  // gradually decrease the LED brightness
  for (int brightness = 255; brightness >= 0; brightness--) {
    analogWrite(PIN_LED, brightness);
    delay(5);
  }
  delay(100);
}