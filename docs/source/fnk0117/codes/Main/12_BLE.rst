####################
Chapter 12 BLE
####################

Project 12.1 BLE Data
*********************

Component List
====================


.. table::
    :align: center
    :class: table-line

    +----------+-----------+
    | Freenove | USB Cable |
    | ESP32-P4 | ×1        |
    | Board    |           |
    | (N16R32) | |img191|  |
    | ×1       |           |
    |          |           |
    | |img190| |           |
    +----------+-----------+

Component Knowledge
====================

BLE (Bluetooth Low Energy)
--------------------------

Bluetooth Low Energy (BLE) is a feature introduced in the Bluetooth 4.0 specification. It is specifically designed for low-power devices and is suitable for applications involving the intermittent transmission of small amounts of data.

The BLE architecture follows a client-server model and consists of the following key components:

**GATT (Generic Attribute Profile):** The foundational protocol for BLE communication. It defines a hierarchical data structure consisting of services and characteristics.

**Service:** A collection of data related to a specific function or feature. A service contains one or more characteristics.

**Characteristic:** A specific data item within a service, consisting of a value and descriptors.

**UUID:** A 128-bit universally unique identifier used to distinguish services and characteristics.

A BLE device can function as either a Peripheral (providing services) or a Central (connecting to peripherals). In this project, we will learn how to configure the Freenove ESP32-P4 Board as a Peripheral to provide a BLE UART service.

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/1_LED/1_LED_06.png
    :align: center
    :class: image-border

Sketch
====================

Open the **Sketch_12.1_BLE_Data** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_12.1_BLE_Data.ino**.

Sketch_12.1_BLE_Data
--------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

    #include <BLE.h>
    
    #define BLE_DEVICE_NAME  "Freenove ESP32-P4 Board"
    
    BLEStream bleSerial;
    
    void setup() {
      Serial.begin(115200);
      while (!Serial);
    
      // Register BLE connection and disconnection callbacks
      bleSerial.onConnect([](const BLEConnInfo &connInfo) {
        Serial.printf("BLE connected: %s\n", connInfo.getAddress().toString().c_str());
      });
      bleSerial.onDisconnect([](const BLEConnInfo &connInfo, uint8_t reason) {
        Serial.printf("BLE disconnected (reason: 0x%02X), waiting for reconnection...\n", reason);
      });
    
      // Start BLE UART service and advertising
      BTStatus status = bleSerial.begin(BLE_DEVICE_NAME);
      if (!status) {
        Serial.printf("BLE start failed! (%s)\n", status.toString());
        while (true) {
          delay(1000);
        }
      }
    
      Serial.printf("BLE ready! Device name: %s\n", BLE.getDeviceName().c_str());
    }
    
    void loop() {
      // 1. Client -> Serial Monitor
      if (bleSerial.available()) {
        int lastChar = -1;
        while (bleSerial.available()) {
          int c = bleSerial.read();
          if (c >= 0) {
            Serial.write((uint8_t)c);
            lastChar = c;
          }
        }
        if (lastChar != '\n') {
          Serial.println();
        }
      }
    
      // 2. Serial Monitor -> Client
      if (Serial.available()) {
        uint8_t buf[128];
        int len = Serial.available();
        if (len > (int)sizeof(buf)) {
          len = sizeof(buf);
        }
        size_t bytesRead = Serial.readBytes((char *)buf, len);
        if (bytesRead > 0) {
          bleSerial.write(buf, bytesRead);
        }
      }
    
      delay(10);
    }

Code Explanation
--------------------

Include the header file


.. code-block:: c
    :linenos:
    :dedent:

    #include <BLE.h>

Define the Bluetooth device name


.. code-block:: c
    :linenos:
    :dedent:

    #define BLE_DEVICE_NAME  "Freenove ESP32-P4"

Register callbacks for BLE connection and disconnection events, and print the corresponding status messages to the Serial Monitor


.. code-block:: c
    :linenos:
    :dedent:

    bleSerial.onConnect([](const BLEConnInfo &connInfo) {
      Serial.printf("BLE connected: %s\n", connInfo.getAddress().toString().c_str());
    });
    bleSerial.onDisconnect([](const BLEConnInfo &connInfo, uint8_t reason) {
      Serial.printf("BLE disconnected (reason: 0x%02X), waiting for reconnection...\n", reason);
    });

Start the BLE UART service and begin advertising


.. code-block:: c
    :linenos:
    :dedent:

    BTStatus status = bleSerial.begin(BLE_DEVICE_NAME);

Read data sent by the client over BLE and forward it to the Serial Monitor


.. code-block:: c
    :linenos:
    :dedent:

    if (bleSerial.available()) {
      int lastChar = -1;
      while (bleSerial.available()) {
        int c = bleSerial.read();
        if (c >= 0) {
          Serial.write((uint8_t)c);
         lastChar = c;
        }
      }
      if (lastChar != '\n') {
        Serial.println();
      }
    }

Read data entered in the Serial Monitor and send it to the client over BLE


.. code-block:: c
    :linenos:
    :dedent:

    if (Serial.available()) {
      uint8_t buf[128];
      int len = Serial.available();
      if (len > (int)sizeof(buf)) {
        len = sizeof(buf);
      }
      size_t bytesRead = Serial.readBytes((char *)buf, len);
      if (bytesRead > 0) {
        bleSerial.write(buf, bytesRead);
      }
    }

LightBlue
--------------------

If you do not have this app installed on your phone, you can download it from the following link:

https://apps.apple.com/us/app/lightblue/id557428110


.. image:: ../_static/imgs/12_BLE/12_BLE_00.png
    :align: center
    :class: image-border

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/12_BLE/12_BLE_01.png
    :align: center

Turn on Bluetooth on your phone and open the LightBlue app.


.. image:: ../_static/imgs/12_BLE/12_BLE_02.png
    :align: center
    :class: image-border

On the Scan page, swipe down to refresh the list of Bluetooth devices found by your phone. Click the Connect button for Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/12_BLE/12_BLE_03.png
    :align: center
    :class: image-border

Receiving Data
^^^^^^^^^^^^^^^^^^^^

Click Notify.


.. image:: ../_static/imgs/12_BLE/12_BLE_04.png
    :align: center
    :class: image-border

Click the top-right corner to change the string type.


.. image:: ../_static/imgs/12_BLE/12_BLE_05.png
    :align: center
    :class: image-border

Select UTF-8 String and click Save.


.. image:: ../_static/imgs/12_BLE/12_BLE_06.png
    :align: center
    :class: image-border

Click Subscribe.


.. image:: ../_static/imgs/12_BLE/12_BLE_07.png
    :align: center
    :class: image-border

Send data from the Serial Monitor.


.. image:: ../_static/imgs/12_BLE/12_BLE_08.png
    :align: center

The data will then be received in the LightBlue app.


.. image:: ../_static/imgs/12_BLE/12_BLE_09.png
    :align: center
    :class: image-border

Sending Data
^^^^^^^^^^^^^^^^^^^^

Click Write.


.. image:: ../_static/imgs/12_BLE/12_BLE_10.png
    :align: center
    :class: image-border

Click the top-right corner to change the string type.


.. image:: ../_static/imgs/12_BLE/12_BLE_11.png
    :align: center
    :class: image-border

Select UTF-8 String and click Save.


.. image:: ../_static/imgs/12_BLE/12_BLE_12.png
    :align: center
    :class: image-border

Click Write new value.


.. image:: ../_static/imgs/12_BLE/12_BLE_13.png
    :align: center
    :class: image-border

Enter the message you want to send.


.. image:: ../_static/imgs/12_BLE/12_BLE_14.png
    :align: center
    :class: image-border

**Set the baud rate to 115200** in the Serial Monitor. The received data will then be displayed there.


.. image:: ../_static/imgs/12_BLE/12_BLE_15.png
    :align: center

Project 12.2 BLE LED Control
****************************

Component List
====================


.. table::
    :align: center
    :class: table-line

    +----------+-----------+
    | Freenove | USB Cable |
    | ESP32-P4 | ×1        |
    | Board    |           |
    | (N16R32) | |img210|  |
    | ×1       |           |
    |          |           |
    | |img209| |           |
    +----------+-----------+

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/1_LED/1_LED_06.png
    :align: center
    :class: image-border

Sketch
====================

Open the **Sketch_12.2_BLE_Led_Control** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_12.2_BLE_Led_Control.ino**.

Sketch_12.2_BLE_Led_Control
---------------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

    #include <BLE.h>
    
    #define PIN_LED          27
    #define BLE_DEVICE_NAME  "Freenove ESP32-P4 Board"
    
    BLEStream bleSerial;
    
    void setup() {
      Serial.begin(115200);
    
      // Initialize LED pin and turn it off initially
      pinMode(PIN_LED, OUTPUT);
      digitalWrite(PIN_LED, LOW);
    
      // Register BLE connection and disconnection callbacks
      bleSerial.onConnect([](const BLEConnInfo &connInfo) {
        Serial.printf("BLE connected: %s\n", connInfo.getAddress().toString().c_str());
      });
      bleSerial.onDisconnect([](const BLEConnInfo &connInfo, uint8_t reason) {
        Serial.printf("BLE disconnected (reason: 0x%02X), waiting for reconnection...\n", reason);
      });
    
      // Start BLE UART service and advertising
      BTStatus status = bleSerial.begin(BLE_DEVICE_NAME);
      if (!status) {
        Serial.printf("BLE start failed! (%s)\n", status.toString());
        while (true) {
          delay(1000);
        }
      }
    
      Serial.printf("BLE ready! Device name: %s\n", BLE.getDeviceName().c_str());
      Serial.println("Send \"LED_ON\" or \"LED_OFF\" from your BLE client.");
    }
    
    void loop() {
      // Check if any BLE command has arrived
      if (bleSerial.available()) {
        delay(10);  // Wait briefly for the complete message to arrive
        String cmd = "";
        while (bleSerial.available()) {
          int c = bleSerial.read();
          if (c >= 0) {
            cmd += (char)c;
          }
        }
        cmd.trim();  // Remove leading/trailing spaces, '\r', and '\n'
    
        if (cmd.length() > 0) {
          Serial.printf("Received command: %s\n", cmd.c_str());
    
          if (cmd == "LED_ON") {
            digitalWrite(PIN_LED, HIGH);
            bleSerial.println("LED is ON");
          } else if (cmd == "LED_OFF") {
            digitalWrite(PIN_LED, LOW);
            bleSerial.println("LED is OFF");
          } else {
            bleSerial.println("Invalid command! Use LED_ON or LED_OFF.");
          }
        }
      }
    
      delay(10);
    }

Code Explanation
--------------------

Include the header file


.. code-block:: c
    :linenos:
    :dedent:

    #include <BLE.h>

Define the LED pin and Bluetooth device name


.. code-block:: c
    :linenos:
    :dedent:

    #define PIN_LED          27
    #define BLE_DEVICE_NAME  "Freenove ESP32-P4 Board"

Read the string sent by the BLE client


.. code-block:: c
    :linenos:
    :dedent:

    if (bleSerial.available()) {
      delay(10);  // Wait briefly for the complete message to arrive
      String cmd = "";
      while (bleSerial.available()) {
        int c = bleSerial.read();
        if (c >= 0) {
          cmd += (char)c;
        }
      }
      cmd.trim();  // Remove leading/trailing spaces, '\r', and '\n'

Check the string content and control the LED accordingly


.. code-block:: c
    :linenos:
    :dedent:

    if (cmd.length() > 0) {
        Serial.printf("Received command: %s\n", cmd.c_str());
    
        if (cmd == "LED_ON") {
          digitalWrite(PIN_LED, HIGH);
          bleSerial.println("LED is ON");
        } else if (cmd == "LED_OFF") {
          digitalWrite(PIN_LED, LOW);
          bleSerial.println("LED is OFF");
        } else {
          bleSerial.println("Invalid command! Use LED_ON or LED_OFF.");
        }
      }
    }
    
    delay(10);

Upload
--------------------

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/2_PWM/2_PWM_02.png
    :align: center

After the code has been uploaded successfully, connect to the board via Bluetooth. Send LED_ON to turn on the onboard LED, or send LED_OFF to turn it off.


.. image:: ../_static/imgs/12_BLE/12_BLE_16.png
    :align: center


.. image:: ../_static/imgs/12_BLE/12_BLE_17.png
    :align: center
    :class: image-border


.. |img190| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img191| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
.. |img209| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img210| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
