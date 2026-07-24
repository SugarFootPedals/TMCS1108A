/*
  HighSpeedMonitoring.ino - Fast current monitoring leveraging 80kHz bandwidth
  
  This example demonstrates high-speed current monitoring suitable for
  transient detection or fast-changing loads. The TMCS1108A4B's 80kHz
  bandwidth allows capturing rapid current changes.
*/

#include <TMCS1108A4B.h>

const int SENSOR_PIN = A0;

TMCS1108A4B currentSensor(SENSOR_PIN, 5.0, 10);

void setup() {
  Serial.begin(115200);  // Higher baud rate for faster data
  currentSensor.begin();
  
  Serial.println("TMCS1108A4B - High Speed Monitoring");
  Serial.println("===================================");
  
  // Calibrate
  delay(2000);
  currentSensor.calibrate(200);
  Serial.println("Monitoring started...");
}

void loop() {
  // Rapid readings without averaging - minimal filtering
  float current = currentSensor.readCurrent();
  
  // Send data quickly (can be plotted with Serial Plotter)
  Serial.println(current, 3);
  
  // Very short delay - can capture up to ~1kHz sampling with Arduino
  // (limited by analogRead speed, not the sensor's 80kHz bandwidth)
  delayMicroseconds(500);  // ~2kHz sampling rate
}
