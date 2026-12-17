/*
* @ File:   Sketch_08.2_MicPassthrough.ino
* @ Author: [Eason Shen]
* @ Date:   [2026-11-27]
*/

#include <Freenove_ES8311.h>

// Audio pins
#define PIN_I2C_SDA      7
#define PIN_I2C_SCL      8
#define ES8311_I2C_ADDR  0x18

#define PIN_I2S_MCLK     9
#define PIN_I2S_BCLK     10
#define PIN_I2S_DIN      11    
#define PIN_I2S_WS       12
#define PIN_I2S_DOUT     13    
#define PIN_PA_EN        53    

// Audio parameters
#define SAMPLE_RATE      24000 
#define MCLK_MULTIPLE    256
#define OUTPUT_VOLUME    65    
#define MIC_GAIN_DB      36    

#define ECHO_BUF_BYTES   960   

Freenove_ES8311 audio;
uint8_t echoBuf[ECHO_BUF_BYTES];

void setup() {
  Serial.begin(115200);

  // Configure I2C, I2S, and PA control pins
  audio.setI2CPins(PIN_I2C_SDA, PIN_I2C_SCL, ES8311_I2C_ADDR);
  audio.setI2SPins(PIN_I2S_BCLK, PIN_I2S_WS, PIN_I2S_DOUT, PIN_I2S_DIN, PIN_I2S_MCLK);
  audio.setPAPin(PIN_PA_EN);

  // Initialize audio codec
  if (!audio.begin(SAMPLE_RATE, MCLK_MULTIPLE, OUTPUT_VOLUME, MIC_GAIN_DB, true)) {
    Serial.println("Audio init failed (I2S or ES8311)!");
    while (true) {
      delay(1000);
    }
  }
}

void loop() {
  // Read real-time 16-bit PCM samples
  size_t bytesRead = audio.read(echoBuf, ECHO_BUF_BYTES);
  if (bytesRead == 0) {
    Serial.println("I2S read failed, no data from microphone.");
    delay(100);
    return;
  }

  // Write captured samples directly to speaker output
  size_t bytesWritten = audio.write(echoBuf, bytesRead);
  if (bytesWritten != bytesRead) {
    Serial.printf("Audio drop: %u read, %u written\n", (unsigned)bytesRead, (unsigned)bytesWritten);
  }
}