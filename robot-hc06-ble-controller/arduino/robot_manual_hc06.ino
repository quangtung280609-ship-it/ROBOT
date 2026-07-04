#include <SoftwareSerial.h>

// HC-06 / BLE UART
// Arduino RX D8 <- Module TX
// Arduino TX D9 -> Module RX qua chia áp nếu module RX chỉ chịu 3.3V
SoftwareSerial BT(8, 9);

// BTS7960 Motor 1
#define BTS1_LPWM 2
#define BTS1_RPWM 3

// BTS7960 Motor 2
#define BTS2_LPWM 4
#define BTS2_RPWM 5

// Relay
#define RELAY1 6
#define RELAY2 7

int speedMotor = 180;

bool relayActiveLow = true;
bool runRobot = true;

char currentCommand = 'S';

// ====================
// Motor Functions
// ====================

void forward() {
  analogWrite(BTS1_RPWM, speedMotor);
  analogWrite(BTS1_LPWM, 0);

  analogWrite(BTS2_RPWM, speedMotor);
  analogWrite(BTS2_LPWM, 0);
}

void backward() {
  analogWrite(BTS1_RPWM, 0);
  analogWrite(BTS1_LPWM, speedMotor);

  analogWrite(BTS2_RPWM, 0);
  analogWrite(BTS2_LPWM, speedMotor);
}

void turnLeft() {
  analogWrite(BTS1_RPWM, 0);
  analogWrite(BTS1_LPWM, speedMotor);

  analogWrite(BTS2_RPWM, speedMotor);
  analogWrite(BTS2_LPWM, 0);
}

void turnRight() {
  analogWrite(BTS1_RPWM, speedMotor);
  analogWrite(BTS1_LPWM, 0);

  analogWrite(BTS2_RPWM, 0);
  analogWrite(BTS2_LPWM, speedMotor);
}

void stopMotor() {
  analogWrite(BTS1_RPWM, 0);
  analogWrite(BTS1_LPWM, 0);

  analogWrite(BTS2_RPWM, 0);
  analogWrite(BTS2_LPWM, 0);
}

// ====================
// Relay Functions
// ====================

void relayOn(int pin) {
  digitalWrite(pin, relayActiveLow ? LOW : HIGH);
}

void relayOff(int pin) {
  digitalWrite(pin, relayActiveLow ? HIGH : LOW);
}

// ====================
// Manual Command
// ====================

void runManualCommand(char cmd) {
  if (!runRobot) {
    stopMotor();
    return;
  }

  if (cmd == 'G' || cmd == 'F') {
    forward();
    Serial.println("Forward");
    BT.println("Forward");
  }
  else if (cmd == 'H' || cmd == 'B') {
    backward();
    Serial.println("Backward");
    BT.println("Backward");
  }
  else if (cmd == 'I' || cmd == 'L') {
    turnLeft();
    Serial.println("Left");
    BT.println("Left");
  }
  else if (cmd == 'J' || cmd == 'R') {
    turnRight();
    Serial.println("Right");
    BT.println("Right");
  }
  else if (cmd == 'K' || cmd == 'S') {
    stopMotor();
    Serial.println("Stop");
    BT.println("Stop");
  }
}

void processCommand(char cmd) {
  if (cmd == '\n' || cmd == '\r') {
    return;
  }

  Serial.print("Received: ");
  Serial.println(cmd);

  if (cmd == 'G' || cmd == 'F' ||
      cmd == 'H' || cmd == 'B' ||
      cmd == 'I' || cmd == 'L' ||
      cmd == 'J' || cmd == 'R' ||
      cmd == 'K' || cmd == 'S') {

    currentCommand = cmd;
    runManualCommand(cmd);
  }

  else if (cmd == '0') {
    runRobot = false;
    currentCommand = 'S';
    stopMotor();

    Serial.println("Robot Locked");
    BT.println("Robot Locked");
  }

  else if (cmd == '1') {
    runRobot = true;

    Serial.println("Robot Enabled");
    BT.println("Robot Enabled");
  }

  else if (cmd == '2' || cmd == '+') {
    speedMotor += 20;
    if (speedMotor > 255) speedMotor = 255;

    Serial.print("Speed = ");
    Serial.println(speedMotor);

    BT.print("Speed = ");
    BT.println(speedMotor);

    runManualCommand(currentCommand);
  }

  else if (cmd == '3' || cmd == '-') {
    speedMotor -= 20;
    if (speedMotor < 0) speedMotor = 0;

    Serial.print("Speed = ");
    Serial.println(speedMotor);

    BT.print("Speed = ");
    BT.println(speedMotor);

    runManualCommand(currentCommand);
  }

  else if (cmd == '4') {
    speedMotor = 255;

    Serial.print("Speed = ");
    Serial.println(speedMotor);

    BT.print("Speed = ");
    BT.println(speedMotor);

    runManualCommand(currentCommand);
  }

  else if (cmd == '5') {
    relayOn(RELAY1);
    Serial.println("Relay 1 ON");
    BT.println("Relay 1 ON");
  }

  else if (cmd == '7') {
    relayOff(RELAY1);
    Serial.println("Relay 1 OFF");
    BT.println("Relay 1 OFF");
  }

  else if (cmd == '8') {
    relayOn(RELAY2);
    Serial.println("Relay 2 ON");
    BT.println("Relay 2 ON");
  }

  else if (cmd == '9') {
    relayOff(RELAY2);
    Serial.println("Relay 2 OFF");
    BT.println("Relay 2 OFF");
  }

  // Đã bỏ chế độ tự động. Nếu app gửi A thì robot dừng.
  else if (cmd == 'A') {
    stopMotor();
    Serial.println("Automatic mode removed");
    BT.println("Automatic mode removed");
  }

  else {
    Serial.println("Unknown command");
    BT.println("Unknown command");
  }
}

void setup() {
  Serial.begin(9600);
  BT.begin(9600);

  pinMode(BTS1_LPWM, OUTPUT);
  pinMode(BTS1_RPWM, OUTPUT);
  pinMode(BTS2_LPWM, OUTPUT);
  pinMode(BTS2_RPWM, OUTPUT);

  pinMode(RELAY1, OUTPUT);
  pinMode(RELAY2, OUTPUT);

  stopMotor();
  relayOff(RELAY1);
  relayOff(RELAY2);

  Serial.println("Robot Ready - Manual Bluetooth Mode");
  BT.println("Robot Ready - Manual Bluetooth Mode");
}

void loop() {
  if (BT.available()) {
    char cmd = BT.read();
    processCommand(cmd);
  }

  // Không có chế độ tự chạy.
  // Robot chỉ chạy khi nhận lệnh từ Bluetooth/Web/App.
}
