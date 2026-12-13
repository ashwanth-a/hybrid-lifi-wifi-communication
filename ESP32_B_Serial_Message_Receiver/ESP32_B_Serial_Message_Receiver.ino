#include <WiFi.h>
#include <WiFiUdp.h>
#include <string.h>
#include <stdlib.h>
#include "secrets.h"

// Wi-Fi credentials are defined in the local, untracked secrets.h file.

const int RX_PORT = 4210;
const int TX_ACK_PORT = 4211;

WiFiUDP udp;

IPAddress transmitterIP;
bool transmitterKnown = false;

// -------- Pins --------
#define SENSOR_PIN 34
#define THRESHOLD 50
#define IR_ACK_LED_PIN 26

// -------- LiFi timing --------
const unsigned long BIT_TIME = 25;
const unsigned long START_TIME = 75;
const unsigned long DARK_GAP = 150;

// -------- LiFi decoder --------
enum LiFiState {
  WAIT_FOR_LIGHT,
  WAIT_FOR_START_END,
  READ_BITS,
  WAIT_FOR_GAP
};

LiFiState state = WAIT_FOR_LIGHT;

unsigned long stateStart = 0;
unsigned long lastBitTime = 0;

byte receivedByte = 0;
int bitsRead = 0;

char message[96];
int messageLength = 0;

// -------- Duplicate handling --------
unsigned long lastDeliveredID = 0;
bool hasDeliveredMessage = false;

// -------- Light detection --------

bool isLight() {
  return analogRead(SENSOR_PIN) > THRESHOLD;
}

// -------- Validate message ID --------

bool isValidID(const char* text) {
  if (text == nullptr || *text == '\0') {
    return false;
  }

  for (const char* p = text; *p != '\0'; p++) {
    if (*p < '0' || *p > '9') {
      return false;
    }
  }

  return true;
}

// -------- IR acknowledgment --------
// GPIO 26 HIGH = IR LED ON
// Three pulses, each 100 ms long.

void sendIRAck() {
  // Allow the transmitter to enter its acknowledgment wait loop.
  delay(300);

  for (int i = 0; i < 3; i++) {
    digitalWrite(IR_ACK_LED_PIN, HIGH);
    delay(100);

    digitalWrite(IR_ACK_LED_PIN, LOW);
    delay(150);
  }

  Serial.println("IR acknowledgment pulses sent\n");
}

// -------- UDP acknowledgment --------

void sendAck(const char* id) {
  if (!transmitterKnown) {
    Serial.println("Transmitter IP unknown");
    return;
  }

  char ack[32];

  snprintf(
    ack,
    sizeof(ack),
    "ACK:%s",
    id
  );

  udp.beginPacket(transmitterIP, TX_ACK_PORT);
  udp.print(ack);

  bool success = udp.endPacket();

  Serial.print(success ? "UDP ACK sent: " : "UDP ACK failed: ");
  Serial.println(ack);
}

// -------- Duplicate handling --------

bool alreadyDelivered(unsigned long id) {
  return hasDeliveredMessage && id == lastDeliveredID;
}

void rememberDelivered(unsigned long id) {
  lastDeliveredID = id;
  hasDeliveredMessage = true;
}

// -------- Process received LiFi message --------

void processLiFiMessage() {
  message[messageLength] = '\0';

  char* separator = strchr(message, ':');

  if (separator == nullptr) {
    Serial.print("Unframed LiFi message: ");
    Serial.println(message);

    messageLength = 0;
    return;
  }

  *separator = '\0';

  char* idText = message;
  const char* payload = separator + 1;

  if (!isValidID(idText)) {
    Serial.println("Invalid LiFi message ID");
    messageLength = 0;
    return;
  }

  unsigned long id = strtoul(idText, nullptr, 10);

  if (alreadyDelivered(id)) {
    Serial.print("Duplicate LiFi message ignored: ID ");
    Serial.println(id);

    sendAck(idText);
    sendIRAck();

    messageLength = 0;
    return;
  }

  Serial.print("LiFi received [ID ");
  Serial.print(id);
  Serial.print("]: ");
  Serial.println(payload);

  rememberDelivered(id);

  sendAck(idText);
  sendIRAck();

  messageLength = 0;
}

// -------- LiFi decoder --------

void processLiFi() {
  unsigned long now = millis();
  bool light = isLight();

  switch (state) {

    case WAIT_FOR_LIGHT:
      if (light) {
        stateStart = now;
        state = WAIT_FOR_START_END;
      }
      break;

    case WAIT_FOR_START_END:
      if (!light) {
        state = WAIT_FOR_LIGHT;
      }
      else if (now - stateStart >= START_TIME) {
        receivedByte = 0;
        bitsRead = 0;
        lastBitTime = now;

        state = READ_BITS;
      }
      break;

    case READ_BITS:
      if (now - lastBitTime >= BIT_TIME) {

        receivedByte <<= 1;

        if (light) {
          receivedByte |= 1;
        }

        bitsRead++;
        lastBitTime = now;

        if (bitsRead >= 8) {

          if (receivedByte == '\n') {
            if (messageLength > 0) {
              processLiFiMessage();
            }
          }
          else if (receivedByte >= 32 &&
                   receivedByte <= 126) {

            if (messageLength < sizeof(message) - 1) {
              message[messageLength++] = (char)receivedByte;
            }
            else {
              Serial.println("LiFi message too long");
              messageLength = 0;
            }
          }
          else {
            messageLength = 0;
          }

          stateStart = millis();
          state = WAIT_FOR_GAP;
        }
      }
      break;

    case WAIT_FOR_GAP:
      if (!light && now - stateStart >= DARK_GAP) {
        state = WAIT_FOR_LIGHT;
      }
      break;
  }
}

// -------- Wi-Fi receiver --------

void processWiFi() {
  int packetSize = udp.parsePacket();

  if (packetSize <= 0) {
    return;
  }

  char packet[256];

  int len = udp.read(packet, sizeof(packet) - 1);

  if (len <= 0) {
    return;
  }

  packet[len] = '\0';

  transmitterIP = udp.remoteIP();
  transmitterKnown = true;

  if (strcmp(packet, "REGISTER") == 0) {
    Serial.print("Transmitter registered: ");
    Serial.println(transmitterIP);
    return;
  }

  if (strncmp(packet, "WIFI:", 5) != 0) {
    Serial.print("Unknown Wi-Fi packet: ");
    Serial.println(packet);
    return;
  }

  char* idText = packet + 5;
  char* separator = strchr(idText, ':');

  if (separator == nullptr) {
    Serial.println("Invalid Wi-Fi message format");
    return;
  }

  *separator = '\0';

  const char* payload = separator + 1;

  if (!isValidID(idText)) {
    Serial.println("Invalid Wi-Fi message ID");
    return;
  }

  unsigned long id = strtoul(idText, nullptr, 10);

  if (alreadyDelivered(id)) {
    Serial.print("Duplicate Wi-Fi message ignored: ID ");
    Serial.println(id);

    sendAck(idText);
    sendIRAck();

    return;
  }

  Serial.print("Wi-Fi fallback received [ID ");
  Serial.print(id);
  Serial.print("]: ");
  Serial.println(payload);

  rememberDelivered(id);

  sendAck(idText);
  sendIRAck();
}

// -------- Setup --------

void setup() {
  Serial.begin(115200);

  analogReadResolution(12);
  pinMode(SENSOR_PIN, INPUT);

  pinMode(IR_ACK_LED_PIN, OUTPUT);
  digitalWrite(IR_ACK_LED_PIN, LOW);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nESP32 B connected!");

  Serial.print("ESP32 B IP: ");
  Serial.println(WiFi.localIP());

  udp.begin(RX_PORT);

  Serial.println("LiFi and Wi-Fi receiver ready");
}

// -------- Main loop --------

void loop() {
  processWiFi();
  processLiFi();
}
