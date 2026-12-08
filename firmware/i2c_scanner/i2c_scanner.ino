#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22); // SDA = GPIO 21, SCL = GPIO 22
  Serial.println("--- ESP32 I2C Bus Scanner ---");
}

void loop() {
  byte count = 0;
  Serial.println("Scanning I2C bus (GPIO 21 SDA / GPIO 22 SCL)...");
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.printf("Found I2C device at 0x%02X\n", addr);
      count++;
    }
  }
  if (count == 0) {
    Serial.println("No I2C devices found.");
  }
  delay(2000);
}
