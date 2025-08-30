#include <WiFi.h>
#include "configuration.h"

const char* ssid = "";
const char* password = "";

IPAddress local_IP(0,0,0,0);   
IPAddress gateway(0,0,0,0);
IPAddress subnet(0,0,0,0);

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

