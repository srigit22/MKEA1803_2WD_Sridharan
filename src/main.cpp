#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("MKEA1803_2WD_Sridharan: ESP32 Dev Board");
  delay(1000);
  Serial.println("2WD Mobile Robot");
  delay(1000);
  Serial.println("Author: Sridharan");
  delay(1000);
  Serial.println("ESP32 Initialization Complete");
}

void loop() {
  Serial.println("ESP32 is running...");
  delay(1000);
}