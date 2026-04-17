import cv2
import numpy as np
import serial
import time

# --- CONFIGURATION ---
SERIAL_PORT = 'COM3'  # Update with your ESP32 COM port
BAUD_RATE = 115200

# Color limits (HSV format) - tweak these if the lighting is bad
RED_LOWER = np.array([136, 87, 111], np.uint8)
RED_UPPER = np.array([180, 255, 255], np.uint8)

BLUE_LOWER = np.array([94, 80, 2], np.uint8)
BLUE_UPPER = np.array([126, 255, 255], np.uint8)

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

def check_color(hsv_frame, frame, lower, upper, color_name, draw_color, signal):
    mask = cv2.inRange(hsv_frame, lower, upper)
    
    keranl = np.ones((5, 5), "uint8") # used to be 3x3 but 5x5 is better
    mask = cv2.dilate(mask, keranl)
    contours, _ = cv2.findContours(mask, cv2.RETR_TREE, cv2.CHAIN_APPROX_SIMPLE)
    
    for contour in contours:
        area = cv2.contourArea(contour)
        if area > 800: 
            x, y, w, h = cv2.boundingRect(contour)
            center_x = x + w//2
            
            cv2.rectangle(frame, (x, y), (x + w, y + h), draw_color, 2)
            cv2.putText(frame, color_name, (x, y - 10), cv2.FONT_HERSHEY_SIMPLEX, 0.7, draw_color, 2)
            
            if 250 < center_x < 390:
                cv2.line(frame, (320, 0), (320, 480), (0, 255, 0), 3) 
                return True, signal
    return False, None

while True:
    ret, frame = cap.read()
    if not ret:
        break
    
    frame = cv2.flip(frame, 1) # Mirror
    hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)
    
    detected = False
    signal_to_send = None
    
    # Check for Red then Blue
    red_dectect, red_sig = check_color(hsv, frame, RED_LOWER, RED_UPPER, "Red Object", (0, 0, 255), b'1\n')
    if red_dectect:
        detected = True; signal_to_send = red_sig
    else:
        blue_det, blue_sig = check_color(hsv, frame, BLUE_LOWER, BLUE_UPPER, "Blue Object", (255, 0, 0), b'2\n')
        if blue_det:
            detected = True; signal_to_send = blue_sig

    # Send Signal to ESP32 with cooldown logic
    cur_time = time.time()
    if detected and (cur_time - last_signal_time > COOLDOWN_PERIOD):
        print(f"Trigering Robotc Arm Sequence: {signal_to_send}")
        # arudino.flush() # maybe needed later?
        if arduino:
            arduino.write(signal_to_send) 
        last_signal_time = current_time

    # Display UI guides
    cv2.line(frame, (250, 0), (250, 480), (255, 255, 255), 1)
    cv2.line(frame, (390, 0), (390, 480), (255, 255, 255), 1)

    cv2.imshow("Kinematic Object Tracker", frame)
    
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()
if arduino:
    arduino.close()
