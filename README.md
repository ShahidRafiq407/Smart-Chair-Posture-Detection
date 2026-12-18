# Smart Chair Posture Detection System 🪑

### By [SMB Robotics](https://smbrobotic.com)

**Full build guide:** wiring, parts list, firmware notes and bench photos are in the [complete Smart Chair Posture Detection System 🪑 guide on SMB Robotics](https://smbrobotic.com/robotics-build-guides/smart-chair-posture-detection/).

An ESP32-based posture monitoring system that keeps track of how you sit. It uses **4 IR sensors** under the seat to check if you're sitting properly, an **ultrasonic sensor** on the backrest to measure your back posture, and a **buzzer** that alerts you the moment your posture goes bad. All the data gets pushed to **Firebase Firestore** in real-time so you can monitor it from anywhere.

---

## Features

| Feature | Description |
|---------|-------------|
| **Seat Occupancy Detection** | 4 IR sensors detect whether you're sitting on all four corners of the seat |
| **Back Posture Measurement** | Ultrasonic sensor on the backrest measures how far your back is — catches slouching and leaning |
| **Instant Buzzer Alert** | Buzzer goes off immediately when bad posture is detected |
| **Firebase Cloud Sync** | Pushes sensor data to Firestore only when values actually change (saves bandwidth) |
| **WiFi Connectivity** | ESP32 handles WiFi + Firebase out of the box |
| **5-Case Smart Logic** | Distinguishes between empty chair, partial sitting, slouching, leaning back, and perfect posture |
| **Ultrasonic Blind Spot Fix** | Software workaround for a hardware edge case where all IR sensors fire but ultrasonic misses |

---

## Components Required

| # | Component | Qty | Description |
|---|-----------|-----|-------------|
| 1 | ESP32 DevKit V1 | 1 | WiFi-enabled microcontroller |
| 2 | IR Sensor Module (FC-51) | 4 | Seat occupancy — one per quadrant |
| 3 | HC-SR04 Ultrasonic Sensor | 1 | Mounted on backrest for distance |
| 4 | Active Buzzer | 1 | 3.3V buzzer for alerts |
| 5 | Jumper Wires | ~20 | Male-to-Female, Male-to-Male |
| 6 | Breadboard | 1 | For prototyping |
| 7 | USB Micro Cable | 1 | For flashing the ESP32 |
| 8 | Chair | 1 | Mount sensors on seat and backrest |

---

## Circuit Diagram

### Zone 1 — Seat Detection (IR Sensors → ESP32)

```mermaid
flowchart LR
    IR1["IR Sensor 1<br/>(Seat Front-Left)"]
    IR2["IR Sensor 2<br/>(Seat Front-Right)"]
    IR3["IR Sensor 3<br/>(Seat Back-Left)"]
    IR4["IR Sensor 4<br/>(Seat Back-Right)"]
    ESP["ESP32<br/>DevKit V1"]

    IR1 -->|"OUT → GPIO 13"| ESP
    IR2 -->|"OUT → GPIO 12"| ESP
    IR3 -->|"OUT → GPIO 14"| ESP
    IR4 -->|"OUT → GPIO 27"| ESP

    IR1 -..->|"VCC → 3.3V"| ESP
    IR1 -..->|"GND → GND"| ESP

    linkStyle 0 stroke:#e60000,stroke-width:2px
    linkStyle 1 stroke:#00cc66,stroke-width:2px
    linkStyle 2 stroke:#2196F3,stroke-width:2px
    linkStyle 3 stroke:#aa44ff,stroke-width:2px
    linkStyle 4 stroke:#ff8800,stroke-width:2px,stroke-dasharray: 5 5
    linkStyle 5 stroke:#555555,stroke-width:2px,stroke-dasharray: 5 5
```

> All 4 IR sensors share the same **3.3V** and **GND** power rails from the ESP32.

### Zone 2 — Back Posture Sensing (Ultrasonic → ESP32)

```mermaid
flowchart LR
    US["HC-SR04<br/>Ultrasonic Sensor"]
    ESP["ESP32<br/>DevKit V1"]

    US -->|"TRIG ← GPIO 26"| ESP
    US -->|"ECHO → GPIO 25"| ESP
    US -..->|"VCC → 5V (VIN)"| ESP
    US -..->|"GND → GND"| ESP

    linkStyle 0 stroke:#e60000,stroke-width:2px
    linkStyle 1 stroke:#00cc66,stroke-width:2px
    linkStyle 2 stroke:#ff8800,stroke-width:2px,stroke-dasharray: 5 5
    linkStyle 3 stroke:#555555,stroke-width:2px,stroke-dasharray: 5 5
```

### Zone 3 — Alert Output (ESP32 → Buzzer)

```mermaid
flowchart LR
    ESP["ESP32<br/>DevKit V1"]
    BUZ["Active Buzzer<br/>(3.3V)"]

    ESP -->|"GPIO 33 → (+) Positive"| BUZ
    ESP -..->|"GND → (-) Negative"| BUZ

    linkStyle 0 stroke:#e60000,stroke-width:2px
    linkStyle 1 stroke:#555555,stroke-width:2px,stroke-dasharray: 5 5
```

### Zone 4 — Cloud Connectivity (ESP32 → Firebase)

```mermaid
flowchart LR
    ESP["ESP32<br/>DevKit V1"]
    WIFI(("WiFi<br/>Router"))
    FIRE["Firebase<br/>Firestore"]

    ESP -..->|"WiFi Auth"| WIFI
    WIFI -..->|"HTTPS"| FIRE

    linkStyle 0 stroke:#2196F3,stroke-width:3px,stroke-dasharray: 5 5
    linkStyle 1 stroke:#ff6600,stroke-width:3px,stroke-dasharray: 5 5
```

### Full System Overview

```mermaid
flowchart LR
    IR1["IR Sensor 1<br/>(GPIO 13)"]
    IR2["IR Sensor 2<br/>(GPIO 12)"]
    IR3["IR Sensor 3<br/>(GPIO 14)"]
    IR4["IR Sensor 4<br/>(GPIO 27)"]
    US["HC-SR04<br/>(Ultrasonic)"]
    ESP["ESP32<br/>DevKit V1"]
    BUZ["Buzzer<br/>(Alert)"]
    FIRE["Firebase<br/>Firestore"]

    IR1 -->|"OUT → GPIO 13"| ESP
    IR2 -->|"OUT → GPIO 12"| ESP
    IR3 -->|"OUT → GPIO 14"| ESP
    IR4 -->|"OUT → GPIO 27"| ESP
    US -->|"TRIG/ECHO → GPIO 26/25"| ESP
    ESP -->|"GPIO 33"| BUZ
    ESP -..->|"WiFi → Cloud"| FIRE

    linkStyle 0 stroke:#e60000,stroke-width:2px
    linkStyle 1 stroke:#00cc66,stroke-width:2px
    linkStyle 2 stroke:#2196F3,stroke-width:2px
    linkStyle 3 stroke:#aa44ff,stroke-width:2px
    linkStyle 4 stroke:#ff6600,stroke-width:2px
    linkStyle 5 stroke:#ff8800,stroke-width:2px
    linkStyle 6 stroke:#00cc66,stroke-width:3px,stroke-dasharray: 5 5
```

---

## Pin Connections

### IR Sensors (Seat Detection)

| IR Sensor | GPIO Pin | Position on Chair |
|-----------|----------|-------------------|
| IR Sensor 1 | GPIO 13 | Seat Front-Left |
| IR Sensor 2 | GPIO 12 | Seat Front-Right |
| IR Sensor 3 | GPIO 14 | Seat Back-Left |
| IR Sensor 4 | GPIO 27 | Seat Back-Right |
| VCC (all) | 3.3V | Shared power rail |
| GND (all) | GND | Shared ground rail |

### HC-SR04 Ultrasonic Sensor (Back Posture)

| Ultrasonic Pin | ESP32 Pin |
|----------------|-----------|
| TRIG | GPIO 26 |
| ECHO | GPIO 25 |
| VCC | 5V (VIN) |
| GND | GND |

### Active Buzzer (Alert)

| Buzzer Pin | ESP32 Pin |
|------------|-----------|
| (+) Positive | GPIO 33 |
| (-) Negative | GND |

---

## How It Works

### Sensor Placement on Chair

```
          ┌──────────────────┐
          │    BACKREST       │
          │                  │
          │  [HC-SR04] ←──── │ Ultrasonic measures back distance
          │                  │
          ├──────────────────┤
          │                  │
          │  [IR3]    [IR4]  │ Back of seat
          │                  │
          │                  │
          │  [IR1]    [IR2]  │ Front of seat
          │                  │
          └──────────────────┘
               SEAT
```

The idea is simple — the 4 IR sensors tell us *if* someone is sitting, and the ultrasonic tells us *how* they're sitting. If you're slouching forward, the distance from the backrest increases. If you're leaning too far back, the distance drops to almost zero. The sweet spot is somewhere in between.

The ESP32 reads everything, makes a decision, buzzes if needed, and pushes the data to Firebase so you can log or visualize it later.

---

## Posture Detection Logic

### System Flow

```mermaid
flowchart LR
    START(["System Start"]) --> READ["Read 4 IR Sensors<br/>+ Ultrasonic"]
    READ --> COUNT["Count Active<br/>IR Sensors"]
    COUNT --> FIX["Blind Spot Fix:<br/>All IR + No Echo = 1cm"]

    FIX --> C1{"detected == 0<br/>AND dist > 30cm?"}
    C1 -->|"Yes"| EMPTY["EMPTY CHAIR<br/>Buzzer OFF"]

    C1 -->|"No"| C2{"detected < 4?"}
    C2 -->|"Yes"| BAD1["NOT SITTING<br/>PROPERLY<br/>Buzzer ON"]

    C2 -->|"No"| C3{"dist > 7cm?"}
    C3 -->|"Yes"| BAD2["BACK TOO FAR<br/>Slouching<br/>Buzzer ON"]

    C3 -->|"No"| C4{"dist < 2cm?"}
    C4 -->|"Yes"| BAD3["LEANING BACK<br/>Too Close<br/>Buzzer ON"]

    C4 -->|"No"| PERFECT["PERFECT<br/>POSTURE<br/>Buzzer OFF"]

    EMPTY --> SYNC["Sync to Firebase<br/>(if changed)"]
    BAD1 --> SYNC
    BAD2 --> SYNC
    BAD3 --> SYNC
    PERFECT --> SYNC
    SYNC --> READ

    linkStyle 0 stroke:#2196F3,stroke-width:2px
    linkStyle 1 stroke:#2196F3,stroke-width:2px
    linkStyle 2 stroke:#2196F3,stroke-width:2px
    linkStyle 3 stroke:#ff8800,stroke-width:2px
    linkStyle 4 stroke:#00cc66,stroke-width:2px
    linkStyle 5 stroke:#ff8800,stroke-width:2px
    linkStyle 6 stroke:#e60000,stroke-width:2px
    linkStyle 7 stroke:#ff8800,stroke-width:2px
    linkStyle 8 stroke:#e60000,stroke-width:2px
    linkStyle 9 stroke:#ff8800,stroke-width:2px
    linkStyle 10 stroke:#e60000,stroke-width:2px
    linkStyle 11 stroke:#00cc66,stroke-width:2px
    linkStyle 12 stroke:#2196F3,stroke-width:2px
    linkStyle 13 stroke:#e60000,stroke-width:2px
    linkStyle 14 stroke:#e60000,stroke-width:2px
    linkStyle 15 stroke:#e60000,stroke-width:2px
    linkStyle 16 stroke:#00cc66,stroke-width:2px
    linkStyle 17 stroke:#2196F3,stroke-width:2px

    style EMPTY fill:#1565c0,stroke:#0d47a1,color:#fff
    style BAD1 fill:#c62828,stroke:#b71c1c,color:#fff
    style BAD2 fill:#c62828,stroke:#b71c1c,color:#fff
    style BAD3 fill:#c62828,stroke:#b71c1c,color:#fff
    style PERFECT fill:#2e7d32,stroke:#1b5e20,color:#fff
    style SYNC fill:#6a1b9a,stroke:#4a148c,color:#fff
```

### Decision Table

| Case | IR Sensors | Ultrasonic | What's Happening | Buzzer |
|------|-----------|------------|------------------|--------|
| 1 | 0 detected | > 30 cm | Chair is empty — nobody's sitting | OFF |
| 2 | < 4 detected | Any | Person is sitting but not covering all 4 sensors — sitting on one side or edge | ON |
| 3 | All 4 detected | > 7 cm | Back is too far from the backrest — slouching forward | ON |
| 4 | All 4 detected | < 2 cm | Leaning hard against the backrest — basically lying down | ON |
| 5 | All 4 detected | 2–7 cm | Perfect — back is upright, seat is fully occupied | OFF |

---

## Firebase Setup

### 1. Create Firebase Project
1. Head over to [Firebase Console](https://console.firebase.google.com/)
2. Create a new project — name it `chairposture` (or whatever you prefer)
3. Enable **Firestore Database** in test mode

### 2. Get Your API Key
Go to **Project Settings** → **General** → copy the **Web API Key**, then update it in `src/main.cpp`.

### 3. Firestore Document Structure

The ESP32 writes to a single document with this layout:

```
posture_data (collection)
  └── realtime_data (document)
        ├── IR_sensor1_value: boolean
        ├── IR_sensor2_value: boolean
        ├── IR_sensor3_value: boolean
        ├── IR_sensor4_value: boolean
        └── ultrasonic_sensor: integer
```

### 4. Authentication
This project uses **Anonymous Authentication** — no email/password needed. Just enable it:
Firebase Console → **Authentication** → **Sign-in method** → **Anonymous** → Enable.

---

## Installation and Upload

### What You Need
- [PlatformIO](https://platformio.org/install/ide?install=vscode) (VS Code extension) — recommended
- OR [Arduino IDE](https://www.arduino.cc/en/software) v2.x with ESP32 board support
- USB Micro cable

### Steps

1. **Clone the repo**
   ```bash
   git clone https://github.com/SMBRobotics/smart-chair-posture-detection.git
   cd smart-chair-posture-detection
   ```

2. **Open in VS Code** with PlatformIO installed

3. **Update your credentials** in `src/main.cpp`:
   ```cpp
   #define WIFI_SSID "your_wifi_name"
   #define WIFI_PASSWORD "your_wifi_password"
   #define API_KEY "your_firebase_api_key"
   #define FIREBASE_PROJECT_ID "your_project_id"
   ```

4. **Build and Upload** — hit the PlatformIO upload button

5. **Open Serial Monitor** at `115200` baud to see what's happening

---

## Libraries Used

| Library | Version | Notes |
|---------|---------|-------|
| `WiFi.h` | Built-in | Comes with ESP32 platform |
| `Firebase_ESP_Client.h` | ^4.4.14 | Auto-installed by PlatformIO from `platformio.ini` |

If you're using **Arduino IDE** instead, you'll need to:
1. Add ESP32 board support URL in Preferences:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
2. Install **Firebase Arduino Client Library** from Library Manager

---

## Serial Monitor Output

Here's what you'll see when things are working:

```
Connecting to WiFi....
WiFi Connected
Firebase Auth Success
Firebase Ready
[SYSTEM START] Smart Chair Initialized.

IR1: MISS | IR2: MISS | IR3: MISS | IR4: MISS || DIST: 999 cm
-> STATUS: no person sitting on chair

IR1: HIT  | IR2: HIT  | IR3: HIT  | IR4: HIT  || DIST: 5 cm
-> SUCCESS: Person Sitting Perfectly.

IR1: HIT  | IR2: HIT  | IR3: MISS | IR4: HIT  || DIST: 4 cm
-> ALERT: Person NOT Sitting Properly (Missing IR coverage)

IR1: HIT  | IR2: HIT  | IR3: HIT  | IR4: HIT  || DIST: 15 cm
-> ALERT: Back Too Far - Bad Posture Detected!

Posture change detected! Syncing with Firestore...
Firebase Posture Data Synced Successfully
```

---

## Customization

These are the main values you can tweak in the code:

| Parameter | Default | What It Does |
|-----------|---------|-------------|
| `PRESENCE_THRESHOLD` | `30` cm | Distance above this = chair is empty |
| `BAD_POSTURE_THRESHOLD` | `7` cm | Back farther than this = slouching |
| `TOO_CLOSE_THRESHOLD` | `2` cm | Back closer than this = leaning too hard |
| `WIFI_SSID` | `"chair"` | Your WiFi name |
| `WIFI_PASSWORD` | `"12345678"` | Your WiFi password |
| `API_KEY` | — | Your Firebase Web API Key |
| `FIREBASE_PROJECT_ID` | `"chairposture"` | Your Firebase project ID |

**Tip:** The threshold values depend a lot on where exactly you mount the ultrasonic sensor. Start with defaults, sit normally, check the Serial Monitor, and adjust from there.

---

## License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.

---

<div align="center">

### Built by SMB Robotics

Passionate about building smart embedded systems, IoT, and robotics solutions.

[![LinkedIn](https://img.shields.io/badge/LinkedIn-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white)](https://www.linkedin.com/in/shahid407)
[![Facebook](https://img.shields.io/badge/Facebook-1877F2?style=for-the-badge&logo=facebook&logoColor=white)](https://web.facebook.com/smbrobotics)
[![Instagram](https://img.shields.io/badge/Instagram-E4405F?style=for-the-badge&logo=instagram&logoColor=white)](https://www.instagram.com/smbrobotics)

[![Reddit](https://img.shields.io/badge/Reddit-FF4500?style=for-the-badge&logo=reddit&logoColor=white)](https://www.reddit.com/user/SMB_ROBOTICS)
[![YouTube](https://img.shields.io/badge/YouTube-FF0000?style=for-the-badge&logo=youtube&logoColor=white)](https://youtube.com/shahidrafiq407)
[![Website](https://img.shields.io/badge/Website-00C853?style=for-the-badge&logo=google-chrome&logoColor=white)](https://smbrobotic.com)

If this project helped you, consider giving it a ⭐

</div>

[Project overview, pin assignments and setup notes](docs/project-overview.md)

## Built by SMB Robotics

This project was built and tested by [SMB Robotics](https://smbrobotic.com/), an engineering team in Pakistan. Browse more open builds in our [ESP32 project ideas we have actually built](https://smbrobotic.com/esp32-project-ideas/). Need a custom version? See our [custom robotics services](https://smbrobotic.com/custom-robotics-services/) and [custom PCB design services](https://smbrobotic.com/custom-pcb-design-services/).
