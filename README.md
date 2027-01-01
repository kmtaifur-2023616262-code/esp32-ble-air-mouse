# ESP32 BLE Air Mouse (Touch Controls)

A wireless Bluetooth Low Energy (BLE) air mouse built with a classic ESP32, an MPU6050 6-axis IMU, and four capacitive touch pins for cursor control, clicking, and scrolling.

## Features
- Gyroscope-based cursor movement (`gyroZ` for X, `gyroX` for Y) with deadzone filtering
- Startup auto-calibration for capacitive touch pins (80% of baseline)
- BLE HID mouse support (`BleMouse`) with periodic re-advertising when disconnected
- Serial debug hooks for raw touch readings

## Hardware
- ESP32 DevKit (classic ESP32 with touch-capable GPIOs)
- MPU6050 IMU module
- 4x capacitive touch pads/wires on `GPIO 4`, `GPIO 13`, `GPIO 15`, `GPIO 14`

- ESP32 DevKit (classic ESP32 with touch-capable GPIOs)
- MPU6050 IMU module


| ESP32 DevKit | MPU6050 Module |
| :---: | :---: |
| ![ESP32 DevKit](ESP32S_38Pin_Development_Board.webp) | ![MPU6050](6axis.webp) |


See [docs/wiring.md](docs/wiring.md) for pin connections (schematic not yet archived).

## Software & Libraries
- Arduino IDE (tested with ESP32 Arduino core v2.x)
- `ESP32-BLE-Mouse` (`BleMouse.h`)
- `Adafruit MPU6050` & `Adafruit Unified Sensor`

## Known Limitations / Notes
- Touch baseline calibration runs for ~0.5s per pin at boot—keep pads untouched during startup.
- `bleMouse.press()` / `release()` and scroll events run every loop tick without debouncing or rate limiting.
- BLE advertising restart behavior should be verified against your target ESP32 core version.
