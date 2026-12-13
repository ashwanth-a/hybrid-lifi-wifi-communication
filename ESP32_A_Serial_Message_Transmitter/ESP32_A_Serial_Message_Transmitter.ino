#include <WiFi.h>
#include <WiFiUdp.h>
#include "secrets.h"

// -------- Pins --------
#define LED_PIN 25
#define IR_ACK_SENSOR_PIN 34

// Wi-Fi credentials and receiver IP are defined in the local, untracked secrets.h file.

const int RX_PORT = 4210;
const int ACK_PORT = 4211;

// -------- LiFi timing --------
const unsigned long BIT_TIME = 25;
const unsigned long START_TIME = 75;
const unsigned long DARK_GAP = 150;

// -------- IR acknowledgment --------
const unsigned long IR_PULSE_MIN = 60;
const unsigned long IR_PULSE_MAX = 250;
const unsigned long ACK_TIMEOUT = 5000;

WiFiUDP udp;
unsigned long messageID = 0;

// -------- LiFi transmission --------

void sendLiFiByte(byte data) {
  // Start signal
  digitalWrite(LED_PIN, HIGH);
  delay(START_TIME);

  // Send 8 bits, MSB first
  for (int i = 7; i >= 0; i--) {
    digitalWrite(
      LED_PIN,
      ((data >> i) & 1) ? HIGH : LOW
    );

    delay(BIT_TIME);
  }

  digitalWrite(LED_PIN, LOW);
  delay(DARK_GAP);
}

void sendLiFiText(const char* text) {
  while (*text) {
    sendLiFiByte((byte)*text++);
  }

  digitalWrite(LED_PIN, LOW);
}

// -------- Register transmitter --------

void registerTransmitter() {
  udp.beginPacket(receiverIP, RX_PORT);
  udp.print("REGISTER");
  udp.endPacket();
}

// -------- IR acknowledgment detection --------
// Sensor polarity:
// HIGH = IR detected
// LOW  = no IR detected

bool waitForIRAck(unsigned long timeoutMs) {
  unsigned long started = millis();

  // Wait for the sensor to become LOW before measuring a new pulse.
  while (digitalRead(IR_ACK_SENSOR_PIN) == HIGH) {
    if (millis() - started >= timeoutMs) {
      return false;
    }

    delay(1);
  }

  while (millis() - started < timeoutMs) {

    if (digitalRead(IR_ACK_SENSOR_PIN) == HIGH) {

      unsigned long pulseStart = millis();

      while (digitalRead(IR_ACK_SENSOR_PIN) == HIGH &&
             millis() - pulseStart <= IR_PULSE_MAX) {
        delayMicroseconds(100);
      }

      unsigned long pulseDuration = millis() - pulseStart;

      if (digitalRead(IR_ACK_SENSOR_PIN) == LOW &&
          pulseDuration >= IR_PULSE_MIN &&
          pulseDuration <= IR_PULSE_MAX) {

        Serial.print("IR acknowledgment detected: ");
        Serial.print(pulseDuration);
        Serial.println(" ms");

        return true;
      }
    }

    delay(1);
  }

  return false;
}

// -------- Wi-Fi fallback --------

bool sendWiFiFallback(unsigned long id, const char* payload) {
  char packet[128];

  snprintf(
    packet,
    sizeof(packet),
    "WIFI:%lu:%s",
    id,
    payload
  );

  udp.beginPacket(receiverIP, RX_PORT);
  udp.print(packet);

  if (!udp.endPacket()) {
    Serial.println("Wi-Fi packet sending failed");
    return false;
  }

  Serial.println("Wi-Fi fallback sent");

  if (waitForIRAck(ACK_TIMEOUT)) {
    Serial.println("IR acknowledgment received after Wi-Fi fallback");
    return true;
  }

  Serial.println("Wi-Fi IR acknowledgment timeout");
  return false;
}

// -------- Setup --------

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(100);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  pinMode(IR_ACK_SENSOR_PIN, INPUT);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nESP32 A connected!");

  Serial.print("ESP32 A IP: ");
  Serial.println(WiFi.localIP());

  udp.begin(ACK_PORT);

  registerTransmitter();

  Serial.println("LiFi transmitter ready");
  Serial.println("Type a message and press Enter.");
}

// -------- Main loop --------

void loop() {
  if (Serial.available() <= 0) {
    return;
  }

  // Select New Line in Serial Monitor.
  String input = Serial.readStringUntil('\n');
  input.trim();

  if (input.length() == 0) {
    return;
  }

  char payload[64];
  input.toCharArray(payload, sizeof(payload));

  unsigned long id = ++messageID;

  char lifiMessage[96];

  snprintf(
    lifiMessage,
    sizeof(lifiMessage),
    "%lu:%s\n",
    id,
    payload
  );

  Serial.println();
  Serial.print("Message ID: ");
  Serial.println(id);

  Serial.print("Message: ");
  Serial.println(payload);

  registerTransmitter();

  Serial.println("Attempting LiFi transmission...");

  sendLiFiText(lifiMessage);

  if (waitForIRAck(ACK_TIMEOUT)) {
    Serial.println("IR acknowledgment received after LiFi attempt");
  } else {
    Serial.println("LiFi acknowledgment timeout");
    Serial.println("Switching to Wi-Fi fallback...");

    sendWiFiFallback(id, payload);
  }

  Serial.println("Ready. Type another message and press Enter.");
}