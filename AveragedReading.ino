/*
  AveragedReading.ino - Average current reading example for TMCS1108A4B
  
  This example demonstrates reading averaged current values for more stable measurements
  without excessive noise filtering that could reduce response time.
*/

#include <TMCS1108A4B.h>

const int SENSOR_PIN = A0;

// Create sensor object (adjust vRef to 3.3 if using 3.3V system)
TMCS1108A4B currentSensor(SENSOR_PIN, 5.0, 10);

void setup() {
  Serial.begin(9600);
  currentSensor.begin();
  
  Serial.println("TMCS1108A4B - Averaged Current Reading");
  Serial.println("======================================");
  Serial.println();
  
  // Calibrate
  Serial.println("Calibrating...");
  delay(2000);
  currentSensor.calibrate(200);
  Serial.println("Calibration complete!");
  Serial.println();
}

void loop() {
  // Read averaged current (10 samples, fast)
  float avgCurrent = currentSensor.readCurrentAvg(10);
  
  // Read voltage at sensor output
  float voltage = currentSensor.readVoltage();
  
  // Display results
  Serial.print("Avg Current: ");
  Serial.print(avgCurrent, 3);
  Serial.print(" A  |  Sensor Voltage: ");
  Serial.print(voltage, 3);
  Serial.println(" V");
  
  delay(250);
}
