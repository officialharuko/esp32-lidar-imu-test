# LiDAR & IMU Bench Testing Notes

## Step 1: Verify I2C (`0x68`)

Flash `firmware/i2c_scanner/i2c_scanner.ino` first and confirm `Found I2C device at 0x68` appears in the Serial Monitor (`115200` baud). If missing, swap `SDA`/`SCL` or verify `AD0` is tied to `GND`.

## Step 2: Verify LiDAR UART2 Stream

1. Ensure LiDAR `TX` connects to ESP32 `GPIO 16 (RX2)` and LiDAR `RX` connects to `GPIO 17 (TX2)`.
2. Power the LiDAR motor rail from a stable `5V` source capable of `500mA` startup current with capacitor `C1` (`470uF`) across `5V` and `GND`.
3. Flash `firmware/lidar_imu_test/lidar_imu_test.ino` and observe `Packets` incrementing every `500ms` alongside `MPU6050` acceleration values.
