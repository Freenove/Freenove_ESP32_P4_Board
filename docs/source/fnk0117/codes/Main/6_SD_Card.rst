####################
Chapter 6 SD Card
####################

Project 6.1 Read Data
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
    | (N16R32) | |img78|   |
    | ×1       |           |
    |          |           |
    | |img77|  |           |
    +----------+-----------+

Component Knowledge
====================

Format SD Card
--------------------

To get started, you will need a blank SD card and a compatible card reader. The initial setup involves assigning a drive letter to the SD card and formatting it properly. Below are instructions for each operating system. Please follow the guide for your operating system.

Windows
--------------------

Insert the SD card into the card reader, and then connect the card reader to the computer.

In the Windows search box, enter "Disk Management" and select "Create and format hard disk partitions".


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_00.png
    :align: center

In the newly opened window, locate an unallocated volume with a size close to 1 GB.


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_01.png
    :align: center

Select the volume, right-click it, and select "New Simple Volume".


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_02.png
    :align: center
    :class: image-border

Click Next.


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_03.png
    :align: center
    :class: image-border


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_04.png
    :align: center
    :class: image-border

On the right-hand side, you can select a preferred drive letter for the SD card or simply use the default setting by clicking "Next".


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_05.png
    :align: center
    :class: image-border

When formatting the SD card, select FAT (or FAT32) as the file system and set the allocation unit size to 16 K. You can set the volume label to any name you like. Once you have made these selections, click "Next" to proceed.


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_06.png
    :align: center
    :class: image-border

Click Finish. Wait for the SD card initialization to complete.


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_07.png
    :align: center
    :class: image-border

After formatting is complete, you should be able to see the SD card under "This PC" on your computer.


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_08.png
    :align: center
    :class: image-border

Mac
--------------------

Insert the SD card into the card reader, and then connect the card reader to your computer. Some computers may display a prompt with the following message. If this happens, click "Ignore" to proceed.


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_09.png
    :align: center

Find "Disk Utility" on your Mac and open it.


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_10.png
    :align: center

Select "Generic MassStorageClass Media". Note that its size is about 1 GB. Make sure you select the correct item to avoid accidentally erasing another device. After verifying your selection, click "Erase" to format the SD card.


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_11.png
    :align: center

Select the settings as shown in the figure below, and then click "Erase".


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_12.png
    :align: center

Wait for the formatting process to complete. Once it is finished, the interface should look like the image below. You should now be able to see a new disk named "SD" on your desktop.


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_13.png
    :align: center
    :class: image-border

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_14.png
    :align: center
    :class: image-border

Insert the SD card into the SD card slot on the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_15.png
    :align: center
    :class: image-border

Sketch
====================

Open the **Sketch_06.1_Read_Data** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_06.1_Read_Data.ino**.

Sketch_06.1_Read_Data
---------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

    #include "FS.h"
    #include "SD_MMC.h"
    
    // SDMMC 4-bit pins matching the Freenove ESP32-P4 schematic
    #define SD_MMC_CLK  43
    #define SD_MMC_CMD  44
    #define SD_MMC_D0   39
    #define SD_MMC_D1   40
    #define SD_MMC_D2   41
    #define SD_MMC_D3   42
    
    // format file size into human-readable units (B / KB / MB)
    String formatSize(uint64_t bytes) {
      if (bytes < 1024) {
        return String((unsigned long)bytes) + " B";
      } else if (bytes < 1024ULL * 1024ULL) {
        return String(bytes / 1024.0, 2) + " KB";
      } else {
        return String(bytes / (1024.0 * 1024.0), 2) + " MB";
      }
    }
    
    // list files and subdirectories in a clean tree format
    void listDir(fs::FS &fs, const char *dirname, uint8_t levels, String prefix = "") {
      if (prefix == "") {
        Serial.println(dirname);
      }
    
      File root = fs.open(dirname);
      if (!root || !root.isDirectory()) {
        Serial.println(prefix + "|-- [Failed to open directory]");
        return;
      }
    
      File file = root.openNextFile();
      while (file) {
        if (file.isDirectory()) {
          String subPath = file.path();
          Serial.printf("%s|-- [DIR]  %s/\n", prefix.c_str(), file.name());
          file.close();
          if (levels > 0) {
            listDir(fs, subPath.c_str(), levels - 1, prefix + "|   ");
          }
        } else {
          String sizeStr = formatSize(file.size());
          Serial.printf("%s|-- [FILE] %-20s (%s)\n", prefix.c_str(), file.name(), sizeStr.c_str());
          file.close();
        }
        file = root.openNextFile();
      }
      root.close();
    }
    
    // the setup function runs once when you press reset or power the board
    void setup() {
      Serial.begin(115200);
      while (!Serial);
    
      // configure SDMMC pins
      if (!SD_MMC.setPins(SD_MMC_CLK, SD_MMC_CMD, SD_MMC_D0, SD_MMC_D1, SD_MMC_D2, SD_MMC_D3)) {
        Serial.println("SDMMC pin configuration failed!");
        return;
      }
    
      // mount the SD card in 4-bit mode
      if (!SD_MMC.begin("/sdcard", false)) {
        Serial.println("Card Mount Failed! Please check the SD card.");
        return;
      }
    
      // check whether an SD card is attached
      uint8_t cardType = SD_MMC.cardType();
      if (cardType == CARD_NONE) {
        Serial.println("No SD card attached.");
        return;
      }
    
      // get card type name
      const char *typeStr = "UNKNOWN";
      if (cardType == CARD_MMC)       typeStr = "MMC";
      else if (cardType == CARD_SD)   typeStr = "SDSC";
      else if (cardType == CARD_SDHC) typeStr = "SDHC";
    
      // calculate card capacity and space (in MB)
      uint64_t cardSize  = SD_MMC.cardSize() / (1024 * 1024);
      uint64_t totalSize = SD_MMC.totalBytes() / (1024 * 1024);
      uint64_t usedSize  = SD_MMC.usedBytes() / (1024 * 1024);
      uint64_t freeSize  = totalSize - usedSize;
    
      // print formatted SD card information
      Serial.println("\n================ SD Card Information ================");
      Serial.printf("Card Type   : %s\n", typeStr);
      Serial.printf("Card Size   : %llu MB\n", cardSize);
      Serial.printf("Total Space : %llu MB\n", totalSize);
      Serial.printf("Used Space  : %llu MB\n", usedSize);
      Serial.printf("Free Space  : %llu MB\n", freeSize);
      Serial.println("=====================================================\n");
    
      // print formatted directory tree
      Serial.println("================== Directory Tree ===================");
      listDir(SD_MMC, "/", 3);
      Serial.println("=====================================================");
    }
    
    // the loop function runs over and over again forever
    void loop() {
    
    }

Code Explanation
--------------------

Include the header files


.. code-block:: c
    :linenos:
    :dedent:

    #include "FS.h"
    #include "SD_MMC.h"

Define the pins required for the SD card


.. code-block:: c
    :linenos:
    :dedent:

    #define SD_MMC_CLK  43
    #define SD_MMC_CMD  44
    #define SD_MMC_D0   39
    #define SD_MMC_D1   40
    #define SD_MMC_D2   41
    #define SD_MMC_D3   42

Define a function to convert file sizes from bytes to B, KB, or MB


.. code-block:: c
    :linenos:
    :dedent:

    String formatSize(uint64_t bytes) {
      if (bytes < 1024) {
        return String((unsigned long)bytes) + " B";
      } else if (bytes < 1024ULL * 1024ULL) {
        return String(bytes / 1024.0, 2) + " KB";
      } else {
        return String(bytes / (1024.0 * 1024.0), 2) + " MB";
      }
    }

Open the specified path and check whether it is a valid directory


.. code-block:: c
    :linenos:
    :dedent:

    if (prefix == "") {
      Serial.println(dirname);
    }
    
    File root = fs.open(dirname);
    if (!root || !root.isDirectory()) {
      Serial.println(prefix + "|-- [Failed to open directory]");
      return;
    }

Read the directory entries in a loop. If an entry is a directory, recursively list its contents; if it is a file, print its name and formatted size.


.. code-block:: c
    :linenos:
    :dedent:

    File file = root.openNextFile();
    while (file) {
      if (file.isDirectory()) {
       String subPath = file.path();
        Serial.printf("%s|-- [DIR]  %s/\n", prefix.c_str(), file.name());
        file.close();
        if (levels > 0) {
          listDir(fs, subPath.c_str(), levels - 1, prefix + "|   ");
        }
      } else {
        String sizeStr = formatSize(file.size());
        Serial.printf("%s|-- [FILE] %-20s (%s)\n", prefix.c_str(), file.name(), sizeStr.c_str());
        file.close();
      }
      file = root.openNextFile();
    }
    root.close();

Initialize serial communication, configure the SD card pins, and mount the SD card in 4-bit mode


.. code-block:: c
    :linenos:
    :dedent:

    Serial.begin(115200);
    while (!Serial);
    
    // configure SDMMC pins
    if (!SD_MMC.setPins(SD_MMC_CLK, SD_MMC_CMD, SD_MMC_D0, SD_MMC_D1, SD_MMC_D2, SD_MMC_D3)) {
      Serial.println("SDMMC pin configuration failed!");
      return;
    }
    
    // mount the SD card in 4-bit mode
    if (!SD_MMC.begin("/sdcard", false)) {
      Serial.println("Card Mount Failed! Please check the SD card.");
      return;
    }

Check whether an SD card is properly inserted and get its type


.. code-block:: c
    :linenos:
    :dedent:

    uint8_t cardType = SD_MMC.cardType();
    if (cardType == CARD_NONE) {
      Serial.println("No SD card attached.");
      return;
    }
    
    // get card type name
    const char *typeStr = "UNKNOWN";
    if (cardType == CARD_MMC)       typeStr = "MMC";
    else if (cardType == CARD_SD)   typeStr = "SDSC";
    else if (cardType == CARD_SDHC) typeStr = "SDHC";

Read and convert the SD card's physical capacity and file system space, then print the basic information


.. code-block:: c
    :linenos:
    :dedent:

    uint64_t cardSize  = SD_MMC.cardSize() / (1024 * 1024);
    uint64_t totalSize = SD_MMC.totalBytes() / (1024 * 1024);
    uint64_t usedSize  = SD_MMC.usedBytes() / (1024 * 1024);
    uint64_t freeSize  = totalSize - usedSize;
    
    // print formatted SD card information
    Serial.println("\n================ SD Card Information ================");
    Serial.printf("Card Type   : %s\n", typeStr);
    Serial.printf("Card Size   : %llu MB\n", cardSize);
    Serial.printf("Total Space : %llu MB\n", totalSize);
    Serial.printf("Used Space  : %llu MB\n", usedSize);
    Serial.printf("Free Space  : %llu MB\n", freeSize);
    Serial.println("=====================================================\n");

Call the directory listing function to display the root directory and up to three levels of subdirectories in a tree structure


.. code-block:: c
    :linenos:
    :dedent:

    Serial.println("================== Directory Tree ===================");
    listDir(SD_MMC, "/", 3);
    Serial.println("=====================================================");

Upload
--------------------

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/2_PWM/2_PWM_02.png
    :align: center

After the code has been uploaded successfully, the Serial Monitor will display information about the SD card.


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_16.png
    :align: center
    :class: image-border

Project 6.2 Write Data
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
    | (N16R32) | |img98|   |
    | ×1       |           |
    |          |           |
    | |img97|  |           |
    +----------+-----------+

Circuit
====================

Connect the Freenove ESP32-P4 Board to the computer using a USB cable.


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_14.png
    :align: center
    :class: image-border

Insert the SD card into the SD card slot on the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_15.png
    :align: center
    :class: image-border

Sketch
====================

Open the **Sketch_06.2_Write_Data** folder under **Freenove_ESP32_P4_Board\\Sketches** and double-click **Sketch_06.2_Write_Data.ino**.

Sketch_06.2_Write_Data
----------------------

The following is the program code:


.. code-block:: c
    :linenos:
    :dedent:

    #include "FS.h"
    #include "SD_MMC.h"
    
    // SDMMC 4-bit pins matching the Freenove ESP32-P4 schematic
    #define SD_MMC_CLK  43
    #define SD_MMC_CMD  44
    #define SD_MMC_D0   39
    #define SD_MMC_D1   40
    #define SD_MMC_D2   41
    #define SD_MMC_D3   42
    
    // format file size into human-readable units (B / KB / MB)
    String formatSize(uint64_t bytes) {
      if (bytes < 1024) {
        return String((unsigned long)bytes) + " B";
      } else if (bytes < 1024ULL * 1024ULL) {
        return String(bytes / 1024.0, 2) + " KB";
      } else {
        return String(bytes / (1024.0 * 1024.0), 2) + " MB";
      }
    }
    
    // write text content to a specified file path
    void writeFile(fs::FS &fs, const char *path, const char *message) {
      Serial.printf("Writing file: %s\n", path);
    
      File file = fs.open(path, FILE_WRITE);
      if (!file) {
        Serial.println("Failed to open file for writing.");
        return;
      }
    
      if (file.println(message)) {
        Serial.println("File written successfully!");
      } else {
        Serial.println("Write failed!");
      }
      file.close();  // must close the file to save data and update file size
    }
    
    // list files and subdirectories in a clean tree format
    void listDir(fs::FS &fs, const char *dirname, uint8_t levels, String prefix = "") {
      if (prefix == "") {
        Serial.println(dirname);
      }
    
      File root = fs.open(dirname);
      if (!root || !root.isDirectory()) {
        Serial.println(prefix + "|-- [Failed to open directory]");
        return;
      }
    
      File file = root.openNextFile();
      while (file) {
        if (file.isDirectory()) {
          String subPath = file.path();
          Serial.printf("%s|-- [DIR]  %s/\n", prefix.c_str(), file.name());
          file.close();
          if (levels > 0) {
            listDir(fs, subPath.c_str(), levels - 1, prefix + "|   ");
          }
        } else {
          String sizeStr = formatSize(file.size());
          Serial.printf("%s|-- [FILE] %-20s (%s)\n", prefix.c_str(), file.name(), sizeStr.c_str());
          file.close();
        }
        file = root.openNextFile();
      }
      root.close();
    }
    
    // the setup function runs once when you press reset or power the board
    void setup() {
      Serial.begin(115200);
      while (!Serial);
    
      // configure SDMMC pins
      if (!SD_MMC.setPins(SD_MMC_CLK, SD_MMC_CMD, SD_MMC_D0, SD_MMC_D1, SD_MMC_D2, SD_MMC_D3)) {
        Serial.println("SDMMC pin configuration failed!");
        return;
      }
    
      // mount the SD card in 4-bit mode
      if (!SD_MMC.begin("/sdcard", false)) {
        Serial.println("Card Mount Failed! Please check the SD card.");
        return;
      }
    
      // check whether an SD card is attached
      uint8_t cardType = SD_MMC.cardType();
      if (cardType == CARD_NONE) {
        Serial.println("No SD card attached.");
        return;
      }
    
      // get card type name
      const char *typeStr = "UNKNOWN";
      if (cardType == CARD_MMC)       typeStr = "MMC";
      else if (cardType == CARD_SD)   typeStr = "SDSC";
      else if (cardType == CARD_SDHC) typeStr = "SDHC";
    
      // calculate card capacity and space (in MB)
      uint64_t cardSize  = SD_MMC.cardSize() / (1024 * 1024);
      uint64_t totalSize = SD_MMC.totalBytes() / (1024 * 1024);
      uint64_t usedSize  = SD_MMC.usedBytes() / (1024 * 1024);
      uint64_t freeSize  = totalSize - usedSize;
    
      // print formatted SD card information
      Serial.println("\n================ SD Card Information ================");
      Serial.printf("Card Type   : %s\n", typeStr);
      Serial.printf("Card Size   : %llu MB\n", cardSize);
      Serial.printf("Total Space : %llu MB\n", totalSize);
      Serial.printf("Used Space  : %llu MB\n", usedSize);
      Serial.printf("Free Space  : %llu MB\n", freeSize);
      Serial.println("=====================================================\n");
    
      // write Freenove.txt to the root directory
      writeFile(SD_MMC, "/Freenove.txt", "Hello! Freenove ESP32-P4 Board");
    
      // print formatted directory tree
      Serial.println("================== Directory Tree ===================");
      listDir(SD_MMC, "/", 3);
      Serial.println("=====================================================");
    }
    
    // the loop function runs over and over again forever
    void loop() {
    
    }

Code Explanation
--------------------

Write content to a specified file


.. code-block:: c
    :linenos:
    :dedent:

    void writeFile(fs::FS &fs, const char *path, const char *message) {
      Serial.printf("Writing file: %s\n", path);
    
      File file = fs.open(path, FILE_WRITE);
      if (!file) {
        Serial.println("Failed to open file for writing.");
        return;
      }
    
      if (file.println(message)) {
        Serial.println("File written successfully!");
      } else {
        Serial.println("Write failed!");
      }
      file.close();  // must close the file to save data and update file size
    }

Write "Hello! Freenove ESP32-P4 Board" to the Freenove.txt file


.. code-block:: c
    :linenos:
    :dedent:

    writeFile(SD_MMC, "/Freenove.txt", "Hello! Freenove ESP32-P4 Board");

Upload
--------------------

Click **Upload** to upload the code to the Freenove ESP32-P4 Board.


.. image:: ../_static/imgs/2_PWM/2_PWM_02.png
    :align: center

After the code has been uploaded successfully, the Freenove ESP32-P4 Board will write "Hello! Freenove ESP32-P4 Board" to the Freenove.txt file.


.. image:: ../_static/imgs/6_SD_Card/6_SD_Card_17.png
    :align: center


.. |img77| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img78| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
.. |img97| image:: ../_static/imgs/1_LED/1_LED_00.png
.. |img98| image:: ../_static/imgs/1_LED/1_LED_01.png
   :width: 48%
   :class: no-scaled-link
