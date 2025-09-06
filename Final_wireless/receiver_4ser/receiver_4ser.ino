#include <WiFi.h>
#include <WiFiClient.h>
#include <ESP32Servo.h>

// Wi-Fi details of the Access Point
const char* ssidSTA = "SensorDataAP_ESP32";
const char* passwordSTA = "password123";
const char* apIP = "192.168.4.1";
const int port = 80;

WiFiClient client;
Servo servo1, servo2, servo3, servo4;
const int servoPin1 = 13; // Servo for Pitch
const int servoPin2 = 12; // Servo for Roll
const int servoPin3 = 14; // Servo for Yaw
const int servoPin4 = 27; // Servo for Button

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("Connecting to ESP-AP (ESP32) with 4 Servo Controls...");

  WiFi.begin(ssidSTA, passwordSTA);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("Connected to AP, IP address: " + WiFi.localIP().toString());

  if (client.connect(apIP, port)) {
    Serial.println("Connected to server (ESP-AP)");
    servo1.attach(servoPin1);
    servo2.attach(servoPin2);
    servo3.attach(servoPin3);
    servo4.attach(servoPin4);
  } else {
    Serial.println("Connection to server failed.");
  }
}

void loop() {
  if (client.connected()) {
    if (client.available()) {
      String line = client.readStringUntil('\r\n');
      if (line.length() > 0) {
        Serial.print("Received data: ");
        Serial.println(line);

        int commaIndex1 = line.indexOf(',');
        int commaIndex2 = line.indexOf(',', commaIndex1 + 1);
        int commaIndex3 = line.indexOf(',', commaIndex2 + 1);

        if (commaIndex1 != -1 && commaIndex2 != -1 && commaIndex3 != -1) {
          String roll_str = line.substring(0, commaIndex1);
          String pitch_str = line.substring(commaIndex1 + 1, commaIndex2);
          String yaw_str = line.substring(commaIndex2 + 1, commaIndex3);
          String button_str = line.substring(commaIndex3 + 1);

          float pitch = pitch_str.toFloat();
          float roll = roll_str.toFloat();
          float yaw = yaw_str.toFloat();
          int buttonState = button_str.toInt();

          // Control Servo 1 (Pitch)
          int servo1Angle = map(pitch, -90, 90, 0, 180);
          servo1Angle = constrain(servo1Angle, 0, 180);
          servo1.write(servo1Angle);

          // Control Servo 2 (Roll)
          int servo2Angle = map(roll, 90, -90, 0, 180);
          servo2Angle = constrain(servo2Angle, 0, 180);
          servo2.write(servo2Angle);

          // Control Servo 3 (Yaw)
          int servo3Angle = map(yaw, -90, 90, 0, 180); // Adjust range as needed
          servo3Angle = constrain(servo3Angle, 0, 180);
          servo3.write(servo3Angle);

          // Control Servo 4 (Button)
          if (buttonState == 1) { // Button Pressed
            servo4.write(90);
          } else { // Button Not Pressed
            servo4.write(0);
          }

          Serial.print("Pitch Servo Angle: "); Serial.println(servo1Angle);
          Serial.print("Roll Servo Angle: ");  Serial.println(servo2Angle);
          Serial.print("Yaw Servo Angle: ");  Serial.println(servo3Angle);
          Serial.print("Button Servo Angle: "); Serial.println(buttonState == 1 ? 90 : 0);
        }
      }
    }
  } else {
    Serial.println("Disconnected from server.");
    delay(1000);
  }
  delay(100);
}