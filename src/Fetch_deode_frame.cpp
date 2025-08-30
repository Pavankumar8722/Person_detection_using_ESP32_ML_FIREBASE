#include <WiFi.h>
#include <HTTPClient.h>
#include "TJpg_Decoder.h"
#include "configuration.h"

#define CAMERA_URL " http://"


// JPEG decoder callback
bool tjpg_decoder_callback(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t* bitmap) 
{
    for (int i = 0; i < w; i++)
     {
        uint16_t pixel = bitmap[i];
        uint8_t r = (pixel >> 11) & 0x1F;
        uint8_t g = (pixel >> 5) & 0x3F;
        uint8_t b = pixel & 0x1F;

        // Expand 5/6 bits to 8 bits
        r <<= 3; 
        g <<= 2; 
        b <<= 3;

        int idx = ((y * 128) + x + i) * 3;
        rgb_buffer[idx + 0] = r / 255.0f; 
        rgb_buffer[idx + 1] = g / 255.0f;
        rgb_buffer[idx + 2] = b / 255.0f;
    }
    return true;
}

// Fetch JPEG frame from ESP32-CAM
bool fetch_frame(const char* url, uint8_t* buf, size_t &out_len)
 {
    HTTPClient http;
    http.begin(url);
    int httpCode = http.GET();

    if (httpCode == HTTP_CODE_OK)
     {
        out_len = http.getSize();
        WiFiClient *stream = http.getStreamPtr();
        int len = out_len;

        int index = 0;
        while (http.connected() && (len > 0))
         {
            size_t available = stream->available();
            if (available) 
            {
                int c = stream->readBytes(&buf[index], available);
                index += c;
                len -= c;
            }
        }
        out_len = index;   
        http.end();
        return true;
    } 
    else 
    {
        http.end();
        return false;
    }
}


// Capture and prepare RGB buffer
void capture_and_prepare() 
{
    static uint8_t jpeg_buf[1024 * 64];
    size_t jpeg_len = 0;

    if (!fetch_frame(CAMERA_URL, jpeg_buf, jpeg_len))
     {
        Serial.println("Failed to fetch frame");
        return;
    }

    TJpgDec.setJpgScale(1); 
    TJpgDec.setCallback(tjpg_decoder_callback);
    TJpgDec.drawJpg(0, 0, jpeg_buf, jpeg_len); 
}



