#include <ESP32Servo.h>

/*
 * Computer Vision Robotic Arm Color Sorter
 * Re-structured Arduino code to listen for serial triggers (from Python CV)
 * and actuate TMC2209-driven steppers and SG90 servos to perform a pick/drop operation.
 */

// Step Resolution
const int stepsPerRevolution = 200 * 8; // Assuming 1/8th microstepping on TMC2209

// Pin Definitions - Base Motor (NEMA 17)
const int basestep = 35;
const int basedir = 26;
const int en1 = 25;

// Pin Definitions - Arm Elevating Motor
const int armstep = 32;
const int armdir = 14;
const int en2 = 27;

// Pin Definitions - Extender Motor (Optional)
const int extstep = 33;
const int extdir = 12;
const int en3 = 13;

// Servos (Grippers)
Servo servo1;
Servo servo2;

// Speed configs
int sec = 800; // Microsecond delay between pulses. Lower = faster, but less torque.

void setup() {
  Serial.begin(115200);

  // Configure Stepper Pins
  pinMode(basestep, OUTPUT);
  pinMode(basedir, OUTPUT);
  pinMode(armstep, OUTPUT);
  pinMode(armdir, OUTPUT);
  pinMode(extstep, OUTPUT);
  pinMode(extdir, OUTPUT);
  
  // TMC2209 ENA (Enable) Pins. active LOW.
  pinMode(en1, OUTPUT);
  pinMode(en2, OUTPUT);
  pinMode(en3, OUTPUT);
  digitalWrite(en1, LOW);
  digitalWrite(en2, LOW);
  digitalWrite(en3, LOW);

  // Configure Servos
  servo1.attach(23);
  servo2.attach(22);
  servo1.write(135); // Initial Gripper Idle state
  servo2.write(90);
  
  Serial.println("Robotic Arm Initialized. Waiting for Computer Vision trigger...");
}

void loop() {
  // Check if Python script has sent a trigger
  if (Serial.available() > 0) {
    int receivedData = Serial.parseInt();
    
    // Command '1' means Target Color Detected!
    if (receivedData == 1) {
      Serial.println("Trigger Received! Executing Sorting Sequence...");
      executeSortingSequence();
    }
  }
}

// Custom function pushing specific steps
void stepMotor(int stepPin, int dirPin, int delayTime, bool clockwise, int steps) {
  digitalWrite(dirPin, clockwise ? HIGH : LOW);
  for (int i = 0; i < steps; i++) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(delayTime);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(delayTime);
  }
}

// Hardcoded logic representing the physical pick/swap movement
void executeSortingSequence() {
  // 1. Move Base to target position
  stepMotor(basestep, basedir, sec, false, 200);
  delay(500);
  
  // 2. Open Gripper
  for (int pos = 135; pos >= 0; pos -= 2) {
    servo1.write(pos);
    delay(15);
  }
  delay(500);

  // 3. Close Gripper (Grab Object)
  for (int pos = 0; pos <= 135; pos += 2) {
    servo1.write(pos);
    delay(15);
  }
  delay(500);

  // 4. Move Arm Up and Base to Release point simultaneously (pseudo-parallel)
  for (int i = 0; i < 200; i++) {
    digitalWrite(basedir, LOW);
    digitalWrite(armdir, LOW);
    
    digitalWrite(basestep, HIGH);
    digitalWrite(armstep, HIGH);
    delayMicroseconds(sec);
    
    digitalWrite(basestep, LOW);
    digitalWrite(armstep, LOW);
    delayMicroseconds(sec);
  }
  delay(500);

  // 5. Open Gripper (Release Object)
  for (int pos = 135; pos >= 0; pos -= 2) {
    servo1.write(pos);
    delay(15);
  }
  delay(500);

  // 6. Return Base to Home
  stepMotor(basestep, basedir, sec, true, 200);
  delay(500);
  
  Serial.println("Sequence Complete. Ready for next object.");
}
