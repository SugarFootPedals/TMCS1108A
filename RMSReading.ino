/*
  RMSReading.ino - RMS current measurement for AC applications
  
  This example shows how to measure RMS current, which is useful
  for AC power monitoring applications.
*/

#include <TMCS1108A4B.h>

const int SENSOR_PIN = A0;

TMCS1108A4B currentSensor(SENSOR_PIN, 5.0, 10);

void setup() {
  Serial.begin(9600);
  currentSensor.begin();
  
  Serial.println("TMCS1108A4B - RMS Current Measurement");
  Serial.println("=====================================");
  Serial.println();
  
  // Calibrate at zero current
  Serial.println("Calibrating... (ensure no current is flowing)");
  delay(2000);
  currentSensor.calibrate(200);
  Serial.println("Ready!");
  Serial.println();
}

void loop() {
  // Read RMS current (100 samples for good AC measurement)
  // For 60Hz AC, 100 samples at ~100us = 10ms (less than one cycle)
  float rms = currentSensor.readCurrentRMS(100);
  
  // Read peak current
  float peak = currentSensor.readCurrentPeak(100);
  
  // Calculate power (assuming voltage is known)
  const float LINE_VOLTAGE = 120.0;  // Adjust for your AC voltage
  float power = LINE_VOLTAGE * rms;
  
  Serial.print("RMS Current: ");
  Serial.print(rms, 3);
  Serial.print(" A  |  Peak: ");
  Serial.print(peak, 3);
  Serial.print(" A  |  Power: ");
  Serial.print(power, 1);
  Serial.println(" W");
  
  delay(1000);
}
