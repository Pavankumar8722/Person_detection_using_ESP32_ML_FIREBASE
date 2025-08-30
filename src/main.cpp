#include <Arduino.h>  
#include <cstring>
#include <string.h>
#include <esp_system.h>
#include <esp_mac.h>
#include <esp_heap_caps.h>  
#include "configuration.h"
#include <WebServer.h>

float* rgb_buffer = nullptr;

void allocateBuffers() {
    rgb_buffer = (float*) heap_caps_malloc(RGB_BUFFER_WIDTH * RGB_BUFFER_HEIGHT * 3*sizeof(float), MALLOC_CAP_SPIRAM);
    if (!rgb_buffer) {
        Serial.println("Failed to allocate rgb_buffer in PSRAM!");
    }
}

void freeBuffers() {
    if (rgb_buffer) {
        heap_caps_free(rgb_buffer);
        rgb_buffer = nullptr;
    }
}

 WebServer server(80);

void setup() {

  Serial.begin(115200);

  if (psramFound())
   {
    Serial.println("PSRAM is enabled and working!");
    Serial.print("Total PSRAM: ");
    Serial.println(ESP.getPsramSize());
  } 
  else {
    Serial.println("PSRAM not available!");
  }

  ConfigureWiFi();

  ConfigureFirebase();

  InitCameraConfig();

  StartCameraServer();

  allocateBuffers();

}


void loop() {

  float result= 0.0;

  server.handleClient();  

  capture_and_prepare();  

  result = RunPersonDetection(rgb_buffer);

  Serial.print("Person detection result: ");
  Serial.println(result);

  //SendDataToFirebase(result);
}

