 ESP32 Ultrasonic Radar & Autonomous Target Tracking System
   
A real-time ultrasonic radar and autonomous target-tracking system built with the ESP32. The system continuously sweeps an area using an ultrasonic sensor mounted on a servo motor, visualizes the environment live via Processing, triggers an audio alarm when an object breaches a critical proximity threshold, and dynamically locks onto the target until it moves out of range.

 Key Features
150° Continuous Radar Sweep: Smoothly scans from 15° to 165° to map surrounding obstacles in real time.
Autonomous Target Tracking (Lock-On Mode): Automatically halts wide-area scanning upon detecting an object within 15 cm, locking onto the target's angle and tracking its movement smoothly without erratic jitter or resetting to home position.
Smart Recovery: Automatically resumes full-range radar scanning from the last tracked angle once the object moves out of range.
Real-Time Audio Alert: Generates a dual-tone police-style siren alert upon proximity detection.
Live Radar Visualization: Streams structured telemetry (angle,distance.) at 115200 baud over Serial for real-time graphical rendering in Processing.

 Hardware Components
Component
Quantity
Description
ESP32 Development Board
1
Main microcontroller (ESP32-WROOM-32 or compatible)
HC-SR04
1
Ultrasonic distance sensor
Servo Motor (SG90 / MG996R)
1
Sweeps the ultrasonic sensor across 150°
Buzzer / Mini Speaker
1
Outputs proximity alarm tones
Resistor (100Ω – 220Ω)
1
Current-limiting protection for the buzzer/speaker
Breadboard & Jumper Wires
-
For prototyping and common ground connections


 Pinout & Wiring Diagram
Make sure all components share a Common Ground (GND) with the ESP32.
Component Pin
ESP32 Pin
Notes
HC-SR04 VCC
5V / VIN
Power supply for ultrasonic sensor
HC-SR04 GND
GND
Common ground
HC-SR04 TRIG
GPIO 12
Trigger pulse pin
HC-SR04 ECHO
GPIO 14
Echo receive pin (Use a voltage divider if needed for 3.3V logic safety)
Servo Signal (Orange/Yellow)
GPIO 13
PWM control signal
Servo VCC (Red)
5V / VIN
External 5V recommended for high-torque servos
Servo GND (Brown/Black)
GND
Common ground
Buzzer/Speaker (+)
GPIO 32
Connect in series with a 100Ω–220Ω resistor
Buzzer/Speaker (-)
GND
Common ground


 Software & Libraries Required
Arduino IDE (with the ESP32 Board Manager installed).
ESP32Servo Library (install via Arduino Library Manager).
Processing IDE (for the graphical radar interface).

 Getting Started
1. Firmware Upload (ESP32)
Clone this repository:
git clone https://github.com/yourusername/esp32-ultrasonic-radar-tracker.git
Open the .ino firmware file in Arduino IDE.
Select your ESP32 board and the correct COM port (Tools > Board & Tools > Port).
Click Upload. (Ensure Processing or Serial Monitor is closed during upload to avoid COM port busy errors).
2. Radar Visualization (Processing)
Open the Processing radar sketch (.pde).
Update the serial port index/name in the code to match your ESP32's COM port, ensuring the baud rate is set to 115200.
Click Run to launch the live radar screen.

 Configuration Parameters
You can easily fine-tune the radar's sensitivity and behavior at the top of the .ino file:
const int alertDistance = 15; // Trigger distance in centimeters (default: 15 cm)
const int missLimit     = 6;  // Consecutive out-of-range readings before resuming scan

 Serial Protocol Format
The ESP32 transmits data packets continuously over UART (115200 baud) using the following lightweight format:
angle,distance.
Example: 85,12. → Angle is 85°, detected object distance is 12 cm.

 Future Improvements
Add a DFPlayer Mini module for custom voice alerts upon target lock-on.
Implement a Kalman or moving-average filter for ultra-smooth distance readings at longer ranges.
Add a web-based dashboard hosted directly on the ESP32 via Wi-Fi.

 License
This project is open-source and available under the MIT License.
