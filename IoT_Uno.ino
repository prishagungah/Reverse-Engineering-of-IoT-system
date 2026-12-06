
#include <SoftwareSerial.h>

// Sensor and LED pins
const int LDR_PIN = 3;
const int PIR_PIN = 2;
const int LED_PIN = 6;

// Communication with MKR WiFi 1010
// RX = 10, TX = 11
SoftwareSerial mkrSerial(10, 11);

// Change this if your LDR module has opposite logic
const int DARK_LEVEL = LOW;

// Lighting delay
const unsigned long OFF_DELAY = 10000;

unsigned long lastMotionTime = 0;

void setup() {
  pinMode(LDR_PIN, INPUT);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  Serial.begin(9600);
  mkrSerial.begin(9600);

  Serial.println("Automatic Smart Lighting System");
}

void loop() {

  // Read the sensors
  int lightValue = digitalRead(LDR_PIN);
  int motionValue = digitalRead(PIR_PIN);

  // Determine whether the environment is dark
  bool isDark = (lightValue == DARK_LEVEL);

  // Remember the latest movement detected in darkness
  if (isDark && motionValue == HIGH) {
    lastMotionTime = millis();
  }

  // Control the LED
  bool ledState = false;

  if (isDark && (millis() - lastMotionTime < OFF_DELAY)) {
    ledState = true;
  }

  digitalWrite(LED_PIN, ledState ? HIGH : LOW);

  // Display information on USB Serial Monitor
  Serial.print("Dark: ");
  Serial.print(isDark);
  Serial.print(" | Motion: ");
  Serial.print(motionValue);
  Serial.print(" | LED: ");
  Serial.println(ledState ? "ON" : "OFF");

  // Send information to MKR WiFi 1010
  mkrSerial.print(lightValue);
  mkrSerial.print(",");
  mkrSerial.print(motionValue);
  mkrSerial.print(",");
  mkrSerial.println(ledState ? 1 : 0);

  delay(200);
}