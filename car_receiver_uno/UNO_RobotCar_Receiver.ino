/*
  ROBOTIC CAR - ARDUINO UNO (CAR / RECEIVER)
  Hardware:
    L298N: IN1=D2, IN2=D3, IN3=D4, IN4=D7
    Servo signal: A0
    ESP-01 (AT firmware): ESP TX -> D8, ESP RX <- D9 through a 3.3V level divider
    ESP VCC/EN(CH_PD) -> regulated 3.3V; common GND

  Wireless:
    ESP-01 creates Wi-Fi AP: RobotCar
    Password: 12345678
    TCP server: 192.168.4.1:8080
    Commands: F=forward, B=backward, L=left, R=right, S=stop
    Servo: '0'..'9' sets approximate angle 0..180 degrees

  IMPORTANT:
    The earlier ESP wiring used D2/D3. Those pins now belong to the motors,
    so move the UNO-side ESP serial wires to D8/D9 as documented above.
*/

#include <SoftwareSerial.h>
#include <Servo.h>

const byte IN1 = 2;
const byte IN2 = 3;
const byte IN3 = 4;
const byte IN4 = 7;

const byte SERVO_PIN = A0;

// SoftwareSerial constructor: Arduino RX, Arduino TX
const byte ESP_RX_PIN = 8;  // ESP TX -> D8
const byte ESP_TX_PIN = 9;  // D9 -> ESP RX through level divider
SoftwareSerial esp(ESP_RX_PIN, ESP_TX_PIN);

Servo gripperServo;

String espLine;
bool readingIpdPayload = false;
bool waitingForPayload = false;

void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

void forwardCar() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void backwardCar() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void turnLeft() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void turnRight() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void handleCommand(char command) {
  switch (command) {
    case 'F': forwardCar(); break;
    case 'B': backwardCar(); break;
    case 'L': turnLeft(); break;
    case 'R': turnRight(); break;
    case 'S': stopMotors(); break;
    case '0': gripperServo.write(0); break;
    case '1': gripperServo.write(20); break;
    case '2': gripperServo.write(40); break;
    case '3': gripperServo.write(60); break;
    case '4': gripperServo.write(80); break;
    case '5': gripperServo.write(100); break;
    case '6': gripperServo.write(120); break;
    case '7': gripperServo.write(140); break;
    case '8': gripperServo.write(160); break;
    case '9': gripperServo.write(180); break;
    default: break;
  }
}

void sendAT(const __FlashStringHelper *command, unsigned long waitMs) {
  esp.println(command);
  unsigned long start = millis();
  while (millis() - start < waitMs) {
    while (esp.available()) esp.read();
  }
}

void configureESP() {
  esp.listen();
  sendAT(F("AT"), 500);
  sendAT(F("ATE0"), 300);
  sendAT(F("AT+CWMODE=2"), 500);
  sendAT(F("AT+CWSAP=\"RobotCar\",\"12345678\",6,3"), 1200);
  sendAT(F("AT+CIPMUX=1"), 400);
  sendAT(F("AT+CIPSERVER=1,8080"), 500);
  sendAT(F("AT+CIPSTO=0"), 300);
}

void readESP() {
  while (esp.available()) {
    char c = (char)esp.read();

    if (waitingForPayload) {
      waitingForPayload = false;
      handleCommand(c);
      continue;
    }

    // ESP-01 AT firmware sends incoming TCP data as: +IPD,<id>,<len>:<data>
    if (c == ':') {
      if (espLine.indexOf("+IPD,") >= 0) {
        waitingForPayload = true;
      }
      espLine = "";
    } else if (c == '\n' || c == '\r') {
      espLine = "";
    } else {
      if (espLine.length() < 50) espLine += c;
      else espLine = "";
    }
  }
}

void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  stopMotors();

  gripperServo.attach(SERVO_PIN);
  gripperServo.write(90);

  Serial.begin(9600);
  esp.begin(9600);
  delay(1500);
  configureESP();
  Serial.println(F("Robot car receiver ready. Wi-Fi: RobotCar"));
}

void loop() {
  readESP();
}
