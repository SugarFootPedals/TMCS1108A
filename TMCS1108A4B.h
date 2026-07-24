/*
  TMCS1108A4B.h - Arduino library for Texas Instruments TMCS1108A4BQDRQ1 current sensor
  
  Sensor Specifications:
  - Bidirectional Hall-effect current sensor
  - Sensitivity: 400mV/A
  - Range: ±5.6A
  - Bandwidth: 80kHz
  - VCC: Typically 3.3V or 5V (check your module)
  
  Author: Copilot
  License: MIT
*/

#ifndef TMCS1108A4B_h
#define TMCS1108A4B_h

#include "Arduino.h"

class TMCS1108A4B {
  public:
    // Constructor
    // pin: Analog pin connected to sensor output
    // vRef: Reference voltage (3.3V or 5V depending on your ADC)
    // adcResolution: ADC resolution in bits (default 10 for most Arduinos, 12 for some)
    TMCS1108A4B(uint8_t pin, float vRef = 5.0, uint8_t adcResolution = 10);
    
    // Initialize sensor with optional calibration
    void begin();
    
    // Calibrate zero current point (call when no current is flowing)
    // samples: number of readings to average for calibration
    void calibrate(uint16_t samples = 100);
    
    // Read instantaneous current in Amps
    float readCurrent();
    
    // Read average current over multiple samples
    float readCurrentAvg(uint16_t samples = 10);
    
    // Read RMS current (useful for AC measurements)
    float readCurrentRMS(uint16_t samples = 100);
    
    // Read peak current over a sampling window
    float readCurrentPeak(uint16_t samples = 100);
    
    // Read raw ADC value
    int readRawADC();
    
    // Read voltage at sensor output
    float readVoltage();
    
    // Set zero current offset manually (in Volts)
    void setZeroOffset(float offset);
    
    // Get current zero offset
    float getZeroOffset();
    
    // Get current sensitivity (mV/A)
    float getSensitivity();
    
  private:
    uint8_t _pin;              // Analog input pin
    float _vRef;               // Reference voltage
    uint8_t _adcResolution;    // ADC resolution in bits
    uint16_t _adcMax;          // Maximum ADC value
    float _sensitivity;        // Sensor sensitivity (V/A) - 0.4V/A for TMCS1108A4B
    float _zeroOffset;         // Zero current voltage offset (typically VCC/2)
    
    // Convert ADC reading to voltage
    float adcToVoltage(int adcValue);
};

#endif
