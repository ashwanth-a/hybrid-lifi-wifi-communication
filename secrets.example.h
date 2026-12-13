// Copy this file to secrets.h and enter your own local network details.
// Do NOT commit secrets.h to GitHub.

#pragma once
#include <Arduino.h>

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// Set this to the receiver ESP32's local IP address.
IPAddress receiverIP(192, 168, 1, 100);
