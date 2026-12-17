####################
Chapter 5 RGB
####################

Project 5.1 RGB
********************

Component List
====================


.. table::
    :align: center
    :class: table-line

    +----------+-----------+
    | Freenove | USB Cable |
    | ESP32-P4 | ×1        |
    | Board    |           |
    | (N16R32) | |img71|   |
    | ×1       |           |
    |          |           |
    | |img70|  |           |
    +----------+-----------+

Related Knowledge
====================

Red, green, and blue are called the three primary colors. By combining these three primary colors at different brightness levels, we can produce almost all visible colors.

.. image:: ../_static/imgs/5_RGB/5_RGB_00.png
    :align: center

.. rst-class:: center

**RGB**

The onboard RGB LED can emit the three primary colors: red, green, and blue. It supports 256-level brightness adjustment for each color, which means it can produce 2\ :sup:`24` = 16,777,216 different colors.

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/1_LED/1_LED_06.png
    :align: center
    :class: image-border

Sketch
====================

Open the **Sketch_05.1_RGB** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_05.1_RGB.ino**.

Sketch_05.1_RGB
--------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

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

Code Explanation
--------------------

Define the RGB LED pin and brightness


.. code-block:: c
    :linenos:
    :dedent:

    String inputString = "";      //a String to hold incoming data
    bool stringComplete = false;  // whether the string is complete

Change the RGB LED color every second


.. code-block:: c
    :linenos:
    :dedent:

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

Upload
--------------------

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/2_PWM/2_PWM_02.png
    :align: center

After uploading the code, the onboard RGB LED will cycle through red, green, blue, yellow, cyan, purple, and white, with each color displayed for one second, followed by a one-second pause before repeating.


.. image:: ../_static/imgs/5_RGB/5_RGB_01.png
    :align: center


.. |img70| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img71| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
