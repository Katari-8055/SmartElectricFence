# 🛡️ Smart Electric Fence Security System

[![React Native](https://img.shields.io/badge/React_Native-20232A?style=for-the-badge&logo=react&logoColor=61DAFB)](https://reactnative.dev/)
[![Expo](https://img.shields.io/badge/Expo-000020?style=for-the-badge&logo=expo&logoColor=white)](https://expo.dev/)
[![Node.js](https://img.shields.io/badge/Node.js-339933?style=for-the-badge&logo=nodedotjs&logoColor=white)](https://nodejs.org/)
[![Arduino](https://img.shields.io/badge/Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)](https://www.arduino.cc/)

A premium, high-fidelity IoT security solution designed for rural and agricultural perimeter protection. This system combines low-latency ESP32 hardware monitoring with a modern React Native dashboard to provide active, intelligent safety guards.

---

## 📖 Overview

The **Smart Electric Fence** system transforms passive boundaries into active security nodes. By monitoring analog voltage fluctuations (wire cuts) and physical vibrations (tampered fences), the system provides instant alerts and remote control capabilities.

### 🌟 Key Features
- **Real-time Monitoring**: Millisecond-level sampling of fence integrity and vibration anomalies.
- **Dual Alert Protocol**: On-device physical siren (Buzzer) and visual LED indicator, mirrored in the mobile app.
- **Remote Reset**: Instantly silence sirens from the mobile dashboard once a threat is acknowledged.
- **Hybrid Connectivity**:
  - **WiFi Engine**: ESP32 standalone web server for local network environments.
  - **Serial Proxy**: Node.js bridge for reliable USB-to-HTTP communication.

---

## 🏗️ System Architecture

```mermaid
graph TD
    A[Fence Wire Loop] -->|Analog Input| B(ESP32 Microcontroller)
    C[HW-072 Vibration Sensor] -->|Digital Input| B
    B -->|Serial/JSON| D{Communication Mode}
    D -->|Direct WiFi| E[Mobile Dashboard]
    D -->|USB Serial| F[Node.js Bridge]
    F -->|HTTP API| E
    E -->|Command: RESET| B
    B -->|Control| G[Siren / Buzzer]
    B -->|Control| H[Alarm LED]
```

---

## 📱 Mobile Application Experience

The high-fidelity Expo application is divided into four primary modules:

1. **📊 Dashboard**: The central hub for real-time status. Featuring dynamic glassmorphism cards that shift color based on threat levels (SAFE vs. ALERT).
2. **🏗️ Architecture**: An interactive system core view explaining the data Flow between the analog loop, ESP32 gateway, and the React Native frontend.
3. **👁️ Project Vision**: A detailed showcase of "Why It Matters," highlighting the transition from passive to active security and the three-stage logic (Sense → Understand → Respond).
4. **⚙️ Settings**: Advanced configuration for IP targeting, bridge selection, and system recalibration.

---

## 💻 Tech Stack

- **Hardware**: ESP32 (DOIT DevKit V1), HW-072 Vibration Sensor.
- **Firmware**: C++ (Arduino Core) with JSON-serialized state transmission.
- **Backend**: Node.js Proxy with `serialport` and `ReadlineParser`.
- **Mobile app**: React Native (Expo), TypeScript, `expo-linear-gradient` for premium UI, `Ionicons`.

---

## 🚀 Getting Started

### 1. Hardware Assembly
| Component | ESP32 Pin | Logic |
|-----------|-----------|-------|
| Fence Wire | GPIO 34 | Analog Read |
| Vib Sensor | GPIO 27 | Digital Input |
| Alarm LED | GPIO 25 | Output |
| Buzzer | GPIO 26 | Output |

### 2. Flash Firmware
Flash either `ESP32_WiFi_Server.ino` (network) or `ESP32_Serial_JSON.ino` (local bridge) using the Arduino IDE.

### 3. Launch the Bridge (Optional)
```bash
cd serial-bridge
npm install
node server.js
```

### 4. Run the Dashboard
```bash
cd security-app
npm install
npx expo start
```

---

## 🗺️ Roadmap & Future Scope
- [ ] **Cloud Integration**: Sync local logs to Firebase/AWS for longitudinal analysis.
- [ ] **AI-Powered Analysis**: ML models to differentiate wildlife movement from human tampering.
- [ ] **IP67 Robustness**: Custom encasings for severe weather deployment.
- [ ] **CCTV Sync**: Automatic camera trigger protocols on fence breach.

---

## 📄 License
Distributed under the MIT License. See `LICENSE` for more information.

## 🤝 Credits

- **Software & UI/UX**: Developed with ❤️ by **Katari**
- **Hardware Assembly**: Electrical components assembled by **Balram Dhaker** & **Manjeet**
