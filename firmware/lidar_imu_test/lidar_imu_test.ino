#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;
bool mpuReady = false;

#define RXD2 16
#define TXD2 17
#define LIDAR_BAUD 230400

float lastDistMm = 0.0f;
float lastAngleDeg = 0.0f;
uint32_t validPackets = 0;

void startLidarScan() {
  uint8_t cmd[] = {0xA5, 0x60};
  Serial2.write(cmd, sizeof(cmd));
  Serial2.flush();
}

void parseLidarStream() {
  static uint8_t state = 0;
  static uint8_t buf[128];
  static int idx = 0;

  while (Serial2.available()) {
    uint8_t b = Serial2.read();
    if (state == 0 && b == 0xAA) { state = 1; continue; }
    if (state == 1) {
      if (b == 0x55) { state = 2; idx = 0; continue; }
      state = 0;
      continue;
    }
    if (state == 2) {
      buf[idx++] = b;
      if (idx >= 20) {
        state = 0;
        uint16_t startRaw = buf[2] | (buf[3] << 8);
        uint16_t distRaw = buf[6] | (buf[7] << 8);
        lastAngleDeg = (startRaw >> 1) / 64.0f;
        lastDistMm = distRaw / 4.0f;
        validPackets++;
      }
    }
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  if (mpu.begin(0x68)) {
    mpuReady = true;
    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
    Serial.println("MPU-6050 initialized at 0x68.");
  } else {
    Serial.println("WARNING: MPU-6050 not detected; running LiDAR check only.");
  }

  Serial2.begin(LIDAR_BAUD, SERIAL_8N1, RXD2, TXD2);
  Serial2.setRxBufferSize(1024);
  delay(500);
  startLidarScan();
  Serial.println("YDLIDAR scan command (0xA5 0x60) sent on UART2.");
}

void loop() {
  static uint32_t lastPrint = 0;
  parseLidarStream();

  if (millis() - lastPrint >= 500) {
    lastPrint = millis();
    if (mpuReady) {
      sensors_event_t a, g, temp;
      mpu.getEvent(&a, &g, &temp);
      Serial.printf("[MPU6050] Accel(m/s2): X=%.2f Y=%.2f Z=%.2f | ",
                    a.acceleration.x, a.acceleration.y, a.acceleration.z);
    }
    Serial.printf("[LiDAR] Packets=%lu Angle=%.1f deg Dist=%.1f mm\n",
                  (unsigned long)validPackets, lastAngleDeg, lastDistMm);
  }
}
