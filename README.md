# Robotic Arm Color Sorter (OpenCV + ESP32)
A computer vision-enabled automated robotic arm system using TMC2209 silent steppers and Python OpenCV for real-time target color tracking and sorting.

## 📺 Demo
[paste your video link here]

## Overview
This dual-stack project features an ESP32-powered kinematic armature and a Python computer vision application. The python app uses a standard webcam to lock onto a specific tracking color using HSV bounding boxes. Once an object enters the "center trap zone," Python triggers the hardware sequence via high-speed Serial. The ESP32 utilizes ultra-silent TMC2209 drivers to smoothly control a 3-axis NEMA 17 stepper robotic arm, actuating a servo-driven end-effector to grab, lift, and sort the part.

## Key Technical Details
- **TMC2209 Microstepping Engine:** We used tight `delayMicroseconds` loops which works great for continuous motion and keeps the steppers super quiet using the TMC stealth chip.
- **Python CV Color Filtering:** Uses OpenCV with `cv2.inRange` HSV masks to track targets. It finds the colors (red or blue) and sends the signals directly over serial to the esp32.
- **Motion Control Architecture:** We initialy looked into using ROS and Inverse Kinematics for calculating the arm joints dynamically, but because we were short on time we ended up using pre-defined coordinate paths instead. It actually worked out really well and makes the sorting happen instantly without any heavy processing delay.

## Hardware Components
| Component | Pin | Function |
| :--- | :--- | :--- |
| NEMA Base Stepper | DIR: 26, STEP: 35, EN: 25 | Kinematic Rotation |
| NEMA Arm Elevating | DIR: 14, STEP: 32, EN: 27 | Kinematic Reach |
| NEMA Arm Extender | DIR: 12, STEP: 33, EN: 13 | Extension |
| Servo SG90/MG996R | 23 | Payload Gripping |

*See [hardware/wiring.md](hardware/wiring.md) for full physical hookup mapping.*

## Setup & Flashing
### 1. Arduino Upload
1. Ensure the `ESP32Servo` library is installed in your Arduino IDE.
2. Open `src/main.ino`.
3. Upload to your connected ESP32 over `115200` baud.

### 2. Python Computer Vision Setup
Ensure Python 3.8+ is installed on your PC.
```bash
pip install opencv-python numpy pyserial
```
1. Open `src/color_tracking.py` in your text editor.
2. Change `SERIAL_PORT` from `'COM3'` to whatever your ESP32 uses.
3. (Optional) Tweak `LOWER_COLOR` and `UPPER_COLOR` HSV bounds. It's pre-configured for bright red shapes.
4. Plug in a webcam and run:
```bash
python color_tracking.py
```

## Dependencies
- [OpenCV Python (cv2)](https://pypi.org/project/opencv-python/)
- [PySerial](https://pyserial.readthedocs.io/en/latest/pyserial.html)
- [ESP32Servo](https://github.com/madhephaestus/ESP32Servo)
