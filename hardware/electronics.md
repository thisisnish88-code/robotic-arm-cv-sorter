# Electronics & Power Specifications

## Component List
| Component | Quantity | Notes |
| :--- | :--- | :--- |
| ESP32 Development Board | 1 | |
| TMC2209 V1.2 Stepper Driver | 3 | Set Vref via potentiometer |
| NEMA 17 Stepper Motor | 3 | Rated ~1.5A per phase |
| SG90 or MG996R Servo | 1 to 2 | Used for payload gripping |
| Logic Level Converter | 1 | (Optional) if needed for 5V signals |
| USB Webcam | 1 | Plugged into host PC (Python script) |

## Power Analysis & Requirements

### 1. Stepper Motors (12V or 24V)
- **TMC2209 Max Continuous Current:** ~1.4A RMS per driver.
- **System Load Estimate:** Active motors (3 total). Rarely all 3 draw full peak current simultaneously.
- **Recommended Supply:** 24V 5A to 10A DC Power Supply.
- **Why 24V?** 24V offers much better high-speed torque and quiet, cool running compared to 12V.

### 2. Servo Motors & ESP32 (5V)
- **MG996R Current Spike:** Up to 1.5A stall current when gripping objects.
- **ESP32 Load:** ~500mA maximum load with Wi-Fi spikes.
- **Recommended Supply:** Use a strong **LM2596 (or better rated) DC-DC Buck Converter** connected to your 24V supply to drop it down to **5V / 3A**. Use this line strictly for the Servos and ESP32.

---

## Hardware Safety & Calibration

### TMC2209 VREF Calibration
Before plugging in motors, **calibrate your current limits!**
Calculate the Vref voltage based on your specific motor rated current:
$$ I_{rms} = \frac{V_{ref}}{1.41} $$
*Example:* Want 1.0A RMS current? Turn the small pot until the meter reads 1.41V Vref.

### ⚠️ Warning Notes
1. **Never unplug stepper motors while running!** It will instantly blow the TMC2209 driver chips due to inductive spikes. Always power off entirely first.
2. **Servo Noise Isolation:** MG996s inject heavy electric noise backwards on the 5V line. Placing a 470uF to 1000uF capacitor as close to the servo power pins as possible helps stop ESP32 crashes.
