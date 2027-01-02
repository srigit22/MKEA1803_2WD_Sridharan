#include <Arduino.h>
#include <secrets.h>

#define BLYNK_PRINT Serial

#include <BlynkSimpleEsp32.h>
#include <WiFi.h>
#include <WiFiClient.h>

//#define L298N Motor Driver Pin Definitions
#define ENA 25
#define IN1 26
#define IN2 27
#define ENB 14
#define IN3 18
#define IN4 19

//Initial PWM speed for motors
int motorSpeed = 120; // PWM value (0-255) for motor speed control

//Automatic stop after a certain time (in milliseconds)
unsigned long lastCommandTime = 0;
bool moving = false;

//Control individual motors
void setMotor(int en, int in1, int in2, int speed) 
{
  speed = constrain(speed, -255, 255); // Ensure speed is within bounds
  analogWrite(en, 0); // Stop the motor before changing direction
  digitalWrite(in1, speed > 0 ? HIGH : LOW);
  digitalWrite(in2, speed < 0 ? HIGH : LOW);
  analogWrite(en, abs(speed)); // Set speed using PWM
  //moving = true;
}

//Stop all motors
void stopRobot(){
  setMotor(ENA, IN1, IN2, 0);
  setMotor(ENB, IN3, IN4, 0);
  moving = false;
}

//Control both motors
void moveRobot (int left, int right) {
  stopRobot(); // Stop before changing direction
  delay(100); // Short delay to ensure motors stop before changing direction
  setMotor(ENA, IN1, IN2, left);
  setMotor(ENB, IN3, IN4, right);
  lastCommandTime = millis(); // Update the last command time
  moving = true;
}

void forward() {
  moveRobot(motorSpeed, motorSpeed);
}

void backward() {
  moveRobot(-motorSpeed, -motorSpeed);
}

void rotateLeft() {
  moveRobot(-motorSpeed, motorSpeed);
}

void rotateRight() {
  moveRobot(motorSpeed, -motorSpeed);
}

void turnLeft() {
  moveRobot(motorSpeed / 2, motorSpeed);
}

void turnRight() {
  moveRobot(motorSpeed, motorSpeed / 2);
}

void setup() {
  Serial.begin(115200);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  stopRobot(); // Ensure motors are stopped at startup
  Serial.println("ESP32 Initialization Complete");
  delay(2000);
  Serial.println("MKEA1803_2WD_Sridharan: ESP32 Dev Board");
  delay(2000);
  Serial.println("2WD Mobile Robot");
  delay(2000);
  Serial.println("Author: Sridharan");
  delay(2000);
  Serial.println("Motor Driver initialized");
  delay(2000);
  Serial.println("Motor Driver Pin Configuration:");
  Serial.println("Ready to receive commands: w (forward), s (backward), a (left), d (right), q (turn left), e (turn right), x (stop)");
  delay(2000);
  Serial.println("Connecting to Blynk server...");
  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASSWORD);
  delay(2000);
  Serial.println("Connected to Blynk server");
}

void motorcontrolLoop() 
{
  if (Serial.available())
  {
    char command = Serial.read();
    switch (command)
    {
      case 'w':
        forward();
        Serial.println("Moving Forward");
        break;
      case 's':
        backward();
        Serial.println("Moving Backward");
        break;
      case 'a':
        rotateLeft();
        Serial.println("Rotating Left");
        break;
      case 'd':
        rotateRight();
        Serial.println("Rotating Right");
        break;
      case 'q':
        turnLeft();
        Serial.println("Turning Left");
        break;
      case 'e':
        turnRight();
        Serial.println("Turning Right");
        break;
      case 'x':
        stopRobot();
        Serial.println("Stopping Robot");
        break;
      default:
        Serial.println("Invalid Command. Use w, s, a, d, q, e, or x.");
    }
  }
  // Automatic stop after 2 seconds of inactivity
  if (moving && (millis() - lastCommandTime > 2000)) {
    stopRobot();
    Serial.println("Stopping Robot due to inactivity");
  }
}

void loop() {
  Blynk.run();
  motorcontrolLoop();
}