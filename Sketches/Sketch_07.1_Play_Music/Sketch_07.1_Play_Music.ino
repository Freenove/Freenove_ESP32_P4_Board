/*
* @ File:   Sketch_07.1_Play_Music.ino
* @ Author: [Eason Shen]
* @ Date:   [2026-11-25]
*/

#include <FS.h>
#include <SD_MMC.h>
#include <Freenove_ES8311.h>

// SD card pins
#define SD_VDD_EN   45
#define SD_MMC_CLK  43
#define SD_MMC_CMD  44
#define SD_MMC_D0   39
#define SD_MMC_D1   40
#define SD_MMC_D2   41
#define SD_MMC_D3   42

// Audio pins
#define PIN_I2C_SDA     7
#define PIN_I2C_SCL     8
#define ES8311_I2C_ADDR 0x18

#define PIN_I2S_MCLK    9
#define PIN_I2S_BCLK    10
#define PIN_I2S_DIN     11
#define PIN_I2S_WS      12
#define PIN_I2S_DOUT    13
#define PIN_PA_EN       53

#define SAMPLE_RATE     24000
#define MCLK_MULTIPLE   256
#define OUTPUT_VOLUME   70

#define MUSIC_PATH      "/music/Music.wav"
#define CHUNK_BYTES     4096

Freenove_ES8311 audio;
File wavFile;

// WAV parameters
uint16_t wavChannels   = 1;
uint32_t wavSampleRate = 24000;
uint16_t wavBits       = 16;
uint32_t wavDataOffset = 0;
uint32_t wavDataSize   = 0;

uint8_t  readBuf[CHUNK_BYTES];
int16_t  monoBuf[CHUNK_BYTES / 4];

bool parseWavHeader(File &file) {
  char id[4];
  uint32_t chunkSize = 0;

  file.seek(0);
  if (file.read((uint8_t *)id, 4) != 4 || memcmp(id, "RIFF", 4) != 0) {
    Serial.println("Invalid WAV: missing RIFF header.");
    return false;
  }
  file.read((uint8_t *)&chunkSize, 4);
  if (file.read((uint8_t *)id, 4) != 4 || memcmp(id, "WAVE", 4) != 0) {
    Serial.println("Invalid WAV: missing WAVE header.");
    return false;
  }

  bool foundFmt = false;
  bool foundData = false;

  while (file.available() >= 8) {
    if (file.read((uint8_t *)id, 4) != 4) break;
    if (file.read((uint8_t *)&chunkSize, 4) != 4) break;

    if (memcmp(id, "fmt ", 4) == 0) {
      uint16_t audioFormat = 0;
      uint32_t byteRate = 0;
      uint16_t blockAlign = 0;

      file.read((uint8_t *)&audioFormat, 2);
      file.read((uint8_t *)&wavChannels, 2);
      file.read((uint8_t *)&wavSampleRate, 4);
      file.read((uint8_t *)&byteRate, 4);
      file.read((uint8_t *)&blockAlign, 2);
      file.read((uint8_t *)&wavBits, 2);

      if (chunkSize > 16) {
        file.seek(file.position() + (chunkSize - 16));
      }
      if (audioFormat != 1 || wavBits != 16 || (wavChannels != 1 && wavChannels != 2)) {
        Serial.println("Unsupported WAV format!");
        return false;
      }
      foundFmt = true;
    } else if (memcmp(id, "data", 4) == 0) {
      wavDataOffset = file.position();
      wavDataSize   = chunkSize;
      foundData = true;
      break;
    } else {
      uint32_t skip = chunkSize + (chunkSize & 1);
      file.seek(file.position() + skip);
    }
  }

  return (foundFmt && foundData);
}

void setup() {
  Serial.begin(115200);

  // Initialize SD card
  pinMode(SD_VDD_EN, OUTPUT);
  digitalWrite(SD_VDD_EN, LOW);
  delay(50);

  SD_MMC.setPins(SD_MMC_CLK, SD_MMC_CMD, SD_MMC_D0, SD_MMC_D1, SD_MMC_D2, SD_MMC_D3);
  if (!SD_MMC.begin("/sdcard", false) || SD_MMC.cardType() == CARD_NONE) {
    Serial.println("SD Card mount failed!");
    while (true) delay(1000);
  }

  // Parse audio files on the SD card
  wavFile = SD_MMC.open(MUSIC_PATH, FILE_READ);
  if (!wavFile) {
    Serial.printf("Failed to open %s\n", MUSIC_PATH);
    while (true) delay(1000);
  }
  if (!parseWavHeader(wavFile)) {
    wavFile.close();
    while (true) delay(1000);
  }

  Serial.printf("WAV loaded: %lu Hz, %u-bit, %u ch, %lu bytes\n",
                (unsigned long)wavSampleRate, wavBits, wavChannels, (unsigned long)wavDataSize);

  // Initialize audio output
  audio.setI2CPins(PIN_I2C_SDA, PIN_I2C_SCL, ES8311_I2C_ADDR);
  audio.setI2SPins(PIN_I2S_BCLK, PIN_I2S_WS, PIN_I2S_DOUT, PIN_I2S_DIN, PIN_I2S_MCLK);
  audio.setPAPin(PIN_PA_EN);

  if (!audio.begin(SAMPLE_RATE, MCLK_MULTIPLE, OUTPUT_VOLUME, -1, false)) {
    Serial.println("Audio init failed (I2S or ES8311)");
    while (true) delay(1000);
  }

  Serial.println("Start playing WAV...");
}

void loop() {
  wavFile.seek(wavDataOffset);
  uint32_t remaining = wavDataSize;

  while (remaining > 0) {
    size_t toRead = remaining > CHUNK_BYTES ? CHUNK_BYTES : remaining;
    if (wavChannels == 2) {
      toRead &= ~0x03;
      if (toRead == 0) break;
    }

    size_t bytesRead = wavFile.read(readBuf, toRead);
    if (bytesRead == 0) break;
    remaining -= bytesRead;

    if (wavChannels == 1) {
      audio.write(readBuf, bytesRead);
    } else {
      size_t frames = bytesRead / 4;
      int16_t *stereo = (int16_t *)readBuf;
      for (size_t i = 0; i < frames; i++) {
        int32_t mixed = ((int32_t)stereo[2 * i] + (int32_t)stereo[2 * i + 1]) / 2;
        monoBuf[i] = (int16_t)mixed;
      }
      audio.write((const uint8_t *)monoBuf, frames * 2);
    }
  }

  Serial.println("Track finished, replaying...");
  delay(1000);
}