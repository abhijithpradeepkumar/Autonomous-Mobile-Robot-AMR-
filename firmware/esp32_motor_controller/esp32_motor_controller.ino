// ESP32 - 4WD USB Serial Motor Controller
// 4 x BTS7960 + 4 x PG36M555

const int FL_RPWM = 25;
const int FL_LPWM = 26;
const int RL_RPWM = 27;
const int RL_LPWM = 14;
const int FR_RPWM = 32;
const int FR_LPWM = 33;
const int RR_RPWM = 18;
const int RR_LPWM = 19;

const int allPins[] = {25, 26, 27, 14, 32, 33, 18, 19};
int motorSpeed = 100;

const int FL_DIR = 1;
const int RL_DIR = 1;
const int FR_DIR = 1;
const int RR_DIR = 1;

unsigned long lastCommandTime = 0;
const unsigned long FAILSAFE_TIMEOUT = 400;
char currentCommand = 'S';

void setMotor(int rpwm, int lpwm, int speed) {
  speed = constrain(speed, -255, 255);
  if (speed > 0) {
    analogWrite(lpwm, 0);
    analogWrite(rpwm, speed);
  } else if (speed < 0) {
    analogWrite(rpwm, 0);
    analogWrite(lpwm, -speed);
  } else {
    analogWrite(rpwm, 0);
    analogWrite(lpwm, 0);
  }
}

void drive(int leftSpeed, int rightSpeed) {
  setMotor(FL_RPWM, FL_LPWM, leftSpeed * FL_DIR);
  setMotor(RL_RPWM, RL_LPWM, leftSpeed * RL_DIR);
  setMotor(FR_RPWM, FR_LPWM, rightSpeed * FR_DIR);
  setMotor(RR_RPWM, RR_LPWM, rightSpeed * RR_DIR);
}

void stopMotors() { drive(0, 0); }

void executeCommand(char cmd) {
  if (cmd != currentCommand) {
    stopMotors();
    if (cmd != 'S') delay(30);
  }

  switch (cmd) {
    case 'F': drive(motorSpeed, motorSpeed); break;
    case 'B': drive(-motorSpeed, -motorSpeed); break;
    case 'L': drive(-motorSpeed, motorSpeed); break;
    case 'R': drive(motorSpeed, -motorSpeed); break;
    case 'S': stopMotors(); break;
    default: return;
  }

  currentCommand = cmd;
  lastCommandTime = millis();
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 8; i++) {
    pinMode(allPins[i], OUTPUT);
    digitalWrite(allPins[i], LOW);
  }
  stopMotors();
  Serial.println("ESP32 MOTOR CONTROLLER READY");
}

void loop() {
  while (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == 'F' || cmd == 'B' || cmd == 'L' || cmd == 'R' || cmd == 'S') {
      executeCommand(cmd);
    }
  }

  if (currentCommand != 'S' &&
      millis() - lastCommandTime >= FAILSAFE_TIMEOUT) {
    stopMotors();
    currentCommand = 'S';
    Serial.println("FAILSAFE: MOTORS STOPPED");
  }
}
