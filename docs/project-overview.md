# Smart Chair Posture Monitor

An ESP32 chair monitor that combines four seat-mounted IR sensors with backrest distance sensing. It uses a buzzer for local feedback and sends changes to Cloud Firestore.

**Stage** · Firmware prototype

## System overview

```mermaid
flowchart TD
    n0["Seat IR and backrest distance sensors"] --> n1["ESP32 state logic"]
    n1["ESP32 state logic"] --> n2["Local buzzer and Firestore updates"]
```

## Project notes

- The firmware distinguishes empty-seat, partial-occupancy and backrest-distance states.
- The cloud update logic publishes on changes in the reported readings.

## Components

| Component | Use | Verified model or detail |
| --- | --- | --- |
| ESP32 DevKit | Sensor and alert controller | PlatformIO esp32dev |
| Four IR modules | Seat contact inputs | FC-51 modules listed in project notes |
| HC-SR04 | Backrest distance | Ultrasonic sensor documented in project notes |
| Active buzzer | Local sound feedback | Module named in project notes |

## Pin assignments

| Board | Signal | Pin | Notes |
| --- | --- | --- | --- |
| ESP32 DevKit (esp32dev) | IR sensor 1 | GPIO13 | Input |
| ESP32 DevKit (esp32dev) | IR sensor 2 | GPIO12 | Input |
| ESP32 DevKit (esp32dev) | IR sensor 3 | GPIO14 | Input |
| ESP32 DevKit (esp32dev) | IR sensor 4 | GPIO27 | Input |
| ESP32 DevKit (esp32dev) | Backrest ultrasonic trigger | GPIO26 | Output |
| ESP32 DevKit (esp32dev) | Backrest ultrasonic echo | GPIO25 | Input |
| ESP32 DevKit (esp32dev) | Buzzer | GPIO33 | Output |

## Setup and verification

1. On a bench setup, cover the four IR sensors individually and verify that occupancy changes are distinguishable.
2. Move a test target in front of the backrest sensor and observe the local buzzer response for the configured states.
3. Use dummy readings in a separate test project to check the Firestore update path if cloud integration is needed.

## Configuration notes

- The pin map reflects the esp32dev firmware and is a firmware assignment table, without power or interface voltage specifications.

## Release notes

- The public bench copy keeps the IR, ultrasonic, and buzzer behavior. It logs changes over serial and omits the original Wi-Fi and Firestore account integration.

## Source files

- [source/reviewed-firmware/platformio.ini](../source/reviewed-firmware/platformio.ini)
- [source/reviewed-firmware/src/main.cpp](../source/reviewed-firmware/src/main.cpp)
