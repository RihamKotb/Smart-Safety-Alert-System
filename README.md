# Smart Safety & Alert System – IoT Museum Protection

![ESP32](https://img.shields.io/badge/ESP32-000000?style=for-the-badge&logo=espressif&logoColor=white)
![Blynk](https://img.shields.io/badge/Blynk-00BFFF?style=for-the-badge&logo=blynk&logoColor=white)
![WiFi](https://img.shields.io/badge/WiFi-4B0082?style=for-the-badge&logo=wifi&logoColor=white)

---

## 📖 Project Overview

This is an **IoT-based Smart Safety & Alert System** developed using an **ESP32** microcontroller with **Blynk** integration for remote monitoring and control. The system is designed to protect valuable museum artifacts by detecting:

- 🔥 **Fire** (Flame Sensor)
- 🚶 **Motion** (PIR Sensor)
- 🚧 **Obstacle** (Obstacle Sensor)

When a danger is detected, the system activates an **LED** and/or **buzzer** and sends a **real-time notification** to the Blynk mobile app.

---

## 🛠️ Components Used

| **Component** | **Purpose** |
| :--- | :--- |
| ESP32 Microcontroller | Main processor with Wi-Fi capability |
| Flame Sensor | Detects fire (digital output) |
| PIR Motion Sensor | Detects movement (digital output) |
| Obstacle Sensor | Detects objects in front (digital output) |
| LED | Visual alert indicator |
| Buzzer | Audible alert indicator |
| Breadboard & Jumper Wires | For circuit connections |

---

## 🌐 Blynk Integration

The system uses **Blynk IoT platform** to send real-time alerts to a mobile app:

| **Alert Type** | **Blynk Virtual Pin** |
| :--- | :--- |
| Fire Alert | V2 |
| Motion Alert | V3 |
| Obstacle Alert | V4 |

---

## 🔌 Circuit Diagram


![Circuit Diagram](circuit.jpeg)

---
## 🙋‍♀️ Author

**Riham Kotb**
- **GitHub:** [https://github.com/RihamKotb](https://github.com/RihamKotb/BookStore-Management-System/new/main?filename=README.md)
- **LinkedIn:** [https://www.linkedin.com/in/riham-kotb-856382334/](https://www.linkedin.com/in/riham-kotb-856382334?utm_source=share_via&utm_content=profile&utm_medium=member_android)
- **Email:** riham3931@gmail.com


## 💻 Code Explanation

The code reads all sensors and responds based on priority:

```cpp
// Read sensors
int fireVal = digitalRead(flamePin);
int motionVal = digitalRead(motionPin);
int obstacleVal = digitalRead(obstaclePin);

// Fire detection (highest priority)
if (fireVal == LOW) {
  digitalWrite(buzzerPin, HIGH);
  digitalWrite(ledPin, HIGH);
  Blynk.virtualWrite(V2, 1); // Send alert to Blynk
}
// Motion detection
else if (motionVal == HIGH) {
  digitalWrite(ledPin, HIGH);
  Blynk.virtualWrite(V3, 1); // Send alert to Blynk
}
// Obstacle detection
else if (obstacleVal == LOW) {
  while(obstacleVal == LOW) {
    digitalWrite(buzzerPin, HIGH);
    Blynk.virtualWrite(V4, 1); // Send alert to Blynk
  }
}
