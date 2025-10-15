#include <Wire.h>
#include <SPI.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_AMG88xx.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <BluetoothSerial.h>
#include <ArduinoJson.h>

Adafruit_AMG88xx amg;
BluetoothSerial SerialBT;

#define TFT_CS   5
#define TFT_DC   2
#define TFT_RST  4
Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

const char* ssid = "Your_SSID";
const char* password = "Your_PASSWORD";
const char* serverURL = "https://example.com/upload";

float pixels[64];
uint16_t colorMap[64];

uint16_t tempToColor(float temp) {
  if (temp < 25) return tft.color565(0, 0, 255);
  else if (temp < 30) return tft.color565(0, 255, 0);
  else if (temp < 35) return tft.color565(255, 255, 0);
  else return tft.color565(255, 0, 0);
}

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_ThermalCam");
  Wire.begin();
  tft.begin();
  tft.fillScreen(ILI9341_BLACK);

  if (!amg.begin()) {
    Serial.println("AMG8833 not found!");
    while (1);
  }

  WiFi.begin(ssid, password);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.println("Connecting Wi-Fi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    tft.print(".");
  }
  tft.fillScreen(ILI9341_BLACK);
  tft.println("Wi-Fi Connected!");
  Serial.println("Wi-Fi Connected!");
}

void uploadData() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverURL);
    http.addHeader("Content-Type", "application/json");

    StaticJsonDocument<512> doc;
    JsonArray arr = doc.createNestedArray("temps");
    for (int i = 0; i < 64; i++) arr.add(pixels[i]);

    String jsonData;
    serializeJson(doc, jsonData);

    int httpResponseCode = http.POST(jsonData);
    Serial.print("Upload: ");
    Serial.println(httpResponseCode);

    http.end();
  }
}

void loop() {
  amg.readPixels(pixels);
  int boxSize = 30;
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      float temp = pixels[i * 8 + j];
      uint16_t color = tempToColor(temp);
      tft.fillRect(j * boxSize, i * boxSize, boxSize, boxSize, color);
    }
  }

  for (int i = 0; i < 64; i++) {
    SerialBT.print(pixels[i]);
    SerialBT.print(i < 63 ? "," : "\n");
  }

  uploadData();
  delay(2000);
}
