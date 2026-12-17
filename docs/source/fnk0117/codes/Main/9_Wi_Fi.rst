####################
Chapter 9 Wi-Fi
####################

Project 9.1 Station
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
    | (N16R32) | |img136|  |
    | ×1       |           |
    |          |           |
    | |img135| |           |
    +----------+-----------+

Component Knowledge
====================

Wi-Fi
--------------------

Wi-Fi is a wireless LAN (WLAN) technology compliant with the IEEE 802.11 standard, enabling devices to transmit data or connect to the internet via radio waves within short-range coverage (typically up to tens of meters). In embedded systems, Wi-Fi modules provide wireless communication capabilities, allowing devices to connect to routers, access cloud services, or interact with other devices.

Its core features include:


* Wireless connectivity (eliminating the need for physical cabling)

* Moderate to high-speed data transfer (depending on protocol versions such as 802.11n/ac)

* Secure communication (ensured by encryption protocols like WPA2/WPA3)

In embedded development, Wi-Fi is one of the key technologies for enabling IoT (Internet of Things) device connectivity.

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/1_LED/1_LED_06.png
    :align: center
    :class: image-border

Sketch
====================

Open the **Sketch_09.1_WiFi_Station** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_09.1_WiFi_Station.ino**.

Sketch_09.1_WiFi_Station
------------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

    #include <WiFi.h>
    
    const char *ssid     = "******";
    const char *password = "******";
    
    void setup() {
      Serial.begin(115200);
      while (!Serial);
    
      // Set Wi-Fi to Station (STA) mode and start connecting
      WiFi.mode(WIFI_STA);
      WiFi.begin(ssid, password);
    
      Serial.printf("Connecting to %s", ssid);
      unsigned long startTime = millis();
      while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
        if (millis() - startTime > 20000) {
          Serial.println("\nConnection timeout! Check SSID, password, or ensure 2.4 GHz Wi-Fi.");
          return;
        }
      }
    
      // Print the assigned local IP address
      Serial.println("\nWiFi connected!");
      Serial.print("IP Address: ");
      Serial.println(WiFi.localIP());
    }
    
    void loop() {
    
    }

Code Explanation
--------------------

Include the header file


.. code-block:: c
    :linenos:
    :dedent:

    #include <WiFi.h>

Define the Wi-Fi network name and password


.. code-block:: c
    :linenos:
    :dedent:

    const char *ssid     = "******";
    const char *password = "******";

Set the Wi-Fi mode to Station and initiate a connection


.. code-block:: c
    :linenos:
    :dedent:

    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);

Wait for the Wi-Fi connection to succeed. If the connection is not established within 20 seconds, print a timeout message and exit.


.. code-block:: c
    :linenos:
    :dedent:

    unsigned long startTime = millis();
    while (WiFi.status() != WL_CONNECTED) {
      delay(500);
      Serial.print(".");
      if (millis() - startTime > 20000) {
        Serial.println("\nConnection timeout! Check SSID, password, or ensure 2.4 GHz Wi-Fi.");
        return;
      }
    }

Upload
--------------------

Before uploading the code, change ssid and password in the code to your actual Wi-Fi network name and password. :combo:`red font-bolder:Note: The target Wi-Fi network must use the 2.4 GHz band; otherwise, the board will not be able to connect.`


.. image:: ../_static/imgs/9_Wi_Fi/9_Wi_Fi_00.png
    :align: center
    :class: image-border

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/2_PWM/2_PWM_02.png
    :align: center

After the code has been uploaded successfully, the Serial Monitor will display the Wi-Fi connection status. Once connected, it will display the local IP address assigned to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/9_Wi_Fi/9_Wi_Fi_01.png
    :align: center
    :class: image-border

Project 9.2 Wi-Fi AP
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
    | (N16R32) | |img142|  |
    | ×1       |           |
    |          |           |
    | |img141| |           |
    +----------+-----------+

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/1_LED/1_LED_06.png
    :align: center
    :class: image-border

Sketch
====================

Open the **Sketch_09.2_WiFi_AP** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_09.2_WiFi_AP.ino**.

Sketch_09.2_WiFi_AP
--------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

    #include <WiFi.h>
    #include <WebServer.h>
    
    const char *ap_ssid     = "Freenove ESP32-P4 Board";
    const char *ap_password = "";
    
    WebServer server(80);  // Create an HTTP web server on port 80
    
    // Handle HTTP requests to the root path "/"
    void handleRoot() {
      const char *html =
        "<!DOCTYPE html>"
        "<html>"
        "<head>"
        "<meta charset='UTF-8'>"
        "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
        "<title>ESP32-P4 AP</title>"
        "</head>"
        "<body style='text-align:center; margin-top:60px; font-family:Arial,sans-serif;'>"
        "<h1>Wi-Fi Text</h1>"
        "</body>"
        "</html>";
      server.send(200, "text/html", html);
    }
    
    void setup() {
      Serial.begin(115200);
    
      // Set Wi-Fi to Access Point mode and start the hotspot
      WiFi.mode(WIFI_AP);
      if (!WiFi.softAP(ap_ssid, ap_password)) {
        Serial.println("SoftAP start failed!");
        while (true) {
          delay(1000);
        }
      }
    
      // Register route handler and start the web server
      server.on("/", handleRoot);
      server.begin();
    
      Serial.println("Wi-Fi AP started!");
      Serial.printf("AP SSID: %s\n", ap_ssid);
      Serial.print("AP IP  : ");
      Serial.println(WiFi.softAPIP());
    }
    
    void loop() {
      server.handleClient();  // Listen for and handle incoming client requests
    }

Code Explanation
--------------------

Include the header files


.. code-block:: c
    :linenos:
    :dedent:

    #include <WiFi.h>
    #include <WebServer.h>

Set the Wi-Fi hotspot name and password


.. code-block:: c
    :linenos:
    :dedent:

    const char *ap_ssid     = "Freenove ESP32-P4 Board";
    const char *ap_password = "";

Create the HTML page


.. code-block:: c
    :linenos:
    :dedent:

    void handleRoot() {
      const char *html =
        "<!DOCTYPE html>"
        "<html>"
        "<head>"
        "<meta charset='UTF-8'>"
        "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
        "<title>ESP32-P4 AP</title>"
        "</head>"
        "<body style='text-align:center; margin-top:60px; font-family:Arial,sans-serif;'>"
        "<h1>Wi-Fi Text</h1>"
        "</body>"
        "</html>";
      server.send(200, "text/html", html);
    }

Configure Wi-Fi in AP mode and start the hotspot


.. code-block:: c
    :linenos:
    :dedent:

    WiFi.mode(WIFI_AP);
    if (!WiFi.softAP(ap_ssid, ap_password)) {
      Serial.println("SoftAP start failed!");
      while (true) {
        delay(1000);
      }
    }

Continuously listen for and respond to clients' web requests in the main loop


.. code-block:: c
    :linenos:
    :dedent:

    server.handleClient();

Upload
--------------------

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/2_PWM/2_PWM_02.png
    :align: center

After the code has been uploaded successfully, connect your device to the Freenove ESP32-P4 Board Wi-Fi network and open 192.168.4.1 in a web browser.


.. image:: ../_static/imgs/9_Wi_Fi/9_Wi_Fi_02.png
    :align: center

Project 9.3 AP + Station Mode
*****************************

Component List
====================


.. table::
    :align: center
    :class: table-line

    +----------+-----------+
    | Freenove | USB Cable |
    | ESP32-P4 | ×1        |
    | Board    |           |
    | (N16R32) | |img147|  |
    | ×1       |           |
    |          |           |
    | |img146| |           |
    +----------+-----------+

Component Knowledge
====================

AP + Station Mode
--------------------

In addition to AP mode and Station mode, the ESP32-P4 can also operate in both modes simultaneously. This mode combines the functions of the two modes: the ESP32-P4 connects to a router in Station mode, allowing it to communicate with the internet through the router, while simultaneously creating a wireless hotspot in AP mode. Other Wi-Fi devices can connect either to the router's network or to the hotspot created by the ESP32-P4 to communicate with the board.

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/1_LED/1_LED_06.png
    :align: center
    :class: image-border

Sketch
====================

Open the **Sketch_9.3_AP_Station** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_9.3_AP_Station.ino**.

Sketch_9.3_AP_Station
---------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

    #include <Arduino.h>
    #include <WiFi.h>
    
    // Router (Station side). Only 2.4 GHz is supported by the ESP32-C6.
    const char *SSID_ROUTER = "********";
    const char *PASSWORD_ROUTER = "********";
    
    // SoftAP side: phone/PC can join this hotspot to talk to the board directly
    const char *SSID_AP = "Freenove ESP32-P4 Board";
    const char *PASSWORD_AP = "freenove";  // WPA2: use at least 8 characters
    
    const uint32_t CONNECT_TIMEOUT_MS = 30000;
    
    void setup() {
      Serial.begin(115200);
      while (!Serial);
    
      Serial.println("Starting Wi-Fi AP + Station (radio side: on-board ESP32-C6)");
    
      delay(100);
    
      // Concurrent SoftAP + Station (not WIFI_AP alone, or Station would replace AP)
      WiFi.mode(WIFI_AP_STA);
    
      Serial.println("Setting soft-AP ...");
      const bool apOk = WiFi.softAP(SSID_AP, PASSWORD_AP);
      if (apOk) {
        Serial.println("Soft-AP ready");
        Serial.printf("Soft-AP SSID:       %s\n", SSID_AP);
        Serial.printf("Soft-AP IP address: %s\n", WiFi.softAPIP().toString().c_str());
        Serial.printf("Soft-AP MAC:        %s\n", WiFi.softAPmacAddress().c_str());
      } else {
        Serial.println("Soft-AP failed");
      }
    
      Serial.printf("\nSetting Station, connecting to \"%s\" ...\n", SSID_ROUTER);
      WiFi.begin(SSID_ROUTER, PASSWORD_ROUTER);
    
      const uint32_t start = millis();
      while (WiFi.status() != WL_CONNECTED) {
        if (millis() - start > CONNECT_TIMEOUT_MS) {
          Serial.printf("Station timeout after %u ms, status %d\n",
                        (unsigned)CONNECT_TIMEOUT_MS, (int)WiFi.status());
          Serial.println("Check SSID/password, and that the AP is 2.4 GHz");
          Serial.println("Setup End (AP may still be up)");
          return;
        }
        delay(500);
        Serial.print('.');
      }
    
      Serial.println();
      Serial.println("Station connected");
      Serial.printf("Station IP address: %s\n", WiFi.localIP().toString().c_str());
      Serial.printf("Gateway:            %s\n", WiFi.gatewayIP().toString().c_str());
      Serial.printf("RSSI:               %d dBm\n", WiFi.RSSI());
      Serial.println("Setup End");
    }
    
    void loop() {
    
    }

Code Explanation
--------------------

Include the header files


.. code-block:: c
    :linenos:
    :dedent:

    #include <Arduino.h>
    #include <WiFi.h>

Define the Wi-Fi network name and password


.. code-block:: c
    :linenos:
    :dedent:

    const char *SSID_ROUTER = "********";
    const char *PASSWORD_ROUTER = "********";

Set the hotspot name and password


.. code-block:: c
    :linenos:
    :dedent:

    const char *SSID_AP = "Freenove ESP32-P4 Board";
    const char *PASSWORD_AP = "freenove";  // WPA2: use at least 8 characters

Configure Wi-Fi to operate in AP + Station mode simultaneously


.. code-block:: c
    :linenos:
    :dedent:

    WiFi.mode(WIFI_AP_STA);

Start the SoftAP hotspot. If successful, print its SSID, IP address, and MAC address to the Serial Monitor.


.. code-block:: c
    :linenos:
    :dedent:

    Serial.println("Setting soft-AP ...");
    const bool apOk = WiFi.softAP(SSID_AP, PASSWORD_AP);
    if (apOk) {
      Serial.println("Soft-AP ready");
      Serial.printf("Soft-AP SSID:       %s\n", SSID_AP);
      Serial.printf("Soft-AP IP address: %s\n", WiFi.softAPIP().toString().c_str());
      Serial.printf("Soft-AP MAC:        %s\n", WiFi.softAPmacAddress().c_str());
    } else {
      Serial.println("Soft-AP failed");
    }

Initiate a Station mode connection and wait for it to succeed for up to 30 seconds. If the connection times out, print troubleshooting information and exit the initialization process.


.. code-block:: c
    :linenos:
    :dedent:

    Serial.printf("\nSetting Station, connecting to \"%s\" ...\n", SSID_ROUTER);
    WiFi.begin(SSID_ROUTER, PASSWORD_ROUTER);
    
    const uint32_t start = millis();
    while (WiFi.status() != WL_CONNECTED) {
      if (millis() - start > CONNECT_TIMEOUT_MS) {
        Serial.printf("Station timeout after %u ms, status %d\n",
                      (unsigned)CONNECT_TIMEOUT_MS, (int)WiFi.status());
        Serial.println("Check SSID/password, and that the AP is 2.4 GHz");
        Serial.println("Setup End (AP may still be up)");
        return;
      }
      delay(500);
      Serial.print('.');
    }

After successfully connecting to the router in Station mode, print the Station IP address, gateway address, and signal strength (RSSI) to the Serial Monitor.


.. code-block:: c
    :linenos:
    :dedent:

      Serial.println();
      Serial.println("Station connected");
      Serial.printf("Station IP address: %s\n", WiFi.localIP().toString().c_str());
      Serial.printf("Gateway:            %s\n", WiFi.gatewayIP().toString().c_str());
      Serial.printf("RSSI:               %d dBm\n", WiFi.RSSI());
      Serial.println("Setup End");
    }

Upload
--------------------

Before uploading the code, change the Wi-Fi network name and password in the code to your actual Wi-Fi credentials. :combo:`red font-bolder:Note: The target Wi-Fi network must use the 2.4 GHz band; otherwise, the board will not be able to connect.`


.. image:: ../_static/imgs/9_Wi_Fi/9_Wi_Fi_03.png
    :align: center
    :class: image-border

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/2_PWM/2_PWM_02.png
    :align: center

After the code has been uploaded successfully, connect your device to the Freenove ESP32-P4 Board Wi-Fi network and open 192.168.4.1 in a web browser.


.. image:: ../_static/imgs/9_Wi_Fi/9_Wi_Fi_04.png
    :align: center
    :class: image-border


.. |img135| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img136| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
.. |img141| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img142| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
.. |img146| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img147| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 49%
   :class: no-scaled-link
