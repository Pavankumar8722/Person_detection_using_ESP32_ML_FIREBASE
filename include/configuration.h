#ifndef CONFIGURATION_H
#define CONFIGURATION_H

#include <WebServer.h>
#include <esp_heap_caps.h>  

extern WebServer server;

extern float* rgb_buffer;

// Buffer dimensions
#define RGB_BUFFER_WIDTH  128
#define RGB_BUFFER_HEIGHT 128

//Firebase credentials
 #define M_FIREBASE_HOST "HOST"
 #define M_FIREBASE_AUTH "AUTH"


// ===== Camera Pin Definitions =====
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

void InitCameraConfig();

void StartCameraServer();

void ConfigureWiFi();

void ConfigureFirebase();

void SendDataToFirebase(int result);

float RunPersonDetection(float* input_image);

void capture_and_prepare();

#endif 