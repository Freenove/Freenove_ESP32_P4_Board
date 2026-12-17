####################
Chapter 13 Camera
####################

Project 13.1 Camera Web Server
******************************

Component List
====================


.. table::
    :align: center
    :class: table-line

    +----------+-----------+
    | Freenove | USB Cable |
    | ESP32-P4 | ×1        |
    | Board    |           |
    | (N16R32) | |img216|  |
    | ×1       |           |
    |          |           |
    | |img215| |           |
    +----------+-----------+
    | OV5647   | 15 cm     |
    | Camera   | Ribbon    |
    | Module   | Cable ×1  |
    | ×1       |           |
    |          | |img218|  |
    | |img217| |           |
    +----------+-----------+

Component Knowledge
====================

MIPI CSI Camera Module
----------------------

A camera module is an image acquisition device that converts optical images into digital image signals. It mainly consists of an optical lens and a CMOS image sensor. After light is focused onto the sensor surface by the lens, the sensor converts the brightness and color information of each pixel into digital signals and outputs continuous images frame by frame.

The MIPI CSI (Camera Serial Interface) used on the Freenove ESP32-P4 Board is a high-speed communication standard specifically designed for cameras and developed by the MIPI Alliance. Unlike traditional parallel (DVP) cameras, which rely on more than a dozen separate data lines to transmit data simultaneously, MIPI CSI uses high-speed serial differential signals to transmit images. It uses one differential clock pair and two differential data lanes, transmitting data through the voltage difference between each pair of wires. This mechanism effectively reduces external electromagnetic interference. It not only significantly reduces the number of pins required by the ribbon cable but also provides much higher transmission bandwidth than traditional parallel interfaces, enabling stable real-time capture of high-resolution, high-frame-rate video.

In addition, the onboard CSI interface integrates both the I2C (SCCB) control bus and the high-speed image transmission channels into the same FPC ribbon cable, separating control from data transmission. During initialization, the main chip first uses the I2C bus to identify the sensor model (such as OV5647 or IMX219) and configure operating parameters such as resolution and image flipping. The image pixel stream is then transmitted back to the ESP32-P4 through the high-speed CSI differential channels for processing.

Image Resolution
--------------------

Image resolution describes the number of pixels in the horizontal and vertical directions of a digital image. It is usually expressed as "width × height". A pixel is the smallest display unit of a digital image, and each pixel records the color and brightness information at its corresponding position. At the same display size, a higher resolution means more pixels are packed into the image, resulting in clearer details.

In embedded vision applications, the choice of resolution needs to balance image clarity and transmission smoothness. The higher the resolution, the more data each frame contains, and the more memory and wireless transmission bandwidth it requires. Therefore, in applications such as real-time network video streaming, where smooth playback is important, a moderate resolution is usually selected to keep the video running smoothly without stuttering. For applications such as capturing a single photo and saving it to an SD card, the resolution can be increased as appropriate, depending on the camera module, to capture finer image details.

Circuit
====================

Connect the camera module to the CSI connector on the Freenove ESP32-P4 Board.

:combo:`red font-bolder:Note: Handle the camera connection carefully. First, open the connector latch, then insert the ribbon cable straight into the connector. Avoid bending the FPC ribbon cable excessively or forcing it in or out, as this may damage the cable or connector.`

Gently pull the plastic latch downward.


.. image:: ../_static/imgs/13_Camera/13_Camera_02.png
    :align: center
    :class: image-border

Insert the ribbon cable into the connector, then push the latch back into place.


.. image:: ../_static/imgs/13_Camera/13_Camera_03.png
    :align: center
    :class: image-border


.. image:: ../_static/imgs/13_Camera/13_Camera_04.png
    :align: center
    :class: image-border

Gently pull the plastic latch upward.


.. image:: ../_static/imgs/13_Camera/13_Camera_05.png
    :align: center
    :class: image-border

Insert the other end of the ribbon cable into the connector, then push the latch back into place.


.. image:: ../_static/imgs/13_Camera/13_Camera_06.png
    :align: center
    :class: image-border


.. image:: ../_static/imgs/13_Camera/13_Camera_07.png
    :align: center
    :class: image-border

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/1_LED/1_LED_06.png
    :align: center
    :class: image-border

Sketch
====================

Install the Required Library
----------------------------

Click **Sketch** → **Include Library** → **Add .ZIP Library...**


.. image:: ../_static/imgs/7_Music/7_Music_06.png
    :align: center

Select **Freenove_ESP32_P4_Board\\Libraries\\Freenove_CSI_Sensor_Driver_v1.4.0.zip**.


.. image:: ../_static/imgs/13_Camera/13_Camera_08.png
    :align: center
    :class: image-border

Open the **Sketch_13.1_Camera_Web_Server** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_13.1_Camera_Web_Server.ino**.

Sketch_13.1_Camera_Web_Server
-----------------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

    #include <WiFi.h>
    #include <freenove_csi_sensor_driver.h>
    #include "esp_log.h"
    #include "camera_web_server.h"
    
    const char *AP_SSID     = "Freenove ESP32-P4 Board";
    const char *AP_PASSWORD = "";
    
    const size_t CAM_FRAMESIZE = Freenove_CSI_Sensor_Driver::FRAMESIZE_DEFAULT;
    //const size_t CAM_FRAMESIZE = IMX219_FRAMESIZE_640x480;
    //const size_t CAM_FRAMESIZE = IMX708_FRAMESIZE_640x480;
    //const size_t CAM_FRAMESIZE = OV5647_FRAMESIZE_800x640;
    
    const bool CAM_HMIRROR = false;
    const bool CAM_VFLIP   = false;
    
    Freenove_CSI_Sensor_Driver cam;
    
    static bool startWifiAP() {
      WiFi.mode(WIFI_AP);
      WiFi.setSleep(false);
      if (!WiFi.softAP(AP_SSID, AP_PASSWORD)) {
        Serial.println("SoftAP start failed");
        return false;
      }
      delay(100);  // Wait briefly for the AP network interface to stabilize
      Serial.printf("AP started  SSID: %s\n", AP_SSID);
      Serial.printf("Open http://%s/\n", WiFi.softAPIP().toString().c_str());  // Default IP: 192.168.4.1
      return true;
    }
    
    void setup() {
      Serial.begin(115200);
      delay(300);
    
      cam.setFrameSize(CAM_FRAMESIZE);
      cam.setFlip(CAM_HMIRROR, CAM_VFLIP);
      esp_log_level_set("*", ESP_LOG_NONE);
      if (!cam.begin()) {
        Serial.println("camera init failed");
        return;
      }
      Serial.printf("camera %s %lux%lu fs[%u]=%s\n",
                    cam.sensorName(),
                    (unsigned long)cam.width(), (unsigned long)cam.height(),
                    (unsigned)cam.frameSize(), cam.frameSizeName());
    
      if (!startWifiAP()) {
        return;
      }
      if (!camera_web_server_start(cam)) {
        Serial.println("web server start failed");
      }
    }
    
    void loop() {
      delay(1000);
    }

Code Explanation
--------------------

Include the header files


.. code-block:: c
    :linenos:
    :dedent:

    #include <WiFi.h>
    #include <freenove_csi_sensor_driver.h>
    #include "esp_log.h"
    #include "camera_web_server.h"

Set the Wi-Fi hotspot name and password


.. code-block:: c
    :linenos:
    :dedent:

    const char *AP_SSID     = "Freenove ESP32-P4 Board";
    const char *AP_PASSWORD = "";

Create the camera driver object


.. code-block:: c
    :linenos:
    :dedent:

    Freenove_CSI_Sensor_Driver cam;

Define a function to start the Wi-Fi hotspot and configure Wi-Fi in AP mode


.. code-block:: c
    :linenos:
    :dedent:

    static bool startWifiAP() {
      WiFi.mode(WIFI_AP);
      WiFi.setSleep(false);
      if (!WiFi.softAP(AP_SSID, AP_PASSWORD)) {
        Serial.println("SoftAP start failed");
        return false;
      }
      delay(100);  // Wait briefly for the AP network interface to stabilize
      Serial.printf("AP started  SSID: %s\n", AP_SSID);
      Serial.printf("Open http://%s/\n", WiFi.softAPIP().toString().c_str());  // Default IP: 192.168.4.1
      return true;
    }

Set the image resolution and flip parameters, then initialize the camera


.. code-block:: c
    :linenos:
    :dedent:

    cam.setFrameSize(CAM_FRAMESIZE);
    cam.setFlip(CAM_HMIRROR, CAM_VFLIP);
    esp_log_level_set("*", ESP_LOG_NONE);
    if (!cam.begin()) {
      Serial.println("camera init failed");
      return;
    }

Upload
--------------------

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/2_PWM/2_PWM_02.png
    :align: center

After the code has been uploaded successfully, connect your phone or computer to the Freenove ESP32-P4 Board Wi-Fi network and open 192.168.4.1 in a web browser.


.. image:: ../_static/imgs/13_Camera/13_Camera_09.png
    :align: center
    :class: image-border

:combo:`red font-bolder:If the video image appears mirrored horizontally or flipped vertically, select the hmirror or vflip checkbox on the left side of the page, then click the Apply setFlip button to adjust the image orientation in real time.`


.. |img215| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img216| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
.. |img217| image:: ../_static/imgs/13_Camera/13_Camera_00.png
   :width: 54%
   :class: no-scaled-link
.. |img218| image:: ../_static/imgs/13_Camera/13_Camera_01.png
   :width: 59%
   :class: no-scaled-link
