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
