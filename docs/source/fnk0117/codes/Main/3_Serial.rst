####################
Chapter 3 Serial
####################

Project 3.1 Print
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
    | (N16R32) | |img50|   |
    | ×1       |           |
    |          |           |
    | |img49|  |           |
    +----------+-----------+

Related Knowledge
====================

Serial and Parallel Communication
---------------------------------

Serial communication uses one data line to transfer data one bit at a time, while parallel communication transmits data simultaneously over multiple lines. Serial communication requires only a few wires to exchange information between systems, making it especially suitable for communication between computers and peripherals over long distances. Parallel communication is faster, but it requires more wires and costs more, making it unsuitable for long-distance communication.

Parallel Communication                               Serial Communication


.. image:: ../_static/imgs/3_Serial/3_Serial_00.png
    :align: center
    :class: image-border

Serial Communication
--------------------

Serial communication generally refers to Universal Asynchronous Receiver/Transmitter (UART), which is commonly used for communication in electronic circuits. It uses two communication lines: one for sending data (TX) and the other for receiving data (RX). The serial communication connections between two devices are shown below:

Device 1                          Device 2


.. image:: ../_static/imgs/3_Serial/3_Serial_01.png
    :align: center
    :class: image-border

Before serial communication begins, both devices must use the same baud rate. Otherwise, communication between them will not work properly. Commonly used baud rates include 9600 and 115200.

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/1_LED/1_LED_06.png
    :align: center
    :class: image-border

Sketch
====================

Open the **Sketch_03.1_Print** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_03.1_Print.ino**.

Sketch_03.1_Print
--------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

    // the setup function runs once when you press reset or power the board
    void setup() {
      Serial.begin(115200);                  // initialize serial communication at 115200 bps
      while (!Serial);
      Serial.println("Freenove ESP32-P4 Board initialization completed!");
    }
    
    // the loop function runs over and over again forever
    void loop() {
      Serial.println("Freenove Print Test"); // print text with a new line
      delay(1500);
    }

Code Explanation
--------------------

Set the serial baud rate to 115200


.. code-block:: c
    :linenos:
    :dedent:

    Serial.begin(115200);

Print a test message to the serial port every 1.5 seconds, followed by a newline


.. code-block:: c
    :linenos:
    :dedent:

    Serial.println("Freenove Print Test"); // print text with a new line
    delay(1500);

Upload
--------------------

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/2_PWM/2_PWM_02.png
    :align: center

Open the Serial Monitor


.. image:: ../_static/imgs/3_Serial/3_Serial_02.png
    :align: center

Set the baud rate to 115200


.. image:: ../_static/imgs/3_Serial/3_Serial_03.png
    :align: center

After the code has been uploaded successfully, the serial monitor will display a test message every 1.5 seconds.


.. image:: ../_static/imgs/3_Serial/3_Serial_04.png
    :align: center
    :class: image-border

Project 3.2 Receive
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
    | (N16R32) | |img59|   |
    | ×1       |           |
    |          |           |
    | |img58|  |           |
    +----------+-----------+

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/1_LED/1_LED_06.png
    :align: center
    :class: image-border

Sketch
====================

Open the **Sketch_03.2_Receive** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_03.2_Receive.ino**.

Sketch_03.2_Receive
--------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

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

Code Explanation
--------------------

Define a string variable and a flag to indicate whether reception is complete


.. code-block:: c
    :linenos:
    :dedent:

    String inputString = "";      //a String to hold incoming data
    bool stringComplete = false;  // whether the string is complete

Set the baud rate to 115200 and print serial initialization messages


.. code-block:: c
    :linenos:
    :dedent:

    Serial.begin(115200);
    Serial.println(String("\nESP32 initialization completed!\n")
                  + String("Please input some characters,\n")
                  + String("select \"Newline\" below and click send button. \n"));

Read data from the serial buffer and set the flag when a newline character is detected


.. code-block:: c
    :linenos:
    :dedent:

    if (Serial.available()) {         // judge whether data has been received
      char inChar = Serial.read();    // read one character
       inputString += inChar;
      if (inChar == '\n') {
        stringComplete = true;
      }
    }

Print the complete string when reception is finished, then clear the buffer and reset the flag


.. code-block:: c
    :linenos:
    :dedent:

    if (stringComplete) {
      Serial.printf("InputString: %s", inputString.c_str());
      inputString = "";
      stringComplete = false;
    }

Upload
--------------------

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/2_PWM/2_PWM_02.png
    :align: center

After the code has been uploaded successfully, enter some text in the text box and press Enter. The text will then be displayed in the Serial Monitor.


.. image:: ../_static/imgs/3_Serial/3_Serial_05.png
    :align: center


.. |img49| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img50| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
.. |img58| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img59| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
