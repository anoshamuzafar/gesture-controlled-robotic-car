/*
  ROBOTIC CAR - ARDUINO NANO (LAPTOP / TRANSMITTER)
  Hardware:
    ESP-01 (AT firmware): ESP TX -> Nano D2
    ESP RX <- Nano D3 through a 3.3V level divider
    ESP VCC/EN(CH_PD) -> regulated 3.3V; common GND

  Laptop connects to Nano by USB.
  Open Serial Monitor at 115200 baud and send:
    F = forward, B = backward, L = left, R = right, S = stop
    0..9 = servo position steps (0..180 degrees)

  Wi-Fi target:
    SSID RobotCar, password 12345678
    TCP server 192.168.4.1:8080

  Set Serial Monitor line ending to "No line ending" or "Newline".
*/

#include <SoftwareSerial.h>

// SoftwareSerial constructor: Arduino RX, Arduino TX
const byte ESP_RX_PIN = 2;  // ESP TX -> D2
const byte ESP_TX_PIN = 3;  // D3 -> ESP RX through level divider
SoftwareSerial esp(ESP_RX_PIN, ESP_TX_PIN);

const char WIFI_NAME[] = "RobotCar";
const char WIFI_PASSWORD[] = "12345678";
const char SERVER_IP[] = "192.168.4.1";
const int SERVER_PORT = 8080;

bool tcpConnected = false;
unsigned long lastConnectAttempt = 0;
String espResponse;

void readESPBriefly(unsigned long durationMs) {
  unsigned long start = millis();
  while (millis() - start < durationMs) {
    while (esp.available()) {
      char c = (char)esp.read();
      if (espResponse.length() < 180) espResponse += c;
      if (espResponse.indexOf("CONNECT") >= 0 ||
          espResponse.indexOf("ALREADY CONNECTED") >= 0) {
        tcpConnected = true;
      }
      if (espResponse.indexOf("WIFI DISCONNECT") >= 0 ||
          espResponse.indexOf("CLOSED") >= 0 ||
          espResponse.indexOf("ERROR") >= 0) {
        tcpConnected = false;
      }
    }
  }
}

void sendAT(const String &command, unsigned long waitMs) {
  espResponse = "";
  esp.println(command);
  readESPBriefly(waitMs);
}

void connectToCar() {
  tcpConnected = false;
  sendAT("AT+CIPSTART=\"TCP\",\"" + String(SERVER_IP) + "\"," +
         String(SERVER_PORT), 2500);

  if (espResponse.indexOf("CONNECT") >= 0 ||
      espResponse.indexOf("ALREADY CONNECTED") >= 0 ||
      espResponse.indexOf("OK") >= 0) {
    tcpConnected = true;
    Serial.println(F("Connected to car."));
  } else {
    Serial.println(F("Car not connected yet; retrying."));
  }
}

void setup() {
  Serial.begin(115200);
  esp.begin(9600);
  delay(1200);

  sendAT("AT", 500);
  sendAT("ATE0", 300);
  sendAT("AT+CWMODE=1", 500);
  sendAT("AT+CWJAP=\"" + String(WIFI_NAME) + "\",\"" +
         String(WIFI_PASSWORD) + "\"", 7000);
  sendAT("AT+CIPMUX=0", 400);

  connectToCar();
  Serial.println(F("Ready. Send F/B/L/R/S or 0-9."));
}

void sendCommand(char command) {
  if (!tcpConnected) {
    connectToCar();
    if (!tcpConnected) return;
  }

  espResponse = "";
  esp.println("AT+CIPSEND=1");
  readESPBriefly(800);

  // ESP-01 single-connection mode expects the payload after the '>' prompt.
  if (espResponse.indexOf('>') >= 0 || espResponse.indexOf("OK") >= 0) {
    esp.write(command);
    readESPBriefly(500);
    Serial.print(F("Sent: "));
    Serial.println(command);
  } else {
    tcpConnected = false;
    Serial.println(F("Send failed; reconnecting on next command."));
  }
}

void loop() {
  while (Serial.available()) {
    char command = (char)Serial.read();
    if (command == '\r' || command == '\n' || command == ' ') continue;

    if ((command >= '0' && command <= '9') ||
        command == 'F' || command == 'B' ||
        command == 'L' || command == 'R' || command == 'S') {
      sendCommand(command);
    } else {
      Serial.println(F("Invalid command. Use F/B/L/R/S or 0-9."));
    }
  }

  // Watch for a dropped Wi-Fi/TCP link.
  while (esp.available()) {
    char c = (char)esp.read();
    if (c == 'C') {
      // The next command will attempt a fresh connection if required.
    }
  }
}
