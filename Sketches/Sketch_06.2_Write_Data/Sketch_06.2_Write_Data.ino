/*
* @ File:   Sketch_06.1_Read_Data.ino
* @ Author: [Eason Shen]
* @ Date:   [2026-11-25]
*/

#include "FS.h"
#include "SD_MMC.h"

// SDMMC 4-bit pins matching the Freenove ESP32-P4 schematic
#define SD_VDD_EN      45
#define SD_MMC_CLK     43
#define SD_MMC_CMD     44
#define SD_MMC_D0      39
#define SD_MMC_D1      40
#define SD_MMC_D2      41
#define SD_MMC_D3      42

#define SD_VDD_EN_RESET_MS  100
#define SD_VDD_EN_SETTLE_MS 50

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
  pinMode(SD_VDD_EN, OUTPUT);
  digitalWrite(SD_VDD_EN, HIGH);
  delay(SD_VDD_EN_RESET_MS);
  digitalWrite(SD_VDD_EN, LOW); 
  delay(SD_VDD_EN_SETTLE_MS);       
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