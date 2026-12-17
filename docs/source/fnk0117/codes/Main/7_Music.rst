####################
Chapter 7 Music
####################

Project 7.1 Play Music
**********************

Component List
====================


.. table::
    :align: center
    :class: table-line

    +----------+-----------+
    | Freenove | USB Cable |
    | ESP32-P4 | ×1        |
    | Board    |           |
    | (N16R32) | |img104|  |
    | ×1       |           |
    |          |           |
    | |img103| |           |
    +----------+-----------+
    | SD Card  | SD Card   |
    | ×1       | Reader ×1 |
    |          |           |
    | |img105| | |img106|  |
    +----------+-----------+
    | Speaker ×1           |
    |                      |
    | |img107|             |
    +----------+-----------+

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/7_Music/7_Music_03.png
    :align: center
    :class: image-border

Insert the SD card into the SD card slot on the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/7_Music/7_Music_04.png
    :align: center
    :class: image-border

Connect the speaker to the speaker connector on the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/7_Music/7_Music_05.png
    :align: center
    :class: image-border

Sketch
====================

Install the Required Library
----------------------------

Click **Sketch** → **Include Library** → **Add .ZIP Library...**


.. image:: ../_static/imgs/7_Music/7_Music_06.png
    :align: center

Select **Freenove_ESP32_P4_Board\\Libraries\\Freenove_Es8311_Audio_Driver_v1.0.0.zip**.


.. image:: ../_static/imgs/7_Music/7_Music_07.png
    :align: center

Open the **Sketch_07.1_Music** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_07.1_Music.ino**.

Sketch_07.1_Music
--------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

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

Code Explanation
--------------------

Include the header files


.. code-block:: c
    :linenos:
    :dedent:

    #include <FS.h>
    #include <SD_MMC.h>
    #include <Freenove_ES8311.h>

Define the pins required for the SD card


.. code-block:: c
    :linenos:
    :dedent:

    #define SD_VDD_EN   45
    #define SD_MMC_CLK  43
    #define SD_MMC_CMD  44
    #define SD_MMC_D0   39
    #define SD_MMC_D1   40
    #define SD_MMC_D2   41
    #define SD_MMC_D3   42

Define the audio pins


.. code-block:: c
    :linenos:
    :dedent:

    #define PIN_I2C_SDA     7
    #define PIN_I2C_SCL     8
    #define ES8311_I2C_ADDR 0x18
    
    #define PIN_I2S_MCLK    9
    #define PIN_I2S_BCLK    10
    #define PIN_I2S_DIN     11
    #define PIN_I2S_WS      12
    #define PIN_I2S_DOUT    13
    #define PIN_PA_EN       53

Set the audio output parameters and audio file path


.. code-block:: c
    :linenos:
    :dedent:

    #define SAMPLE_RATE     24000
    #define MCLK_MULTIPLE   256
    #define OUTPUT_VOLUME   70
    
    #define MUSIC_PATH      "/music/Music.wav"
    #define CHUNK_BYTES     4096

Initialize the SD card


.. code-block:: c
    :linenos:
    :dedent:

    pinMode(SD_VDD_EN, OUTPUT);
    digitalWrite(SD_VDD_EN, LOW);
    delay(50);
    
    SD_MMC.setPins(SD_MMC_CLK, SD_MMC_CMD, SD_MMC_D0, SD_MMC_D1, SD_MMC_D2, SD_MMC_D3);
    if (!SD_MMC.begin("/sdcard", false) || SD_MMC.cardType() == CARD_NONE) {
      Serial.println("SD Card mount failed!");
      while (true) delay(1000);
    }

Initialize serial communication, configure the SD card pins, and mount the SD card in 4-bit mode


.. code-block:: c
    :linenos:
    :dedent:

    Serial.begin(115200);
    while (!Serial);
    
    // configure SDMMC pins
    if (!SD_MMC.setPins(SD_MMC_CLK, SD_MMC_CMD, SD_MMC_D0, SD_MMC_D1, SD_MMC_D2, SD_MMC_D3)) {
      Serial.println("SDMMC pin configuration failed!");
      return;
    }
    
    // mount the SD card in 4-bit mode
    if (!SD_MMC.begin("/sdcard", false)) {
      Serial.println("Card Mount Failed! Please check the SD card.");
      return;
    }

Open the WAV file and parse its header


.. code-block:: c
    :linenos:
    :dedent:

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

Initialize the audio system and start audio output


.. code-block:: c
    :linenos:
    :dedent:

    audio.setI2CPins(PIN_I2C_SDA, PIN_I2C_SCL, ES8311_I2C_ADDR);
    audio.setI2SPins(PIN_I2S_BCLK, PIN_I2S_WS, PIN_I2S_DOUT, PIN_I2S_DIN, PIN_I2S_MCLK);
    audio.setPAPin(PIN_PA_EN);
    
    if (!audio.begin(SAMPLE_RATE, MCLK_MULTIPLE, OUTPUT_VOLUME, -1, false)) {
      Serial.println("Audio init failed (I2S or ES8311)");
      while (true) delay(1000);
    }
    
    Serial.println("Start playing WAV...");

Locate the beginning of the audio data, read it in chunks, and play it


.. code-block:: c
    :linenos:
    :dedent:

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

Before uploading the code, copy the audio files to the SD card. We recommend using the SD card and card reader included in the kit.


.. table::
    :align: center
    :class: table-line

    +----------+-----------+
    | SD Card  | SD Card   |
    |          | Reader    |
    |          |           |
    | |img118| | |img119|  |
    +----------+-----------+

Copy the **music** folder from **Freenove_ESP32_P4_Board\\Sketches\\Sketch_07.1_Play_Music** to the root directory of the SD card.


.. image:: ../_static/imgs/7_Music/7_Music_08.png
    :align: center

Upload
--------------------

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/2_PWM/2_PWM_02.png
    :align: center

After the code has been uploaded successfully, the speaker will automatically play the music.


.. |img103| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img104| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
.. |img105| image:: ../_static/imgs/7_Music/7_Music_00.png
   :width: 31%
   :class: no-scaled-link
.. |img106| image:: ../_static/imgs/7_Music/7_Music_01.png
   :width: 66%
   :class: no-scaled-link
.. |img107| image:: ../_static/imgs/7_Music/7_Music_02.png
   :width: 48%
   :class: no-scaled-link
.. |img118| image:: ../_static/imgs/7_Music/7_Music_00.png
   :width: 23%
   :class: no-scaled-link
.. |img119| image:: ../_static/imgs/7_Music/7_Music_01.png
   :width: 52%
   :class: no-scaled-link
