/* * -------------------------------------------------------------------------------
- Project: ESP32 Ultrasonic Radar System
- Author:  Hussein Abdulaziz (حسين عبد العزيز)
- Date:    November 2026
- Description: Real-time obstacle detection and target tracking using an
- HC-SR04 ultrasonic sensor mounted on a sweeping Servo motor.
- License: MIT License
- Copyright (c) 2026 Hussein Abdulaziz
- Permission is hereby granted, free of charge, to any person obtaining a copy
- of this software and associated documentation files (the "Software"), to deal
- in the Software without restriction, including without limitation the rights
- to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
- copies of the Software, and to permit persons to whom the Software is
- furnished to do so, subject to the following conditions:
- THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
- IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
- FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
- AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
- LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
- OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
- SOFTWARE.
- -------------------------------------------------------------------------------
 */
#include <ESP32Servo.h>

// Define pins
const int trigPin = 12;
const int echoPin = 14;
const int servoPin = 13;
const int speakerPin = 32;

// Alert and tracking distance in cm
const int alertDistance = 15;

// Stable tracking settings without jumping or jitter
const int missLimit = 6;         // Number of far readings before returning to normal scanning

long duration;
int distance;

bool isTracking = false;
int lockedAngle = 90;
int currentAngle = 15;
int scanDir = 1;
int missCount = 0;

Servo myServo;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(speakerPin, OUTPUT);

  Serial.begin(115200);

  myServo.setPeriodHertz(50);
  myServo.attach(servoPin, 500, 2400);
  myServo.write(currentAngle);
}

void loop() {
  if (!isTracking) {
    scanStep(currentAngle);

    if (distance > 0 && distance <= alertDistance) {
      isTracking = true;
      lockedAngle = currentAngle;
      missCount = 0;
      return;
    }

    currentAngle += scanDir;
    if (currentAngle >= 165) {
      currentAngle = 165;
      scanDir = -1;
    } else if (currentAngle <= 15) {
      currentAngle = 15;
      scanDir = 1;
    }
  } else {
    trackStep();
  }
}

void trackStep() {
  // Move the servo one smooth step toward the locked angle
  if (currentAngle < lockedAngle) {
    currentAngle++;
  } else if (currentAngle > lockedAngle) {
    currentAngle--;
  }

  scanStep(currentAngle);

  if (distance > 0 && distance <= alertDistance) {
    missCount = 0;
    // Lock the current angle only if the servo has reached the target angle
    if (currentAngle == lockedAngle) {
      lockedAngle = currentAngle;
    }
  } else {
    missCount++;
  }

  // If the object moves away or disappears for several readings, resume scanning from the current angle
  if (missCount >= missLimit) {
    isTracking = false;
    missCount = 0;
    noTone(speakerPin);
    scanDir = (currentAngle >= 165) ? -1 : 1;
  }
}

void scanStep(int angle) {
  myServo.write(angle);
  delay(30);

  distance = calculateDistance();
  sendData(angle, distance);
  handleAlarm(distance);
}

void handleAlarm(int dist) {
  if (dist > 0 && dist <= alertDistance) {
    // Fast alternating alert tone when a nearby object is detected
    tone(speakerPin, 2400);
    delay(35);
    tone(speakerPin, 1400);
    delay(35);
    noTone(speakerPin);
  } else {
    noTone(speakerPin);
  }
}

int calculateDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) {
    return 999;
  }

  return duration * 0.034 / 2;
}

void sendData(int angle, int dist) {
  Serial.print(angle);
  Serial.print(",");
  Serial.print(dist);
  Serial.print(".");
}
