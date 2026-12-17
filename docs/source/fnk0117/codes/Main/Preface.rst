####################
Preface
####################

ESP32-P4 is a high-performance microcontroller (MCU) developed by Espressif Systems. It features a dual-core RISC-V processor, delivering excellent computing performance and integrating a rich set of multimedia and high-speed peripherals. It can be used both as an advanced microcontroller for in-depth learning and design, and as a high-performance processing platform for edge AI (artificial intelligence), audio and video applications, and human-machine interfaces (HMI).

ESP32-P4 supports development using both ESP-IDF and the Arduino platform, making it easy for developers and electronics enthusiasts to get started. In addition, the ESP32-P4's code is fully open source, allowing beginners to quickly learn how to develop and design smart home IoT products, such as smart curtains, smart fans, smart desk lamps, and smart clocks.

Typically, an ESP32-P4 project consists of two parts: code and circuitry. Even if you have limited experience with programming or electronic circuits, there's no need to worry. We will guide you through the basics of C/C++ programming and electronic circuits, gradually progressing to more advanced topics. Our kit includes all the electronic components, and a camera module required to complete these projects, making it ideal for both beginners and intermediate learners who want to advance their knowledge of high-performance embedded systems.

Each project in this tutorial is divided into four sections: **Component List**, **Component Knowledge**, **Circuit**, and **Code**.


* **Component List:** Helps you quickly prepare the materials needed for each project.

* **Component Knowledge:** Introduces new electronic modules and components.

* **Circuit:** Helps you understand how the circuit works.

* **Code:** Helps you learn how to use the ESP32-P4 and the kit.

After completing all the projects in this tutorial, you can also use these components and modules to create your own projects, such as smart home control panels, AI-powered visual recognition devices, and intelligent interactive robots, turning your creative ideas into physical prototypes and innovative products.

In addition, if you encounter any difficulties or have any questions while reading this tutorial or using the kit, please feel free to contact us at `support@freenove.com <mailto:support@freenove.com>`_ for fast and free technical support.

Freenove ESP32-P4 Board
***********************

The Freenove ESP32-P4 Board is a development board based on the ESP32-P4 chip. To provide excellent wireless connectivity, the board features an ESP32-P4 as its main processor and an onboard ESP32-C6-MINI module for wireless communication. It supports 2.4 GHz Wi-Fi 6 and Bluetooth 5 (LE). With these features, the board is an ideal choice for developing low-cost, high-performance, low-power connected audio and video products.


.. table::
    :align: center
    :class: table-line

    +----------+----------+
    | PCB      | IPEX     |
    | Antenna  | Antenna  |
    |          |          |
    | |img2|   | |img3|   |
    +----------+----------+

The hardware interfaces of the Freenove ESP32-P4 Board are arranged as follows:


.. image:: ../_static/imgs/Preface/Preface_02.png
    :align: center
    :class: image-border

Compare the images on the left and right. Different colors are used to highlight the various features of the Freenove ESP32-P4 Board for easier identification.


.. list-table::
    :align: center
    :class: table-line

    * - Color
      - Corresponding Feature

    * - |img5|
      - **GPIO Pins**

    * - |img6|
      - **LED Indicator**

    * - |img7|
      - **Reset Button, Boot Mode Selection Button**

    * - |img8|
      - **USB Ports**

    * - |img9|
      - **CSI Connector**

    * - |img10|
      - **DSI Connector**

    * - |img11|
      - **Microphone**

    * - |img12|
      - **Speaker Connector**

    * - |img13|
      - **RGB LED**

For more information, please refer to the ESP32-P4 datasheet: https://documentation.espressif.com/esp32-p4_datasheet_en.pdf

Programming Software
************************

Arduino Software (IDE) is used to write and upload code for Arduino boards.

First, install Arduino Software (IDE): visit https://www.arduino.cc/en/software/


.. image:: ../_static/imgs/Preface/Preface_12.png
    :align: center
    :class: image-border

Select and download the appropriate installer for your operating system. If you are using Windows, select the Windows version to download and install the driver correctly.


.. image:: ../_static/imgs/Preface/Preface_13.png
    :align: center

After the download is complete, run the installer. For Windows users, a driver installation dialog box may appear during the installation process. If it does, allow the installation. After the installation is complete, a shortcut will be created on the desktop.


.. image:: ../_static/imgs/Preface/Preface_14.png
    :align: center
    :class: image-border

Run the software. The interface is as follows:


.. image:: ../_static/imgs/Preface/Preface_15.png
    :align: center
    :class: image-border

Programs written with Arduino IDE are called sketches. These sketches are written in a text editor and saved with the .ino file extension. The editor has features for cutting, pasting, and searching and replacing text. The console displays text output by the Arduino IDE, including complete error messages and other information. The bottom-right corner of the window displays the configured board and serial port. The toolbar buttons allow you to verify and upload programs, open the Serial Monitor, and access the Serial Plotter.


.. list-table::
    :align: center
    :class: table-line
    :widths: 1 8

    * - |img18|
      - | Verify
        | Checks your code for errors by compiling it.

    * - |img19|
      - | Upload
        | Compiles your code and uploads it to the configured board.

    * - |img20|
      - | Debug
        | Troubleshoots code errors and monitors program execution.

    * - |img21|
      - | Serial Plotter
        | Plots serial port data in real time.

    * - |img22|
      - | Serial Monitor
        | Used for debugging and communication between devices and computers.

Environment Configuration
*************************

First, open Arduino IDE, click File in the menu bar, and select Preferences.


.. image:: ../_static/imgs/Preface/Preface_21.png
    :align: center

Second, click the icon next to Additional Boards Manager URLs.


.. image:: ../_static/imgs/Preface/Preface_22.png
    :align: center

Third, enter the following URL in the new window:

https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json

Click OK, then click OK again in the Preferences window.


.. image:: ../_static/imgs/Preface/Preface_23.png
    :align: center

Fourth, click Boards Manager. Enter **esp32** in the search box and select version **3.3.12**. Then click INSTALL.


.. image:: ../_static/imgs/Preface/Preface_24.png
    :align: center

Arduino IDE will automatically download the required files. Wait for the installation to complete.


.. image:: ../_static/imgs/Preface/Preface_25.png
    :align: center

After the installation is complete, click **Tools** in the menu bar and select **Board:**. You will then see the **esp32** board options. Click **ESP32P4 Dev Module** to configure the development environment for ESP32-P4.


.. image:: ../_static/imgs/Preface/Preface_26.png
    :align: center

Notes for GPIO
********************

Strapping Pins
====================

The ESP32-P4 has **5** strapping pins: **GPIO34, GPIO35, GPIO36, GPIO37, and GPIO38**.

When a system reset of the chip (such as a power-on reset, watchdog reset, or brownout reset) is released, the strapping pins sample their current logic levels and latch them as "0" or "1" in internal latches. These values remain latched until the chip is powered off or shut down. After the reset is released, these strapping pins can resume normal GPIO functions.

When no external circuit is connected or the external circuit is in a high-impedance state, **only GPIO35 is connected to an internal weak pull-up resistor in the chip (default level: 1)**, while **GPIO34, GPIO36, GPIO37, and GPIO38 are all floating**. For details about the functions of the strapping pins, please refer to the official ESP32-P4 datasheet: https://documentation.espressif.com/esp32-p4_datasheet_en.pdf


.. image:: ../_static/imgs/Preface/Preface_27.png
    :align: center
    :class: image-border

**If you have any questions about this tutorial or the kit, please feel free to contact us at** `support@freenove.com <mailto:support@freenove.com>`_ **for fast and free technical support.**

SD Card Pins
====================

The back of the Freenove ESP32-P4 Board features an integrated MicroSD (TF) card slot, which is connected to the **SDMMC Slot 0** interface of the ESP32-P4 and uses a high-speed **4-bit** bus mode. The pin assignments are as follows:


* DATA0 – DATA3: **GPIO39, GPIO40, GPIO41, GPIO42**

* CLK: **GPIO43**

* CMD: **GPIO44**

* PWR: **GPIO45**

Please note that when using an SD card, GPIO39–GPIO45 cannot be used for other functions.

USB Pins
====================

**GPIO24 (D-)** and **GPIO25 (D+)** on the Freenove ESP32-P4 Board are assigned to the chip's built-in **USB Serial/JTAG** interface by default. When using this USB interface, **GPIO24 and GPIO25 cannot be used for other general-purpose GPIO functions**.

Camera Pins
====================

When using the camera function of the Freenove ESP32-P4 Board, please check the following pin assignments. The board connects to a 2-lane MIPI CSI-2 camera through its onboard CSI connector. If you need to use other peripherals at the same time, avoid using these GPIO pins for other functions.


.. image:: ../_static/imgs/Preface/Preface_28.png
    :align: center
    :class: image-border


.. list-table::
    :align: center
    :class: zebra
    :header-rows: 1

    * - CAM Pin
      - GPIO Pin

    * - SCL
      - GPIO8

    * - SDA
      - GPIO7

For more information, please refer to the official ESP32-P4 datasheet: https://documentation.espressif.com/esp32-p4_datasheet_en.pdf


.. |img2| image:: ../_static/imgs/Preface/Preface_00.png
   :width: 53%
   :class: no-scaled-link
.. |img3| image:: ../_static/imgs/Preface/Preface_01.png
   :width: 59%
   :class: no-scaled-link
.. |img5| image:: ../_static/imgs/Preface/Preface_03.png
.. |img6| image:: ../_static/imgs/Preface/Preface_04.png
.. |img7| image:: ../_static/imgs/Preface/Preface_05.png
.. |img8| image:: ../_static/imgs/Preface/Preface_06.png
.. |img9| image:: ../_static/imgs/Preface/Preface_07.png
.. |img10| image:: ../_static/imgs/Preface/Preface_08.png
.. |img11| image:: ../_static/imgs/Preface/Preface_09.png
.. |img12| image:: ../_static/imgs/Preface/Preface_10.png
.. |img13| image:: ../_static/imgs/Preface/Preface_11.png
.. |img18| image:: ../_static/imgs/Preface/Preface_16.png
   :width: 41%
   :class: no-scaled-link
.. |img19| image:: ../_static/imgs/Preface/Preface_17.png
   :width: 40%
   :class: no-scaled-link
.. |img20| image:: ../_static/imgs/Preface/Preface_18.png
   :width: 40%
   :class: no-scaled-link
.. |img21| image:: ../_static/imgs/Preface/Preface_19.png
   :width: 38%
   :class: no-scaled-link
.. |img22| image:: ../_static/imgs/Preface/Preface_20.png
   :width: 38%
   :class: no-scaled-link
