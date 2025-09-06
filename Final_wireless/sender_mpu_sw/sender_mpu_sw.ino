#include <WiFi.h>
#include <WiFiServer.h>
#include <WiFiClient.h>
#include <Wire.h>
#include <math.h>
#include <Adafruit_MPU6050.h> // Keeping this for accelerometer for now
#include <Adafruit_Sensor.h>

// Access Point details
const char* ssidAP = "SensorDataAP_ESP32";
const char* passwordAP = "password123";

// Port for communication
const int port = 80;
WiFiServer server(port);
WiFiClient client;

const int buttonPin = 27; // Push button connected to GPIO4
Adafruit_MPU6050 mpu; // Keeping this for accelerometer for now

float roll, pitch, yaw = 0;

const float gyroScale = 131.0;
unsigned long previousTime;

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("Configuring ESP-AP with MPU6050 (Roll, Pitch, Yaw) and Button...");

  Wire.begin();
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) {
      delay(10);
    }
  }
  Serial.println("MPU6050 Found!");

  WiFi.softAP(ssidAP, passwordAP);
  IPAddress ip = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(ip);

  server.begin();
  Serial.println("Server started");

  pinMode(buttonPin, INPUT_PULLUP); // Set button pin as input with pull-up resistor
  previousTime = millis();

  // Wake up MPU6050
  Wire.beginTransmission(0x68);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);
}

void loop() {
  if (!client.connected()) {
    Serial.println("Waiting for client to connect...");
    client = server.available();
    if (client) {
      Serial.println("Client connected!");
    }
  }

  if (client.connected()) {
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    float accXnorm = a.acceleration.x / 9.81;
    float accYnorm = a.acceleration.y / 9.81;
    float accZnorm = a.acceleration.z / 9.81;

    roll = atan2(accYnorm, accZnorm) * 180 / M_PI;
    pitch = atan2(-accXnorm, sqrt(accYnorm * accYnorm + accZnorm * accZnorm)) * 180 / M_PI;

    // Read raw gyroscope Z value
    int16_t gyroX, gyroY, gyroZ; // Declare gyro variables here
    Wire.beginTransmission(0x68);
    Wire.write(0x43); // Starting address for gyro X high byte
    Wire.endTransmission(false);
    Wire.requestFrom(0x68, 6, true); // Request 6 bytes (X, Y, Z high and low)
    gyroX = Wire.read() << 8 | Wire.read();
    gyroY = Wire.read() << 8 | Wire.read();
    gyroZ = Wire.read() << 8 | Wire.read();

    unsigned long currentTime = millis();
    float deltaTime = (currentTime - previousTime) / 1000.0;
    float yawRate = gyroZ / gyroScale;
    yaw += yawRate * deltaTime;
    previousTime = currentTime;

    int buttonState = digitalRead(buttonPin); // LOW if pressed, HIGH if not

    // Send data as comma-separated values: Roll,Pitch,Yaw,ButtonState
    String sensorData = String(roll) + "," + String(pitch) + "," + String(yaw) + "," + String(!buttonState);
    client.println(sensorData);

    Serial.print("Roll: ");      Serial.print(roll);
    Serial.print(", Pitch: ");   Serial.print(pitch);
    Serial.print(", Yaw Angle: "); Serial.print(yaw);
    Serial.print(", Button: ");  Serial.println(!buttonState);

    delay(100); // Adjust delay as needed
  }
}