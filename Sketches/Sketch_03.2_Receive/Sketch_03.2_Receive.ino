/*
* @ File:   Sketch_03.1_Print.ino
* @ Author: [Eason Shen]
* @ Date:   [2026-11-24]
*/

String inputString = "";      //a String to hold incoming data
bool stringComplete = false;  // whether the string is complete

// the setup function runs once when you press reset or power the board
void setup() {
  Serial.begin(115200);
  Serial.println(String("\nESP32 initialization completed!\n")
                + String("Please input some characters,\n")
                + String("select \"Newline\" below and click send button. \n"));
}

// the loop function runs over and over again forever
void loop() {
  if (Serial.available()) {         // judge whether data has been received
    char inChar = Serial.read();    // read one character
    inputString += inChar;
    if (inChar == '\n') {
      stringComplete = true;
    }
  }
  if (stringComplete) {
    Serial.printf("InputString: %s", inputString.c_str());
    inputString = "";
    stringComplete = false;
  }
}