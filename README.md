# Hybrid LiFi–WiFi Communication System

An ESP32-based hybrid wireless communication system integrating Visible Light Communication (LiFi), Infrared (IR) communication, and Wi-Fi backup connectivity.

## 📌 Project Overview

The Hybrid LiFi–WiFi Communication System is a bidirectional wireless communication prototype developed using two ESP32 development boards.

The system uses Visible Light Communication (LiFi) for downlink data transmission and Infrared (IR) communication for uplink data transmission. Wi-Fi is integrated as a backup communication channel to maintain connectivity when the primary optical communication link becomes unavailable.

The ESP32 monitors the communication link and manages the switching between LiFi and Wi-Fi.

## Configure Wi-Fi locally
1. Copy secrets.example.h to secrets.h.
2. Enter your Wi-Fi SSID and password in secrets.h.
3. Set receiverIP to the receiver ESP32's local IP address.
4. Keep secrets.h private. It is excluded by .gitignore.
5. Open each .ino sketch in Arduino IDE and upload it to the corresponding ESP32.

## Requirements
1. ESP32 development boards (Transmitter and Receiver)
2. Arduino IDE
3. Required ESP32 board drivers

## 🎯 Objectives

- Implement bidirectional optical wireless communication.
- Use visible LED light for LiFi downlink transmission.
- Use infrared light for uplink transmission.
- Integrate Wi-Fi as a backup communication channel.
- Implement automatic communication switching using ESP32.
- Explore hybrid wireless communication for indoor environments.

## ⚙️ System Architecture

The system consists of two ESP32 modules.

### 1. Transmitter (ESP32 A)

- Transmits data using a visible LED.
- Receives uplink data through an IR photodetector.
- Supports Wi-Fi backup communication.

### 2. Receiver (ESP32 B)

- Receives downlink data through a photodetector.
- Transmits uplink data using an IR LED.
- Supports Wi-Fi communication as an alternative channel.

### Communication Flow

**Downlink – Visible Light Communication (LiFi)**

ESP32 A → White LED → Optical Channel → Photodetector → ESP32 B

**Uplink – Infrared Communication (IR)**

ESP32 B → IR LED (940 nm) → Infrared Optical Channel → Photodetector → ESP32 A

**Backup Communication – Wi-Fi**

ESP32 A ↔ Wi-Fi ↔ ESP32 B

## 🔧 Hardware Components

| Component | Purpose |
|---|---|
| ESP32 Development Boards (2) | Transmitter and receiver controllers |
| White LED | Visible light downlink transmission |
| IR LED (940 nm) | Infrared uplink transmission |
| BPW34 Photodiode | Optical signal reception |
| LM358 Op-Amp | Signal amplification |
| MOSFET | LED driver control |
| Resistors | Current limiting and circuit configuration |
| Breadboards | Circuit prototyping |
| Jumper Wires | Hardware connections |

## 💻 Software Requirements

- Arduino IDE
- ESP32 Board Package
- C (Arduino Framework)

## 🔄 Working Principle

1. ESP32 A processes the message and transmits data using a visible LED.
2. The visible light signal travels through the optical communication channel.
3. The receiver photodetector detects the signal and passes it to ESP32 B.
4. ESP32 B processes the received downlink data.
5. For uplink communication, ESP32 B transmits data using an infrared LED.
6. The IR signal is detected by the photodetector connected to ESP32 A.
7. ESP32 A processes the received uplink data.
8. Wi-Fi provides an alternative communication channel when the primary optical link becomes unavailable.

## 🌍 Potential Applications

- Smart Classrooms
- Libraries
- Offices
- Hospitals
- Industrial Automation
- Disaster Management
- Secure Indoor Communication

## 🚀 Future Improvements

- Increase optical data transmission speed.
- Improve IR uplink and visible light downlink range.
- Improve receiver sensitivity.
- Implement error detection and correction.
- Optimize automatic LiFi–WiFi switching.
- Develop a compact PCB-based prototype.

## 🔐 Configuration

Wi-Fi credentials and network configuration are stored separately from the main source code.

1. Copy `secrets.example.h` to `secrets.h`.
2. Enter your Wi-Fi SSID and password.
3. Configure the receiver ESP32 IP address.
4. Keep `secrets.h` private. It is excluded through `.gitignore`.

**Never upload actual Wi-Fi credentials or private configuration details to GitHub.**

## 📂 Repository Structure

```text
Hybrid-LiFi-WiFi-Communication/
│
├── ESP32_A_Serial_Message_Transmitter/
│   └── ESP32_A_Serial_Message_Transmitter.ino
│
├── ESP32_B_Serial_Message_Receiver/
│   └── ESP32_B_Serial_Message_Receiver.ino
│
├── images/
│   └── prototype.jpg
│
├── secrets.example.h
├── .gitignore
├── LICENSE
└── README.md
```

### My contribution
### ESP32 Transmitter Development

- Developed the ESP32-based transmitter module.
- Implemented message processing and transmission logic.
- Integrated visible LED-based LiFi downlink communication.
- Worked on Wi-Fi connectivity as part of the hybrid communication system.

## 👥 Project Team & Contributions

This project was collaboratively designed and implemented by a team of six members as part of an academic engineering project.

Each member contributed to different aspects of the system, including hardware development, programming, optical communication, integration, and testing.

### Team Contributions

| Team Member | Contribution |
|---|---|
| Abhishek S | ESP32 Transmitter Development |
| Ashwanth A | ESP32 Receiver Development |
| Abhiram KJ | Visible Light Communication (LiFi) |
| Adwaith P | Infrared (IR) Uplink Communication |
| Anandhu M Nair | Wi-Fi Integration and Automatic Switching |
| Arjun S | Hardware Testing and Documentation |

*Individual responsibilities are listed to acknowledge each member's contribution to the project.*

## 📜 License

This project is licensed under the MIT License.

See the [LICENSE](LICENSE) file for details.

## 🔗 Original Project

This repository represents the collaborative work of the project team.

Team members may showcase the project in their individual portfolios while appropriately acknowledging the original project and the contributions of other team members.
