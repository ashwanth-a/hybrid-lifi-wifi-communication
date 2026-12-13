# Hybrid LiFi–Wi-Fi ESP32 Communication

This repository contains the ESP32 transmitter and receiver sketches.

## Configure Wi-Fi locally

1. Copy `secrets.example.h` to `secrets.h`.
2. Enter your Wi-Fi SSID and password in `secrets.h`.
3. Set `receiverIP` to the receiver ESP32's local IP address.
4. Keep `secrets.h` private. It is excluded by `.gitignore`.
5. Open each `.ino` sketch in Arduino IDE and upload it to the corresponding ESP32.

Do not publish Wi-Fi credentials, private network details, API keys, or other secrets.

## Requirements

- ESP32 development boards (Transmitter and Receiver)
- Arduino IDE
- Required ESP32 board drivers
