# Wiring Guide

Schematic is not available yet (built earlier on a classic ESP32 + MPU6050 prototype).

| Component | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| MPU6050 `SDA` | `GPIO 21` (default I2C SDA) | 3.3V logic |
| MPU6050 `SCL` | `GPIO 22` (default I2C SCL) | 3.3V logic |
| MPU6050 `VCC` | `3V3` | Use a stable 3.3V supply to avoid brownouts |
| MPU6050 `GND` | `GND` | Common ground |
| Left Click Touch | `GPIO 4` (`T0`) | Auto-calibrated at startup |
| Right Click Touch | `GPIO 13` (`T4`) | Auto-calibrated at startup |
| Scroll Up Touch | `GPIO 15` (`T3`) | Auto-calibrated at startup |
| Scroll Down Touch | `GPIO 14` (`T6`) | Auto-calibrated at startup |
