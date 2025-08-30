#include <WiFi.h>
#include "configuration.h"

const char* ssid = "";
const char* password = "";

IPAddress local_IP(192, 168, 1, 5);   
IPAddress gateway(192, 168, 1, 20);
IPAddress subnet(255, 255, 255, 0);

void ConfigureWiFi()
 {
  Serial.begin(115200);

  if (!WiFi.config(local_IP, gateway, subnet)) {
    Serial.println(" STA Failed to configure");
  }

  WiFi.begin(ssid, password);

  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(200);
    Serial.print(".");
  }
  Serial.println("\n WiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

