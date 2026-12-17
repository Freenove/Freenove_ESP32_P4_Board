####################
Chapter 8 Microphone
####################

The Freenove ESP32-P4 Board has a built-in microphone. In this chapter, you will learn about microphones.

Project 8.1 Sound Pickup
************************

Component List
====================


.. table::
    :align: center
    :class: table-line

    +----------+-----------+
    | Freenove | USB Cable |
    | ESP32-P4 | ×1        |
    | Board    |           |
    | (N16R32) | |img123|  |
    | ×1       |           |
    |          |           |
    | |img122| |           |
    +----------+-----------+

Component Knowledge
====================

Electret Condenser Microphone (ECM)
-----------------------------------

An Electret Condenser Microphone (ECM) is a commonly used analog microphone based on the principle of capacitance variation. It integrates a movable diaphragm, an electret backplate with a permanent electrostatic charge, and a field-effect transistor (FET) for impedance conversion into a single metal housing to capture and convert sound signals. Its working principle mainly involves a tiny capacitor formed by the diaphragm and the backplate. When the diaphragm detects changes in sound pressure and vibrates slightly, the capacitance between the plates changes accordingly, converting these mechanical vibrations into corresponding analog electrical signals for sound capture and transmission.

Electret condenser microphones feature a simple structure, high sensitivity, a wide frequency response, and low cost. They are widely used in voice recording devices, communication headsets, household appliances, and various embedded audio modules. Thanks to their mature manufacturing processes and simple peripheral circuit design, electret condenser microphones are well suited for everyday voice capture and embedded audio development.


.. rst-class:: center

|mic00| |mic01|

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/1_LED/1_LED_06.png
    :align: center
    :class: image-border

Sketch
====================

Open the **Sketch_08.1_Sound_Pickup** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_08.1_Sound_Pickup.ino**.

Sketch_08.1_Sound_Pickup
------------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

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

Code Explanation
--------------------

Include the header file


.. code-block:: c
    :linenos:
    :dedent:

    #include <Freenove_ES8311.h>

Define the audio interface pins and sampling parameters


.. code-block:: c
    :linenos:
    :dedent:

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

Create the audio driver object and audio input buffer


.. code-block:: c
    :linenos:
    :dedent:

    Freenove_ES8311 audio;
    uint8_t audioBuf[AUDIO_BUF_BYTES];

Initialize the audio codec


.. code-block:: c
    :linenos:
    :dedent:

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

Disable the audio power amplifier


.. code-block:: c
    :linenos:
    :dedent:

    audio.setPA(false);

Read PCM audio data


.. code-block:: c
    :linenos:
    :dedent:

    size_t bytesRead = audio.read(audioBuf, AUDIO_BUF_BYTES);

Calculate the DC offset


.. code-block:: c
    :linenos:
    :dedent:

    int16_t *samples = (int16_t *)audioBuf;
    size_t sampleCount = bytesRead / 2;
    
    int32_t sum = 0;
    for (size_t i = 0; i < sampleCount; i++) {
      sum += samples[i];
    }
    int32_t mean = sum / (int32_t)sampleCount;

Calculate the current sound level


.. code-block:: c
    :linenos:
    :dedent:

    uint32_t absSum = 0;
    for (size_t i = 0; i < sampleCount; i++) {
      int32_t diff = (int32_t)samples[i] - mean;
      absSum += (diff >= 0) ? diff : -diff;
    }
    uint32_t soundLevel = absSum / sampleCount;

Upload
--------------------

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/2_PWM/2_PWM_02.png
    :align: center

After uploading the code, the Serial Monitor will display sound level values in real time. When you speak into the onboard microphone, the value will increase with your voice volume.


.. image:: ../_static/imgs/8_Microphone/8_Microphone_02.png
    :align: center
    :class: image-border


.. image:: ../_static/imgs/8_Microphone/8_Microphone_03.png
    :align: center
    :class: image-border

Project 8.2 MicPassthrough
**************************

Component List
====================


.. table::
    :align: center
    :class: table-line

    +----------+-----------+
    | Freenove | USB Cable |
    | ESP32-P4 | ×1        |
    | Board    |           |
    | (N16R32) | |img131|  |
    | ×1       |           |
    |          |           |
    | |img130| |           |
    +----------+-----------+

Component Knowledge
====================

Audio Feedback and Howling
--------------------------

Howling occurs when a microphone and speaker operate at the same time and the sound from the speaker is picked up by the microphone and repeatedly amplified, producing a continuous, piercing high-pitched noise. When the speaker is too close to the onboard microphone, or the volume or microphone sensitivity is set too high, the sound can become increasingly amplified through a feedback loop: the speaker plays the sound, the microphone picks it up, and the amplified sound is played again. During testing, the closer the speaker is to the microphone and the higher the output volume or microphone sensitivity, the more likely howling is to occur. To prevent this, keep the speaker as far away from the onboard microphone as possible, or point the speaker away from the microphone to reduce the amount of sound picked up directly by it.

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/1_LED/1_LED_06.png
    :align: center
    :class: image-border

Sketch
====================

Open the **Sketch_08.2_MicPassthrough** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_08.2_MicPassthrough.ino**.

Sketch_08.2_MicPassthrough
--------------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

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

Code Explanation
--------------------

Read audio data in real time


.. code-block:: c
    :linenos:
    :dedent:

    size_t bytesRead = audio.read(echoBuf, ECHO_BUF_BYTES);

Write the data to the I2S output channel to drive the speaker for real-time playback


.. code-block:: c
    :linenos:
    :dedent:

    size_t bytesWritten = audio.write(echoBuf, bytesRead);

Upload
--------------------

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/2_PWM/2_PWM_02.png
    :align: center

After the code has been uploaded successfully, speak into the onboard microphone. The speaker will play the captured sound in real time.


.. image:: ../_static/imgs/8_Microphone/8_Microphone_02.png
    :align: center
    :class: image-border

:combo:`red font-bolder:Note: If the speaker is too close to the onboard microphone, the sound from the speaker may be picked up by the microphone and repeatedly amplified, causing piercing audio feedback (howling). During testing, keep the speaker as far away from the microphone as possible and point it away from the microphone.`


.. |mic00| image:: ../_static/imgs/8_Microphone/8_Microphone_00.png
   :width: 20%
.. |mic01| image:: ../_static/imgs/8_Microphone/8_Microphone_01.png
   :width: 20%
.. |img122| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img123| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
.. |img130| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img131| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
