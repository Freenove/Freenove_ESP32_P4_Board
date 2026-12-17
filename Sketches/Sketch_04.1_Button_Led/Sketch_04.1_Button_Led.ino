/*
* @ File:   Sketch_04.1_Button_Led.ino
* @ Author: [Eason Shen]
* @ Date:   [2026-11-24]
*/

#define PIN_LED     27 
#define PIN_BUTTON  35 

bool ledState = false;

// the setup function runs once when you press reset or power the board
void setup() {
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BUTTON, INPUT_PULLUP);               
}

// the loop function runs over and over again forever
void loop() {
  if (digitalRead(PIN_BUTTON) == LOW) {             // detect button press
    delay(20);
    if (digitalRead(PIN_BUTTON) == LOW) {           // confirm button is still pressed
      ledState = !ledState;                         // toggle LED state
      digitalWrite(PIN_LED, ledState ? HIGH : LOW); // update LED output
      while (digitalRead(PIN_BUTTON) == LOW);       // wait until button is released
      delay(20);
    }
  }
}