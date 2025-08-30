#include <esp_camera.h>
#include <WebServer.h>
#include "configuration.h"

camera_config_t config; 

//Camera configuration function
void InitCameraConfig()
 {
    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer = LEDC_TIMER_0;
    config.pin_d0 = Y2_GPIO_NUM;
    config.pin_d1 = Y3_GPIO_NUM;
    config.pin_d2 = Y4_GPIO_NUM;
    config.pin_d3 = Y5_GPIO_NUM;
    config.pin_d4 = Y6_GPIO_NUM;
    config.pin_d5 = Y7_GPIO_NUM;
    config.pin_d6 = Y8_GPIO_NUM;
    config.pin_d7 = Y9_GPIO_NUM;
    config.pin_xclk = XCLK_GPIO_NUM;
    config.pin_pclk = PCLK_GPIO_NUM;
    config.pin_vsync = VSYNC_GPIO_NUM;
    config.pin_href = HREF_GPIO_NUM;
    config.pin_sscb_sda = SIOD_GPIO_NUM;
    config.pin_sscb_scl = SIOC_GPIO_NUM;
    config.pin_pwdn = PWDN_GPIO_NUM;
    config.pin_reset = RESET_GPIO_NUM;
    config.xclk_freq_hz = 20000000;
    config.pixel_format = PIXFORMAT_JPEG;
    config.frame_size = FRAMESIZE_QVGA;
    config.jpeg_quality = 10;
     config.fb_count = 1;

    
  if (esp_camera_init(&config) != ESP_OK)
   {
    Serial.println("Camera init failed");
    return;
  }
  else 
  {
    Serial.println("Camera init succeeded");
  }
}

// Stream handler
void handle_jpg_stream()
 {
  WiFiClient client = server.client();
  String response = "HTTP/1.1 200 OK\r\n";
  response += "Content-Type: multipart/x-mixed-replace; boundary=frame\r\n\r\n";
  server.sendContent(response);

  while (client.connected())
   {
    camera_fb_t * fb = esp_camera_fb_get();
    if (!fb)
     {
      Serial.println("Camera capture failed");
      return;
    }

    response = "--frame\r\nContent-Type: image/jpeg\r\n\r\n";
    server.sendContent(response);

    client.write(fb->buf, fb->len);
    server.sendContent("\r\n");

    esp_camera_fb_return(fb);
    delay(10);  // Avoid watchdog reset
    if (!client.connected()) break;
  }
}

// Single image handler
void handle_jpg() 
{
  camera_fb_t * fb = esp_camera_fb_get();
  if (!fb) 
  {
    server.send(500, "text/plain", "Camera capture failed");
    return;
  }

  server.sendHeader("Content-Type", "image/jpeg");
  server.sendHeader("Content-Length", String(fb->len));
  server.send(200);
  server.client().write((const char *)fb->buf, fb->len);
  esp_camera_fb_return(fb);
}

void handle_root()
{
  String html = "<h1>ESP32-CAM Stream</h1><br>";
  html += "<img src=\"/stream\" width=\"320\">";
  server.send(200, "text/html", html);
}

// Start the camera web server
void StartCameraServer() 
{
  server.on("/", HTTP_GET, handle_root);
  server.on("/jpg", HTTP_GET, handle_jpg);
  server.on("/stream", HTTP_GET, handle_jpg_stream);
  server.begin();
  Serial.println("Camera server started");
}