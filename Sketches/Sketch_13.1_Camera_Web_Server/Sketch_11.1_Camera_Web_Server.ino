/*
* @ File:   Sketch_11.1_Camera_Web_Server.ino
* @ Author: [Eason Shen]
* @ Date:   [2026-12-02]
*/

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