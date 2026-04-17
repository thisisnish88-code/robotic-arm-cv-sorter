import cv2
import numpy as np
import serial
import time

# --- CONFIGURATION ---
SERIAL_PORT = 'COM3'  # Update with your ESP32 COM port
BAUD_RATE = 115200

# Color limits (HSV format). Default set to Red.
LOWER_COLOR = np.array([136, 87, 111], np.uint8)
UPPER_COLOR = np.array([180, 255, 255], np.uint8)

# Connect to ESP32
try:
    print(f"Connecting to ESP32 on {SERIAL_PORT}...")
    arduino = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
    time.sleep(2)  # Wait for serial connection to stabilize
    print("Connected successfully!")
except Exception as e:
    print(f"Error connecting to Serial: {e}")
    print("Running in Video-Only mode (No signals will be sent).")
    arduino = None

cap = cv2.VideoCapture(0)

# Cooldown to prevent spamming the ESP32
last_signal_time = 0
COOLDOWN_PERIOD = 5.0 # seconds

print("Starting Color Detection Engine... Press 'q' to quit.")

while True:
    ret, frame = cap.read()
    if not ret:
        break
    
    # Pre-process frame
    frame = cv2.flip(frame, 1) # Mirror
    hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)
    
    # Create a mask to isolate the target color
    mask = cv2.inRange(hsv, LOWER_COLOR, UPPER_COLOR)
    
    # Cleanup noise
    kernal = np.ones((5, 5), "uint8")
    mask = cv2.dilate(mask, kernal)
    
    # Find contours
    contours, hierarchy = cv2.findContours(mask, cv2.RETR_TREE, cv2.CHAIN_APPROX_SIMPLE)
    
    object_detected = False
    
    for contour in contours:
        area = cv2.contourArea(contour)
        if area > 800: # Threshold for object size
            x, y, w, h = cv2.boundingRect(contour)
            center_x = x + w//2
            
            # Draw bounding box
            cv2.rectangle(frame, (x, y), (x + w, y + h), (0, 0, 255), 2)
            cv2.putText(frame, "Target Color", (x, y - 10), cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0, 0, 255), 2)
            
            # If the object crosses the center axis, trigger the robotic arm
            if 250 < center_x < 390: # Center zone of a 640px wide frame
                object_detected = True
                cv2.line(frame, (320, 0), (320, 480), (0, 255, 0), 3) # Green line when triggered

    # Send Signal to ESP32 with cooldown logic
    current_time = time.time()
    if object_detected and (current_time - last_signal_time > COOLDOWN_PERIOD):
        print("Color detected in center zone! Triggering Robotic Arm.")
        if arduino:
            arduino.write(b'1\n') # Send the digit '1' to trigger the sorting sequence
        last_signal_time = current_time

    # Display UI guides
    cv2.line(frame, (250, 0), (250, 480), (255, 0, 0), 1)
    cv2.line(frame, (390, 0), (390, 480), (255, 0, 0), 1)

    cv2.imshow("Color Tracking Engine", frame)
    
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()
if arduino:
    arduino.close()
