####################
Chapter 1 LED
####################

This chapter is the starting point for building and exploring the Freenove ESP32-P4 Board. We will begin with the simplest Blink project.

Project 1.1 Onboard LED Blinking
********************************

Component List
====================


.. table::
    :align: center
    :class: table-line

    +----------+-----------+
    | Freenove | USB Cable |
    | ESP32-P4 | ×1        |
    | Board    |           |
    | (N16R32) | |img32|   |
    | ×1       |           |
    |          |           |
    | |img31|  |           |
    +----------+-----------+

Related Knowledge
====================

General-Purpose Input/Output (GPIO)
-----------------------------------

General-Purpose Input/Output (GPIO) pins are the basic interfaces through which a microcontroller (MCU) physically interacts with external hardware devices. Developers can configure each GPIO pin's operating mode independently by writing programs:


* Output Mode: The microcontroller actively outputs electrical signals to an external circuit to drive devices such as LEDs and buzzers.

* Input Mode: The microcontroller detects and reads the electrical signal states received from an external circuit through the pins.

Digital Signals and Logic Levels
--------------------------------

In digital circuits, GPIO pins output discrete digital signals with only two defined voltage states, known as logic levels:


* High Level: Corresponds to binary logic 1. On the Freenove ESP32-P4 Board, the standard GPIO output high level is 3.3 V.

* Low Level: Corresponds to binary logic 0, with a reference voltage of 0 V.

By switching the output of a specified GPIO pin between high and low levels in a program, you can control whether the circuit conducts or stops conducting, thereby changing the operating state of external devices.


.. image:: ../_static/imgs/1_LED/1_LED_02.png
    :align: center
    :class: image-border

Light-Emitting Diode (LED)
--------------------------

A light-emitting diode (LED) is a semiconductor light-emitting device that allows current to flow in only one direction. It has distinct positive and negative terminals and must be connected with the correct polarity to emit light properly. When the voltage at the positive terminal is higher than that at the negative terminal, and the voltage difference reaches the LED's forward voltage (typically about 1.8–3.3 V, depending on the LED's color), the LED conducts and emits light. If the polarity is reversed, the LED is reverse-biased and remains off.

Current-Limiting Resistor
-------------------------

A resistor is a basic non-polarized electronic component used to limit the current in a circuit. An LED has very low internal resistance when conducting. If connected directly to a power supply or GPIO pin, excessive forward current may flow through the circuit, easily damaging the LED due to overcurrent and potentially exceeding the microcontroller pin's rated output current, which could damage the main chip. Therefore, when driving an LED, a resistor with an appropriate resistance value must be connected in series with it. Resistors are non-polarized components, so they can be connected in either direction.


.. image:: ../_static/imgs/1_LED/1_LED_03.png
    :align: center
    :class: image-border

Schematic
====================

The Freenove ESP32-P4 Board has an LED and its associated circuit integrated into the PCB, so no external wiring is required for direct control. According to the schematic, the onboard LED lights up when GPIO27 on the Freenove ESP32-P4 Board outputs a high level. Conversely, the LED turns off when the pin outputs a low level. Therefore, we can make the onboard LED blink by repeatedly switching GPIO27 between high and low levels at fixed time intervals.


.. list-table::
    :align: center
    :class: table-line

    * - |img35|
      - |img36|

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/1_LED/1_LED_06.png
    :align: center
    :class: image-border

Sketch
====================

Open the **Sketch_01.1_Blink** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_01.1_Blink.ino**.

Sketch_01.1_Blink
--------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

    #define LED_BUILTIN 27
    
    // the setup function runs once when you press reset or power the board
    void setup() {
      // initialize digital pin LED_BUILTIN as an output.
      pinMode(LED_BUILTIN, OUTPUT);
    }
    
    // the loop function runs over and over again forever
    void loop() {
      digitalWrite(LED_BUILTIN, HIGH);   // turn the LED on (HIGH is the voltage level)
      delay(1000);                       // wait for a second
      digitalWrite(LED_BUILTIN, LOW);    // turn the LED off by making the voltage LOW
      delay(1000);                       // wait for a second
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

Toggle the LED pin's output level every second


.. code-block:: c
    :linenos:
    :dedent:

    digitalWrite(LED_BUILTIN, HIGH);   // turn the LED on (HIGH is the voltage level)
    delay(1000);                       // wait for a second
    digitalWrite(LED_BUILTIN, LOW);    // turn the LED off by making the voltage LOW
    delay(1000);                       // wait for a second

Upload
--------------------

**Step 1:** Select the Correct Board

Click **Tools → Board → esp32 → ESP32P4 Dev Module**.


.. image:: ../_static/imgs/1_LED/1_LED_07.png
    :align: center

**Step 2:** Select the Correct Port

**Tools → Port → COMx (where x is a numeric ID that may vary across computers).**

:combo:`red font-bolder:Note: COM1 is typically NOT the port of the Freenove ESP32-P4 Board.`


.. image:: ../_static/imgs/1_LED/1_LED_08.png
    :align: center

**Step 3:** Upload the Code to the Freenove ESP32-P4 Board

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/1_LED/1_LED_09.png
    :align: center

Step 4: Observe the Freenove ESP32-P4 Board's onboard LED blinking at one-second intervals.


.. image:: ../_static/imgs/1_LED/1_LED_10.png
    :align: center
    :class: image-border


.. |img31| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img32| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
.. |img35| image:: ../_static/imgs/1_LED/1_LED_04.png
.. |img36| image:: ../_static/imgs/1_LED/1_LED_05.png
