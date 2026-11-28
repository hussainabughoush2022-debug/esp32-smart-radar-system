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
