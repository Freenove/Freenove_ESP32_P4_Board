/*
* @ File:   Sketch_05.1_WS2812RGB.ino
* @ Author: [Eason Shen]
* @ Date:   [2026-11-25]
*/

#define PIN_RGB     26
#define BRIGHTNESS  100

// the setup function runs once when you press reset or power the board
void setup() {
  
}

// the loop function runs over and over again forever
void loop() {
  rgbLedWrite(PIN_RGB, BRIGHTNESS, 0, 0);                    // Red
  delay(1000);
  rgbLedWrite(PIN_RGB, 0, BRIGHTNESS, 0);                    // Green
  delay(1000);
  rgbLedWrite(PIN_RGB, 0, 0, BRIGHTNESS);                    // Blue
  delay(1000);
  rgbLedWrite(PIN_RGB, BRIGHTNESS, BRIGHTNESS, 0);           // Yellow
  delay(1000);
  rgbLedWrite(PIN_RGB, 0, BRIGHTNESS, BRIGHTNESS);           // Cyan
  delay(1000);
  rgbLedWrite(PIN_RGB, BRIGHTNESS, 0, BRIGHTNESS);           // Purple
  delay(1000);
  rgbLedWrite(PIN_RGB, BRIGHTNESS, BRIGHTNESS, BRIGHTNESS);  // White
  delay(1000);
  rgbLedWrite(PIN_RGB, 0, 0, 0);                             // Off
  delay(1000);
}