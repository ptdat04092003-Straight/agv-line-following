#include <NewPing.h>
#include <Servo.h>
#include <AFMotor.h>

// Định nghĩa chân cho cảm biến siêu âm
#define TRIG_PIN A2
#define ECHO_PIN A3
#define MAX_DIST 50

// Định nghĩa chân cho cảm biến dò line
#define IR_LEFT A0
#define IR_RIGHT A1

// Tốc độ động cơ
#define MOTOR_SPEED 120

// Khởi tạo cảm biến và motor
NewPing sonar(TRIG_PIN, ECHO_PIN, MAX_DIST);
Servo headServo;
AF_DCMotor motorA(1, MOTOR12_1KHZ);
AF_DCMotor motorB(2, MOTOR12_1KHZ);
AF_DCMotor motorC(3, MOTOR34_1KHZ);
AF_DCMotor motorD(4, MOTOR34_1KHZ);

// Biến toàn cục
int frontDist = 0;
int leftScan, rightScan;
bool turnDirection; // true: left, false: right

void setup() {
  Serial.begin(9600);
  pinMode(IR_LEFT, INPUT);
  pinMode(IR_RIGHT, INPUT);

  headServo.attach(10);
  headServo.write(90); // Đặt về giữa

  motorA.setSpeed(MOTOR_SPEED);
  motorB.setSpeed(MOTOR_SPEED);
  motorC.setSpeed(MOTOR_SPEED);
  motorD.setSpeed(MOTOR_SPEED);
}

void loop() {
  int leftIR = digitalRead(IR_LEFT);
  int rightIR = digitalRead(IR_RIGHT);

  if (leftIR == 0 && rightIR == 0) {
    avoidObstacle();
  } else if (leftIR == 0 && rightIR == 1) {
    avoidObstacle();
    moveLeft();
    Serial.println("Rẽ trái");
  } else if (leftIR == 1 && rightIR == 0) {
    avoidObstacle();
    moveRight();
    Serial.println("Rẽ phải");
  } else {
    stopMotors();
  }
}

void avoidObstacle() {
  frontDist = measureDistance();
  if (frontDist <= 15) {
    stopMotors();
    Serial.println("Vật cản phía trước");

    scanLeft();
    scanRight();

    if (rightScan <= leftScan) {
      turnDirection = true;
    } else {
      turnDirection = false;
    }

    handleTurn();
  } else {
    moveForward();
    Serial.println("Đi thẳng");
  }
}

int measureDistance() {
  delay(50);
  int d = sonar.ping_cm();
  return (d == 0) ? 100 : d;
}

void scanLeft() {
  headServo.write(150);
  delay(500);
  leftScan = measureDistance();
  headServo.write(90);
  Serial.print("Trái: ");
  Serial.println(leftScan);
}

void scanRight() {
  headServo.write(30);
  delay(500);
  rightScan = measureDistance();
  headServo.write(90);
  Serial.print("Phải: ");
  Serial.println(rightScan);
}

void handleTurn() {
  if (turnDirection) {
    moveRight();
    delay(700);
    moveForward();
    delay(800);
    moveLeft();
    delay(900);
  } else {
    moveLeft();
    delay(700);
    moveForward();
    delay(800);
    moveRight();
    delay(900);
  }
}

void moveForward() {
  motorA.run(FORWARD);
  motorB.run(FORWARD);
  motorC.run(FORWARD);
  motorD.run(FORWARD);
}

void moveBackward() {
  motorA.run(BACKWARD);
  motorB.run(BACKWARD);
  motorC.run(BACKWARD);
  motorD.run(BACKWARD);
}

void moveLeft() {
  motorA.run(FORWARD);
  motorB.run(FORWARD);
  motorC.run(BACKWARD);
  motorD.run(BACKWARD);
}

void moveRight() {
  motorA.run(BACKWARD);
  motorB.run(BACKWARD);
  motorC.run(FORWARD);
  motorD.run(FORWARD);
}

void stopMotors() {
  motorA.run(RELEASE);
  motorB.run(RELEASE);
  motorC.run(RELEASE);
  motorD.run(RELEASE);
}
