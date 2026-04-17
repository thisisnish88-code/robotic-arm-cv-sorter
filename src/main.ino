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
    
    if (receivedData == 1) {
      Serial.println("Red Target Received! Executing Bin 1 Routine...");
      executeSortingSequence(1);
    }
    else if (receivedData == 2) {
      Serial.println("Blue Target Received! Executing Bin 2 Routine...");
      executeSortingSequence(2);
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

// Deterministic spatial routing for pick and place
void executeSortingSequence(int destinationBin) {
  // 1. Move Base to center pick position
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

  // 4. Move Arm Up and Base to specific Bin Drop point simultaneously
  for (int i = 0; i < 200; i++) {
    // If routing to Bin 1 (Red), go left. If Bin 2 (Blue), go right.
    if (destinationBin == 1) {
      digitalWrite(basedir, LOW);
    } else {
      digitalWrite(basedir, HIGH); 
    }
    digitalWrite(armdir, LOW); // Arm travels up
    
    digitalWrite(basestep, HIGH);
    digitalWrite(armstep, HIGH);
    delayMicroseconds(sec);
    
    digitalWrite(basestep, LOW);
    digitalWrite(armstep, LOW);
    delayMicroseconds(sec);
  }
  delay(500);

  // 5. Open Gripper (Release Object into correct bin)
  for (int pos = 135; pos >= 0; pos -= 2) {
    servo1.write(pos);
    delay(15);
  }
  delay(500);

  // 6. Return Base and Arm to Home via deterministic reverse kinematic route
  for (int i = 0; i < 200; i++) {
    if (destinationBin == 1) {
      digitalWrite(basedir, HIGH); // Reverse left
    } else {
      digitalWrite(basedir, LOW); // Reverse right
    }
    digitalWrite(armdir, HIGH); // Arm travels down
    
    digitalWrite(basestep, HIGH);
    digitalWrite(armstep, HIGH);
    delayMicroseconds(sec);
    
    digitalWrite(basestep, LOW);
    digitalWrite(armstep, LOW);
    delayMicroseconds(sec);
  }
  
  // Return base from pick position to absolute zero
  stepMotor(basestep, basedir, sec, true, 200);
  delay(500);
  
  Serial.println("Sequence Complete. Systems nominal.");
}
