#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_AMG88xx.h>

Adafruit_AMG88xx amg;
float pixels[64];

void setup() {
  Serial.begin(115200);
  Wire.begin();

  if (!amg.begin()) {
    Serial.println("AMG8833 not found! Check wiring.");
    while (1);
  }

  Serial.println("AMG8833 initialized successfully!");
}

void loop() {
  amg.readPixels(pixels);

  Serial.println("Temperatures:");
  for (int i = 0; i < 64; i++) {
    Serial.print(pixels[i]);
    Serial.print(i < 63 ? ", " : "\n");
  }

  delay(1000);
}
