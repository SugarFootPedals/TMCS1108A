/*
  BasicReading.ino - Simple example for TMCS1108A4B current sensor
  
  Connections:
  - Sensor VCC -> Arduino 5V (or 3.3V depending on your module)
  - Sensor GND -> Arduino GND
  - Sensor OUT -> Arduino A0
  
  This example reads and displays the current in Amps.
*/

#include <TMCS1108A4B.h>

// Pin connected to sensor output
const int SENSOR_PIN = A0;

// Create sensor object
// Parameters: pin, vRef (5.0V for Arduino Uno/Nano), ADC resolution (10-bit)
TMCS1108A4B currentSensor(SENSOR_PIN, 5.0, 10);

void setup() {
  Serial.begin(9600);
  
  // Initialize sensor
  currentSensor.begin();
  
  Serial.println("TMCS1108A4B Current Sensor - Basic Reading");
  Serial.println("==========================================");
  Serial.println();
  
  // Calibrate with no current flowing
  Serial.println("Calibrating... (ensure no current is flowing)");
  delay(2000);
  currentSensor.calibrate(200);
  Serial.print("Zero offset: ");
  Serial.print(currentSensor.getZeroOffset(), 4);
  Serial.println(" V");
  Serial.println();
}

void loop() {
  // Read instantaneous current
  float current = currentSensor.readCurrent();
  
  // Display result
  Serial.print("Current: ");
  Serial.print(current, 3);
  Serial.println(" A");
  
  delay(500);  // Update every 500ms
}
