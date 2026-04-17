# Hardware Wiring Guide

## Pin Mapping Table

| Component | ESP32 Pin | Type | Notes |
| :--- | :--- | :--- | :--- |
| **Base Stepper (Motor 1)** | DIR: 26, STEP: 35 | Output | Uses TMC2209 driver |
| **Arm Stepper (Motor 2)** | DIR: 14, STEP: 32 | Output | Uses TMC2209 driver |
| **Extender Stepper (Motor 3)**| DIR: 12, STEP: 33 | Output | Uses TMC2209 driver |
| **TMC2209 ENA (Enable 1)** | 25 | Output | Active LOW disables holding current |
| **TMC2209 ENA (Enable 2)** | 27 | Output | Active LOW disables holding current |
| **TMC2209 ENA (Enable 3)** | 13 | Output | Active LOW disables holding current |
| **Gripper Servo 1** | 23 | PWM Output | SG90/MG996R |
| **Secondary Servo 2** | 22 | PWM Output | SG90/MG996R |

---

## Wiring Instructions

### 1. TMC2209 Stepper Drivers
- **DIR / STEP / EN:** Connect straight strictly following the mapping in the table above.
- **VDD / GND (Logic):** Connect to **3.3V** and **GND** on the ESP32 representing logic level power.
- **VMOT / GND (Motor Power):** Connect to your main **12V - 24V** power supply. 
- **⚠️ CRUCIAL:** Place a **100uF (minimum) capacitor** across VMOT and GND very close to each driver to stop voltage spikes from destroying the drivers.

### 2. Stepper Motors (NEMA 17)
- Connect the 4-pin coils directly into the header pins (1A, 1B, 2A, 2B) on the TMC2209 modules.

### 3. Servos (Grippers)
- **Signal (Yellow/Orange):** Pins 23 and 22 respectively.
- **VCC (Red):** DO NOT run from ESP32. Wire to a **separate 5V external buck converter** capable of supplying 1.5A+.
- **GND (Brown/Black):** Common Ground across everything.
