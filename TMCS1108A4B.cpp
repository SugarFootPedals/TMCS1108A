/*
  TMCS1108A4B.cpp - Arduino library for Texas Instruments TMCS1108A4BQDRQ1 current sensor
  
  Author: Copilot
  License: MIT
*/

#include "TMCS1108A4B.h"

TMCS1108A4B::TMCS1108A4B(uint8_t pin, float vRef, uint8_t adcResolution) {
  _pin = pin;
  _vRef = vRef;
  _adcResolution = adcResolution;
  _adcMax = (1 << adcResolution) - 1;  // e.g., 1023 for 10-bit, 4095 for 12-bit
  _sensitivity = 0.4;  // 400mV/A = 0.4V/A for TMCS1108A4B
  _zeroOffset = _vRef / 2.0;  // Default to VCC/2
}

void TMCS1108A4B::begin() {
  pinMode(_pin, INPUT);
  // Auto-calibrate on startup
  calibrate(100);
}

void TMCS1108A4B::calibrate(uint16_t samples) {
  long sum = 0;
  for (uint16_t i = 0; i < samples; i++) {
    sum += analogRead(_pin);
    delayMicroseconds(100);  // Small delay between readings
  }
  int avgADC = sum / samples;
  _zeroOffset = adcToVoltage(avgADC);
}

float TMCS1108A4B::readCurrent() {
  float voltage = readVoltage();
  float current = (voltage - _zeroOffset) / _sensitivity;
  return current;
}

float TMCS1108A4B::readCurrentAvg(uint16_t samples) {
  float sum = 0;
  for (uint16_t i = 0; i < samples; i++) {
    sum += readCurrent();
    delayMicroseconds(100);  // Small delay, respects 80kHz bandwidth
  }
  return sum / samples;
}

float TMCS1108A4B::readCurrentRMS(uint16_t samples) {
  float sumSquares = 0;
  
  for (uint16_t i = 0; i < samples; i++) {
    float current = readCurrent();
    sumSquares += current * current;
    delayMicroseconds(100);  // Small delay between readings
  }
  
  return sqrt(sumSquares / samples);
}

float TMCS1108A4B::readCurrentPeak(uint16_t samples) {
  float maxCurrent = 0;
  
  for (uint16_t i = 0; i < samples; i++) {
    float current = abs(readCurrent());
    if (current > maxCurrent) {
      maxCurrent = current;
    }
    delayMicroseconds(100);  // Small delay between readings
  }
  
  return maxCurrent;
}

int TMCS1108A4B::readRawADC() {
  return analogRead(_pin);
}

float TMCS1108A4B::readVoltage() {
  int rawADC = analogRead(_pin);
  return adcToVoltage(rawADC);
}

void TMCS1108A4B::setZeroOffset(float offset) {
  _zeroOffset = offset;
}

float TMCS1108A4B::getZeroOffset() {
  return _zeroOffset;
}

float TMCS1108A4B::getSensitivity() {
  return _sensitivity;
}

float TMCS1108A4B::adcToVoltage(int adcValue) {
  return (adcValue * _vRef) / _adcMax;
}
