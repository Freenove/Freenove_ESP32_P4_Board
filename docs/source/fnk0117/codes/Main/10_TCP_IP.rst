####################
Chapter 10 TCP/IP
####################

In this chapter, we will introduce how the ESP32-P4 implements network communication based on the TCP/IP protocol. There are two roles in TCP/IP communication: Server and Client. These two roles will be implemented in separate projects in this chapter.

Project 10.1 Wi-Fi Client
*************************

In this section, the ESP32-P4 is used as a Client to connect to a Server on the same LAN.

Component List
====================


.. table::
    :align: center
    :class: table-line

    +----------+-----------+
    | Freenove | USB Cable |
    | ESP32-P4 | ×1        |
    | Board    |           |
    | (N16R32) | |img153|  |
    | ×1       |           |
    |          |           |
    | |img152| |           |
    +----------+-----------+

Component Knowledge
====================

TCP Connection
--------------------

Before transmitting data, TCP needs to establish a logical connection between the sending end and the receiving end. It provides reliable and error-free data transmission between two computers. In a TCP connection, the client and server roles must be clearly defined. The client sends a connection request to the server, and each connection request requires a "three-way handshake".

Three-way handshake: In the TCP protocol, during the connection establishment phase, the client and server exchange three messages to ensure that the connection can be established reliably. This process is called the "three-way handshake".

The first handshake: The client sends a connection request to the server and waits for the server to confirm it.

The second handshake: The server sends a response to the client, indicating that it has received the connection request.

The third handshake: The client sends a confirmation message to the server, completing the connection establishment process.


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_00.png
    :align: center
    :class: image-border

TCP is a connection-oriented transport layer protocol. After TCP establishes a connection, the client and server can send and receive data. The connection remains active until either the client or the server initiates disconnection. When one party sends data, the receiving party acknowledges its receipt with an ACK.


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_01.png
    :align: center
    :class: image-border

Install Processing
--------------------

In this tutorial, we use Processing to build a simple TCP/IP communication platform.

If you have not installed Processing, you can download it from https://processing.org/download/. Choose the appropriate version for your computer's operating system.


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_02.png
    :align: center


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_03.png
    :align: center

Unzip the downloaded file to your computer. Double-click processing.exe as shown below to run it.

Use Server Mode for Communication
---------------------------------

Install the ControlP5 library.


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_04.png
    :align: center
    :class: image-border


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_05.png
    :align: center
    :class: image-border


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_06.png
    :align: center
    :class: image-border

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/1_LED/1_LED_06.png
    :align: center
    :class: image-border

Sketch
====================

Open the **Sketch_10.1_WiFiClient** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_10.1_WiFiClient.ino**.

Sketch_10.1_WiFiClient
----------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

    #include <WiFi.h>
    
    const char *SSID_ROUTER = "********";
    const char *PASSWORD_ROUTER = "********";
    
    // Must match sketchWiFi TCP Server: Local IP + Local PORT (default 8888)
    const char *REMOTE_IP = "192.168.1.32";
    const uint16_t REMOTE_PORT = 8888;
    
    const uint32_t CONNECT_TIMEOUT_MS = 30000;
    const uint32_t RECONNECT_DELAY_MS = 2000;
    
    WiFiClient client;
    
    static bool connectWifi() {
      WiFi.mode(WIFI_STA);
      WiFi.begin(SSID_ROUTER, PASSWORD_ROUTER);
      Serial.printf("Waiting for Wi-Fi \"%s\" ", SSID_ROUTER);
    
      const uint32_t start = millis();
      while (WiFi.status() != WL_CONNECTED) {
        if (millis() - start > CONNECT_TIMEOUT_MS) {
          Serial.printf("\nWi-Fi timeout, status %d (SSID correct? 2.4 GHz?)\n",
                        (int)WiFi.status());
          return false;
        }
        delay(500);
        Serial.print('.');
      }
      Serial.println();
      Serial.println("WiFi connected");
      Serial.printf("IP address: %s\n", WiFi.localIP().toString().c_str());
      return true;
    }
    
    static bool connectServer() {
      Serial.printf("Connecting to %s:%u\n", REMOTE_IP, REMOTE_PORT);
      if (client.connect(REMOTE_IP, REMOTE_PORT)) {
        Serial.println("Connected");
        client.print("Hello\n");
        client.print("This is my IP.\n");
        return true;
      }
      Serial.println("Connection failed.");
      return false;
    }
    
    void setup() {
      Serial.begin(115200);
      delay(300);
    
      if (!connectWifi()) {
        return;
      }
      delay(500);
    
      while (!connectServer()) {
        Serial.println("Waiting a moment before retrying...");
        delay(RECONNECT_DELAY_MS);
      }
    }
    
    void loop() {
      if (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        return;
      }
    
      if (!client.connected()) {
        client.stop();
        Serial.println("Server disconnected, retrying...");
        delay(RECONNECT_DELAY_MS);
        connectServer();
        return;
      }
    
      if (client.available() > 0) {
        delay(20);
        String line = client.readString();
        Serial.print(REMOTE_IP);
        Serial.print(": ");
        Serial.println(line);
      }
    
      if (Serial.available() > 0) {
        delay(20);
        String line = Serial.readString();
        client.print(line);
      }
    }

Code Explanation
--------------------

Include the Wi-Fi header file


.. code-block:: c
    :linenos:
    :dedent:

    #include <WiFi.h>

Define the Wi-Fi network name and password


.. code-block:: c
    :linenos:
    :dedent:

    const char *SSID_ROUTER = "********";
    const char *PASSWORD_ROUTER = "********";

Define the TCP server IP address and port


.. code-block:: c
    :linenos:
    :dedent:

    const char *REMOTE_IP = "192.168.1.32";
    const uint16_t REMOTE_PORT = 8888;

Define the Wi-Fi connection function: connect to the wireless network in Station mode, wait for the connection for up to 30 seconds, and print the local IP address assigned to the board.


.. code-block:: c
    :linenos:
    :dedent:

    static bool connectWifi() {
      WiFi.mode(WIFI_STA);
      WiFi.begin(SSID_ROUTER, PASSWORD_ROUTER);
      Serial.printf("Waiting for Wi-Fi \"%s\" ", SSID_ROUTER);
    
      const uint32_t start = millis();
      while (WiFi.status() != WL_CONNECTED) {
        if (millis() - start > CONNECT_TIMEOUT_MS) {
          Serial.printf("\nWi-Fi timeout, status %d (SSID correct? 2.4 GHz?)\n",
                        (int)WiFi.status());
          return false;
        }
        delay(500);
        Serial.print('.');
      }
      Serial.println();
      Serial.println("WiFi connected");
      Serial.printf("IP address: %s\n", WiFi.localIP().toString().c_str());
      return true;
    }

Define the TCP server connection function: connect to the specified IP address and port, and send text if the connection is successful.


.. code-block:: c
    :linenos:
    :dedent:

    static bool connectServer() {
      Serial.printf("Connecting to %s:%u\n", REMOTE_IP, REMOTE_PORT);
      if (client.connect(REMOTE_IP, REMOTE_PORT)) {
        Serial.println("Connected");
        client.print("Hello\n");
        client.print("This is my IP.\n");
        return true;
      }
      Serial.println("Connection failed.");
      return false;
    }

Initialize serial communication and connect to Wi-Fi. After the Wi-Fi connection is successful, repeatedly attempt to connect to the remote TCP server.


.. code-block:: c
    :linenos:
    :dedent:

    void setup() {
      Serial.begin(115200);
      delay(300);
    
      if (!connectWifi()) {
        return;
      }
      delay(500);
    
      while (!connectServer()) {
        Serial.println("Waiting a moment before retrying...");
        delay(RECONNECT_DELAY_MS);
      }
    }

Check for data received from the TCP server. After a short delay, read the data and print it to the Serial Monitor with the server IP address as a prefix.


.. code-block:: c
    :linenos:
    :dedent:

    if (client.available() > 0) {
      delay(20);
      String line = client.readString();
      Serial.print(REMOTE_IP);
      Serial.print(": ");
      Serial.println(line);
    }

Check for data entered in the Serial Monitor, read it, and forward it to the remote server through the TCP client.


.. code-block:: c
    :linenos:
    :dedent:

    if (Serial.available() > 0) {
      delay(20);
      String line = Serial.readString();
      client.print(line);
    }

Upload
--------------------

Before uploading the code, open Processing. Click **File → Open...** and open **sketchWiFi.pde** in **Freenove_ESP32_P4_Board\\Sketches\\Sketch_10.1_WiFiClient\\sketchWiFi**.


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_07.png
    :align: center

Click the Run button to run the program.


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_08.png
    :align: center

Enter the displayed LOCAL IP and LOCAL PORT in the code.


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_09.png
    :align: center


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_10.png
    :align: center

Click LISTENING to start listening for connections.


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_11.png
    :align: center

Before uploading the code, change the Wi-Fi network name and password in the code to your actual Wi-Fi credentials. :combo:`red font-bolder:Note: The target Wi-Fi network must use the 2.4 GHz band; otherwise, the board will not be able to connect.`


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_12.png
    :align: center
    :class: image-border

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/2_PWM/2_PWM_02.png
    :align: center

The Serial Monitor will display the following information:


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_13.png
    :align: center
    :class: image-border

The Processing software will display the following information:


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_14.png
    :align: center

Project 10.2 As Server
**********************

In this section, the ESP32-P4 acts as a Server, waiting for Clients on the same LAN to connect and communicate with it.

Component List
====================


.. table::
    :align: center
    :class: table-line

    +----------+-----------+
    | Freenove | USB Cable |
    | ESP32-P4 | ×1        |
    | Board    |           |
    | (N16R32) | |img172|  |
    | ×1       |           |
    |          |           |
    | |img171| |           |
    +----------+-----------+

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/1_LED/1_LED_06.png
    :align: center
    :class: image-border

Sketch
====================

Open the **Sketch_10.2_WiFiServer** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_10.2_WiFiServer.ino**.

Sketch_10.2_WiFiServer
----------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

    #include <WiFi.h>
    
    const char *SSID_ROUTER = "********";
    const char *PASSWORD_ROUTER = "********";
    
    // Must match sketchWiFi TCP Client Remote PORT (default 80)
    const uint16_t PORT = 80;
    
    const uint32_t CONNECT_TIMEOUT_MS = 30000;
    
    WiFiServer server(PORT);
    
    void setup() {
      Serial.begin(115200);
      delay(300);
    
      Serial.printf("Connecting to \"%s\"\n", SSID_ROUTER);
      WiFi.disconnect(true, true);
      delay(100);
      WiFi.mode(WIFI_STA);
      WiFi.begin(SSID_ROUTER, PASSWORD_ROUTER);
    
      const uint32_t start = millis();
      while (WiFi.status() != WL_CONNECTED) {
        if (millis() - start > CONNECT_TIMEOUT_MS) {
          Serial.printf("\nWi-Fi timeout, status %d (SSID correct? 2.4 GHz?)\n",
                        (int)WiFi.status());
          return;
        }
        delay(500);
        Serial.print('.');
      }
    
      Serial.println();
      Serial.println("WiFi connected.");
      Serial.printf("IP address: %s\n", WiFi.localIP().toString().c_str());
      Serial.printf("IP port:    %u\n", PORT);
      Serial.println("In sketchWiFi: TCP Client -> Remote IP = address above, Remote PORT = 80");
    
      server.begin();
      server.setNoDelay(true);
      WiFi.setAutoReconnect(true);
      Serial.println("TCP server listening, waiting for a client...");
    }
    
    void loop() {
      if (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        return;
      }
    
      WiFiClient client = server.accept();  // listen for incoming clients
      if (!client) {
        delay(10);
        return;
      }
    
      Serial.printf("Client connected from %s:%u\n",
                    client.remoteIP().toString().c_str(), client.remotePort());
    
      while (client.connected()) {
        if (client.available()) {
          Serial.println(client.readStringUntil('\n'));
          while (client.read() > 0) {
            // clear any leftover bytes in this burst
          }
        }
        if (Serial.available()) {
          client.print(Serial.readStringUntil('\n'));
          while (Serial.read() > 0) {
            // clear any leftover bytes in this burst
          }
        }
        delay(1);
      }
    
      client.stop();
      Serial.println("Client Disconnected.");
    }

Code Explanation
--------------------

Include the Wi-Fi header file


.. code-block:: c
    :linenos:
    :dedent:

    #include <WiFi.h>

Define the Wi-Fi network name and password


.. code-block:: c
    :linenos:
    :dedent:

    const char *SSID_ROUTER = "********";
    const char *PASSWORD_ROUTER = "********";

Define the TCP server listening port


.. code-block:: c
    :linenos:
    :dedent:

    const uint16_t PORT = 80;

Initialize serial communication, clear the previous Wi-Fi configuration, connect to the Wi-Fi network in Station mode, and wait up to 30 seconds for a successful connection.


.. code-block:: c
    :linenos:
    :dedent:

    void setup() {
      Serial.begin(115200);
      delay(300);
    
      Serial.printf("Connecting to \"%s\"\n", SSID_ROUTER);
      WiFi.disconnect(true, true);
      delay(100);
      WiFi.mode(WIFI_STA);
      WiFi.begin(SSID_ROUTER, PASSWORD_ROUTER);
    
      const uint32_t start = millis();
      while (WiFi.status() != WL_CONNECTED) {
        if (millis() - start > CONNECT_TIMEOUT_MS) {
          Serial.printf("\nWi-Fi timeout, status %d (SSID correct? 2.4 GHz?)\n",
                        (int)WiFi.status());
          return;
        }
        delay(500);
        Serial.print('.');
      }

After connecting to Wi-Fi, print the local IP address and listening port, start the TCP server, enable no-delay transmission, and enable Wi-Fi auto-reconnection.


.. code-block:: c
    :linenos:
    :dedent:

      Serial.println();
      Serial.println("WiFi connected.");
      Serial.printf("IP address: %s\n", WiFi.localIP().toString().c_str());
      Serial.printf("IP port:    %u\n", PORT);
      Serial.println("In sketchWiFi: TCP Client -> Remote IP = address above, Remote PORT = 80");
    
      server.begin();
      server.setNoDelay(true);
      WiFi.setAutoReconnect(true);
      Serial.println("TCP server listening, waiting for a client...");
    }

In loop(), check the Wi-Fi connection status and listen for incoming client connections. Once a client connects, print its IP address and port number.


.. code-block:: c
    :linenos:
    :dedent:

    if (WiFi.status() != WL_CONNECTED) {
      delay(1000);
      return;
    }
    
    WiFiClient client = server.accept();  // listen for incoming clients
    if (!client) {
      delay(10);
      return;
    }
    
    Serial.printf("Client connected from %s:%u\n",
                  client.remoteIP().toString().c_str(), client.remotePort());

While the client remains connected, continuously forward data in both directions.


.. code-block:: c
    :linenos:
    :dedent:

    while (client.connected()) {
      if (client.available()) {
        Serial.println(client.readStringUntil('\n'));
        while (client.read() > 0) {
          // clear any leftover bytes in this burst
        }
      }
      if (Serial.available()) {
        client.print(Serial.readStringUntil('\n'));
        while (Serial.read() > 0) {
          // clear any leftover bytes in this burst
        }
      }
      delay(1);
    }

Upload
--------------------

Before uploading the code, open Processing. Click **File → Open...** and open **sketchWiFi.pde** in **Freenove_ESP32_P4_Board\\Sketches\\Sketch_10.1_WiFiClient\\sketchWiFi**.


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_07.png
    :align: center

Click the Run button to run the program.


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_08.png
    :align: center

Click **TCP CLIENT**.


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_15.png
    :align: center

Before uploading the code, change the Wi-Fi network name and password in the code to your actual Wi-Fi credentials. :combo:`red font-bolder:Note: The target Wi-Fi network must use the 2.4 GHz band; otherwise, the board will not be able to connect.`


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_12.png
    :align: center
    :class: image-border

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/2_PWM/2_PWM_02.png
    :align: center

The Serial Monitor will display the following information:


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_16.png
    :align: center

Enter the displayed IP address and port in the listening program, then click **CONNECT SERVER**.


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_17.png
    :align: center

Enter text in the input box and click **SEND**.


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_18.png
    :align: center

The Serial Monitor will display the text sent.


.. image:: ../_static/imgs/10_TCP_IP/10_TCP_IP_19.png
    :align: center


.. |img152| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img153| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
.. |img171| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img172| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
