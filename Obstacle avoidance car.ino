#include <Servo.h>

Servo myServo;

// Ultrasonic Sensor
#define trigPin 9
#define echoPin 10

// Motor Driver
#define IN1 5
#define IN2 4
#define IN3 3
#define IN4 2

long duration;
int distance;

void setup() {

  // Ultrasonic Sensor Pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Motor Driver Pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Servo Setup
  myServo.attach(6);

  // Move servo slowly to center
  for(int pos = 0; pos <= 90; pos++) {

    myServo.write(pos);
    delay(15);
  }

  // Keep servo at center
  myServo.write(90);

  // Wait 5 seconds before starting
  delay(5000);

  Serial.begin(9600);
}

void loop() {

  // Keep sensor facing forward
  myServo.write(90);

  // Read front distance
  distance = getDistance();

  Serial.print("Front Distance: ");
  Serial.println(distance);

  // If path is clear
  if(distance > 30) {

    forward();

  }
  else {

    avoidObstacle();

  }

  delay(50);
}

// =======================
// Obstacle Avoid Function
// =======================

void avoidObstacle() {

  stopRobot();
  delay(300);

  // Move backward slightly
  backward();
  delay(400);

  stopRobot();
  delay(300);

  // Look left
  myServo.write(20);
  delay(500);

  int leftDistance = getDistance();

  Serial.print("Left Distance: ");
  Serial.println(leftDistance);

  // Look right
  myServo.write(160);
  delay(500);

  int rightDistance = getDistance();

  Serial.print("Right Distance: ");
  Serial.println(rightDistance);

  // Return center
  myServo.write(90);
  delay(300);

  // Choose direction
  if(leftDistance > rightDistance) {

    turnLeft();
    delay(600);

  }
  else {

    turnRight();
    delay(600);

  }

  stopRobot();
  delay(200);
}

// =======================
// Distance Function
// =======================

int getDistance() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);

  distance = duration * 0.034 / 2;

  // Ignore bad readings
  if(distance <= 0 || distance > 400) {

    distance = 400;
  }

  return distance;
}

// =======================
// Motor Functions
// =======================

void forward() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopRobot() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void turnLeft() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}