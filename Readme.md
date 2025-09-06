🤖 Gesture-Controlled Pick and Place Robot
An interactive robotic arm system that can be controlled with simple hand gestures. Using a wireless controller equipped with an MPU6050 sensor, the robot arm mirrors your hand's pitch, roll, and yaw, allowing for intuitive and precise control. This project combines 3D-printed robotics with wireless ESP32 communication to demonstrate a hands-on application of human-robot interaction.

✨ Features
🖐️ Intuitive Hand Gesture Control: Manipulate the robot arm's joints by simply tilting and rotating your hand.

📡 Real-time Wi-Fi Communication: Utilizes the ESP32's built-in Wi-Fi to send commands from the controller to the robot arm with low latency.

⚙️ 4-Axis Control: Control the robot's pitch, roll, and yaw, plus a dedicated gripper for picking and placing objects.

🔩 3D-Printable Design: All required robot parts are included as .stl files, making it easy to build your own physical model.

🔌 Plug-and-Play Code: The project code is split into a Sender and a Receiver, ready to be uploaded to your ESP32 modules.

🛠️ Hardware Requirements
2x ESP32 microcontroller boards

1x MPU6050 (3-axis accelerometer and gyroscope sensor)

4x Servo Motors (e.g., TowerPro MG996R)

1x Push Button

Breadboard, jumper wires, and a power supply

A 3D printer and filament to print the included .stl files

🔌 Pin Connections: 

Sender (Controller Unit)

Component	Pin (ESP32)
MPU6050 SDA	21 (Wire)
MPU6050 SCL	22 (Wire)
Push Button	27
Wi-Fi AP	(Internal)


Receiver (Robot Arm)

Component	Pin (ESP32)
Servo 1 (Pitch)	13
Servo 2 (Roll)	12
Servo 3 (Yaw)	14
Servo 4 (Gripper)	27


⚙️ Software Requirements:

Arduino IDE with ESP32 Board Support installed.
Required Libraries:
WiFi.h (Built-in)

ESP32Servo.h

Wire.h (Built-in)

Adafruit_MPU6050.h

Adafruit_Sensor.h

🚀 Setup & Installation
Clone the repository:

Bash

git clone [your-repository-url]
cd [your-repository-name]
3D Print the Parts: Print all .stl files found in the repository. Assemble the robot arm and controller housing according to the design.

Code Upload:

Open sender_mpu_sw.ino in the Arduino IDE and upload it to the ESP32 that will be used for the hand controller.

Open receiver_4ser.ino in the Arduino IDE and upload it to the ESP32 that will control the robot arm servos.

Power Up: Once the code is uploaded to both boards, power them on. The sender will automatically create a Wi-Fi network, and the receiver will connect to it.

📖 How It Works
The Sender Unit is a standalone controller that creates a Wi-Fi Access Point. It reads real-time orientation data (pitch, roll, yaw) from the MPU6050 sensor and the state of the push button. This data is then formatted into a string and sent wirelessly over the Wi-Fi network.

The Receiver Unit is the robot arm's brain. It acts as a Wi-Fi client, connecting to the network created by the sender. It continuously listens for data, and when a new string is received, it parses the pitch, roll, yaw, and button values. These values are then translated into specific angle commands for each of the four servos, allowing the arm to move and the gripper to operate in sync with your hand.

🕹️ Demo Flow
Tilt hand forward/backward → Robot arm's vertical axis (pitch) moves up/down.

Tilt hand left/right → Robot arm's horizontal axis (roll) moves left/right.

Rotate hand clockwise/counter-clockwise → Robot arm's base (yaw) rotates.

Press the button → Gripper closes to pick up an object.

Release the button → Gripper opens to drop the object.

📜 License
This project is open-source under the MIT License.