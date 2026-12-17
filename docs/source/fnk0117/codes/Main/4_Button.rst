####################
Chapter 4 Button
####################

Project 4.1 Button LED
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
    | (N16R32) | |img64|   |
    | ×1       |           |
    |          |           |
    | |img63|  |           |
    +----------+-----------+

Related Knowledge
====================

Button
--------------------

In embedded systems, buttons are one of the most common human-machine input devices.

**Usage of the Boot Button on the Freenove ESP32-P4 Board:**

**Manual Entry into Download Mode:**

Press and hold the Boot button, then power on or reset the board to enter download mode.

In this mode, users can upload programs to the board via the serial port.

**Use as a Regular Input Button:**

If the Boot button is not held down while powering on or resetting the board, the board enters normal operation mode.

Once in operation mode, the Boot button can function as GPIO35, typically configured as a standard input button for user interaction.


.. image:: ../_static/imgs/4_Button/4_Button_00.png
    :align: center
    :class: image-border

Pull-up Resistor
--------------------

**The primary function of a pull-up resistor** is to ensure that the button maintains a **stable high-level state** when not pressed, preventing false triggering caused by floating pins or signal noise. The pull-up resistor is connected between the GPIO pin and VCC.


.. image:: ../_static/imgs/4_Button/4_Button_01.png
    :align: center
    :class: image-border

When the button is not pressed, VCC is connected to GPIO35 through the resistor, resulting in a high-level signal at this pin.

When the button is pressed, GPIO35 is connected to GND, resulting in a low-level signal.

Therefore, by reading the state of GPIO35, we can determine whether the button is pressed.

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/1_LED/1_LED_06.png
    :align: center
    :class: image-border

Sketch
====================

Open the **Sketch_04.1_Button_Led** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_04.1_Button_Led.ino**.

Sketch_04.1_Button_Led
----------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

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

Code Explanation
--------------------

Define the LED pin and button pin


.. code-block:: c
    :linenos:
    :dedent:

    #define PIN_LED     27
    #define PIN_BUTTON  35

Define the LED state variable


.. code-block:: c
    :linenos:
    :dedent:

    bool ledState = false;

Debounce the button


.. code-block:: c
    :linenos:
    :dedent:

    if (digitalRead(PIN_BUTTON) == LOW) {             // detect button press
      delay(20);
      if (digitalRead(PIN_BUTTON) == LOW) {           // confirm button is still pressed

Toggle the LED state and update the pin output, then wait for the button to be released and complete release debouncing


.. code-block:: c
    :linenos:
    :dedent:

    ledState = !ledState;                         // toggle LED state
    digitalWrite(PIN_LED, ledState ? HIGH : LOW); // update LED output
    while (digitalRead(PIN_BUTTON) == LOW);       // wait until button is released
    delay(20);

Upload
--------------------

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/2_PWM/2_PWM_02.png
    :align: center

After the code has been uploaded successfully, the onboard LED will be off by default. Each time the button is pressed, the LED will toggle between on and off.


.. image:: ../_static/imgs/4_Button/4_Button_02.png
    :align: center


.. |img63| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img64| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
