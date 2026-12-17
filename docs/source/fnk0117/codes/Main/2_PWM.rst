####################
Chapter 2 PWM
####################

In this chapter, you will learn how to use PWM to control LED brightness.

Project 2.1 Breathing Light
***************************

Component List
====================


.. table::
    :align: center
    :class: table-line

    +----------+-----------+
    | Freenove | USB Cable |
    | ESP32-P4 | ×1        |
    | Board    |           |
    | (N16R32) | |img43|   |
    | ×1       |           |
    |          |           |
    | |img42|  |           |
    +----------+-----------+

Related Knowledge
====================

Analog & Digital
--------------------

An analog signal is a continuous signal in both time and value. In contrast, a digital signal, or discrete-time signal, is a time series consisting of a sequence of quantities. Most signals in everyday life are analog signals. A familiar example is how the temperature changes continuously throughout the day. It cannot suddenly change instantaneously from 0°C to 10°C. However, digital signals can change value instantaneously. This change is expressed using the numbers 1 and 0, which form the basis of binary code. Their differences can be seen more clearly in the graphs below.


.. image:: ../_static/imgs/2_PWM/2_PWM_00.png
    :align: center
    :class: image-border

In practical applications, we often use binary signals consisting of a series of 0s and 1s. Since a binary signal has only two possible values (0 or 1), it offers high stability and reliability. Both analog and digital signals can also be converted into each other.

PWM
--------------------

PWM (Pulse-Width Modulation) is a very effective method of using digital signals to control analog circuits. Common processors cannot directly output analog signals. PWM technology makes it convenient to achieve this conversion (the conversion of digital signals to analog signals).

PWM technology uses digital pins to generate square waves at certain frequencies, with high and low levels alternating over time. The total time for each cycle of high and low levels is generally fixed, which is called the period (Note: the reciprocal of the period is the frequency). The duration of the high-level output is generally called the "pulse width", and the duty cycle is the percentage of the pulse width (PW) relative to the total period (T) of the waveform.

The longer the high-level output lasts, the higher the duty cycle and the higher the corresponding voltage in the analog signal. The following figures show how the analog signal voltage varies from 0 V to 5 V (with a high level of 5 V) as the duty cycle changes from 0% to 100%.


.. image:: ../_static/imgs/2_PWM/2_PWM_01.png
    :align: center
    :class: image-border

The higher the PWM duty cycle, the greater the output power. With this relationship in mind, we can use PWM to control the brightness of an LED, the speed of a DC motor, and more.

As shown above, PWM is not a true analog signal. Instead, its effective voltage corresponds to the equivalent analog voltage. Therefore, we can control the output power of LEDs and other output devices to achieve different effects.

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/1_LED/1_LED_06.png
    :align: center
    :class: image-border

Sketch
====================

Open the **Sketch_02.1_Breathing_Light** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_02.1_Breathing_Light.ino**.

Sketch_02.1_Breathing_Light
---------------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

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

Code Explanation
--------------------

Define the LED pin


.. code-block:: c
    :linenos:
    :dedent:

    #define LED_BUILTIN  27

Configure the LED pin as an output


.. code-block:: c
    :linenos:
    :dedent:

    void setup() {
      // initialize digital pin LED_BUILTIN as an output.
      pinMode(LED_BUILTIN, OUTPUT);
    }

Gradually increase the PWM duty cycle from 0 to 255 (with a 5 ms delay at each step) to brighten the LED, then keep it at this brightness for 100 ms


.. code-block:: c
    :linenos:
    :dedent:

    for (int brightness = 0; brightness <= 255; brightness++) {
      analogWrite(PIN_LED, brightness);
      delay(5);
    }
    delay(100);

Gradually decrease the PWM duty cycle from 255 to 0 (with a 5 ms delay at each step) to dim the LED, then keep it off for 100 ms


.. code-block:: c
    :linenos:
    :dedent:

    for (int brightness = 0; brightness <= 255; brightness++) {
      analogWrite(PIN_LED, brightness);
      delay(5);
    }
    delay(100);

Upload
--------------------

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/2_PWM/2_PWM_02.png
    :align: center

After the code has been uploaded successfully, the onboard LED will gradually brighten and dim in a repeating breathing effect.


.. image:: ../_static/imgs/2_PWM/2_PWM_03.png
    :align: center


.. |img42| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img43| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
