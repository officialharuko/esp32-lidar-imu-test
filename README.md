# ESP32 LiDAR & MPU-6050 IMU Bench Test (with EasyEDA Schematic)

Bench-test firmware, **EasyEDA Standard Edition schematic**, SVG preview, and LCSC BOM for verifying a **YDLIDAR T-mini Plus (UART2 @ 230,400 baud)** alongside an **MPU-6050 6-axis IMU (I2C @ `0x68`)** on an ESP32.

## Schematic Preview & Explanation

![ESP32 LiDAR & MPU-6050 EasyEDA Schematic](./schematics/lidar_imu_schematic.svg)

- **UART2 Cross-Wiring**: Connects `YDLIDAR TX` -> `GPIO 16 (RX2)` and `YDLIDAR RX` -> `GPIO 17 (TX2)` at `230,400` baud with a `470uF` decoupling capacitor (`C1`) across the 5V motor rail.
- **I2C IMU Bus (`0x68`)**: Connects `MPU-6050` (`SDA`/`SCL`) to `GPIO 21`/`22` at `3.3V` with optional `4.7kΩ` pull-ups (`R1`, `R2`).

## Included Firmware

- **`firmware/i2c_scanner/i2c_scanner.ino`**: Scans `GPIO 21` (SDA) and `GPIO 22` (SCL) to confirm `0x68` (MPU-6050) responds on the I2C bus.
- **`firmware/lidar_imu_test/lidar_imu_test.ino`**: Sends the `0xA5 0x60` start-scan command over `Serial2`, parses `0xAA 0x55` distance packets, and prints synchronized accelerometer + LiDAR readings at `115200` baud.

## Wiring Pinout

| ESP32 Pin | Device Pin | Protocol | Notes |
| --- | --- | --- | --- |
| `GPIO 16` (`RX2`) | LiDAR `TX` | UART2 (`230400` baud) | Cross-wired TX -> RX |
| `GPIO 17` (`TX2`) | LiDAR `RX` | UART2 (`230400` baud) | Cross-wired RX -> TX |
| `GPIO 21` (`SDA`) | MPU-6050 `SDA` | I2C (`3.3V`) | 400 kHz / 100 kHz |
| `GPIO 22` (`SCL`) | MPU-6050 `SCL` | I2C (`3.3V`) | 400 kHz / 100 kHz |
| `5V` / `GND` | LiDAR `5V` / `GND` | Power | Add `470uF` cap (`C1`) near LiDAR |
| `3V3` / `GND` | MPU-6050 `VCC` / `GND` | Power | Keeps I2C bus at `3.3V` |

## EasyEDA Schematic & BOM

- **EasyEDA Source JSON**: [schematics/lidar_imu_easyeda.json](./schematics/lidar_imu_easyeda.json) (`File -> Open -> EasyEDA Source...`)
- **SVG Preview**: [schematics/lidar_imu_schematic.svg](./schematics/lidar_imu_schematic.svg)
- **LCSC BOM**: [schematics/bom_lcsc.csv](./schematics/bom_lcsc.csv)

## Documentation

See [docs/WIRING_AND_TESTING.md](./docs/WIRING_AND_TESTING.md) for I2C verification and UART2 troubleshooting steps.
