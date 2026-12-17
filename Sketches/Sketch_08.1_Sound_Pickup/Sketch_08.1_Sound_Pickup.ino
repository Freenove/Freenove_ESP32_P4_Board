/*
* @ File:   Sketch_08.1_Sound_Pickup.ino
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

// Sampling parameters
#define SAMPLE_RATE      24000
#define MCLK_MULTIPLE    256
#define MIC_GAIN_DB      36   
#define AUDIO_BUF_BYTES  2400 

Freenove_ES8311 audio;
uint8_t audioBuf[AUDIO_BUF_BYTES];

void setup() {
  Serial.begin(115200);

  // Configure I2C, I2S, and PA control pins
  audio.setI2CPins(PIN_I2C_SDA, PIN_I2C_SCL, ES8311_I2C_ADDR);
  audio.setI2SPins(PIN_I2S_BCLK, PIN_I2S_WS, PIN_I2S_DOUT, PIN_I2S_DIN, PIN_I2S_MCLK);
  audio.setPAPin(PIN_PA_EN);

  // Initialize audio
  if (!audio.begin(SAMPLE_RATE, MCLK_MULTIPLE, 0, MIC_GAIN_DB, true)) {
    Serial.println("Audio init failed (I2S or ES8311)!");
    while (true) {
      delay(1000);
    }
  }

  audio.setPA(false);
}

void loop() {
  // Read 16-bit PCM samples
  size_t bytesRead = audio.read(audioBuf, AUDIO_BUF_BYTES);
  if (bytesRead < 2) {
    delay(10);
    return;
  }

  int16_t *samples = (int16_t *)audioBuf;
  size_t sampleCount = bytesRead / 2;

  int32_t sum = 0;
  for (size_t i = 0; i < sampleCount; i++) {
    sum += samples[i];
  }
  int32_t mean = sum / (int32_t)sampleCount;

  // Compute mean absolute amplitude as sound level
  uint32_t absSum = 0;
  for (size_t i = 0; i < sampleCount; i++) {
    int32_t diff = (int32_t)samples[i] - mean;
    absSum += (diff >= 0) ? diff : -diff;
  }
  uint32_t soundLevel = absSum / sampleCount;

  // Print sound level
  Serial.printf("SoundLevel:%lu\n", (unsigned long)soundLevel);
}