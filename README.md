I asked Github CoPilot to build an Arduino Library for this current sensor for use in a project I'm building.

# TMCS1108A4B Arduino Library

Arduino library for the Texas Instruments **TMCS1108A4BQDRQ1** Hall-effect current sensor.

## Features

- ✅ Accurate math based on 400mV/A sensitivity
- ✅ Minimal noise filtering to preserve 80kHz bandwidth
- ✅ Bidirectional current measurement (±5.6A)
- ✅ DC current measurement
- ✅ AC current measurement (RMS and peak)
- ✅ Auto-calibration for zero-current offset
- ✅ Configurable for 3.3V or 5V systems
- ✅ Support for different ADC resolutions

## Sensor Specifications

- **Part Number**: TMCS1108A4BQDRQ1
- **Type**: Bidirectional Hall-effect current sensor
- **Sensitivity**: 400mV/A
- **Current Range**: ±5.6A
- **Bandwidth**: 80kHz
- **Operating Voltage**: 3.3V or 5V

## Installation

### Arduino IDE

1. Download this repository as a ZIP file
2. In Arduino IDE: Sketch → Include Library → Add .ZIP Library
3. Select the downloaded ZIP file
4. Restart Arduino IDE

### Manual Installation

1. Download this repository
2. Copy the folder to your Arduino libraries directory:
   - Windows: `Documents\Arduino\libraries\`
   - Mac: `~/Documents/Arduino/libraries/`
   - Linux: `~/Arduino/libraries/`
3. Restart Arduino IDE

## Hardware Connections

```
TMCS1108A4B  →  Arduino
-------------------------
VCC          →  5V (or 3.3V)
GND          →  GND
OUT          →  A0 (or any analog pin)
```

**Important**: The sensor output is typically VCC/2 at zero current. Positive current increases the voltage, negative current decreases it.

## Usage

### Basic Example

```cpp
#include <TMCS1108A4B.h>

// Create sensor: pin A0, 5V reference, 10-bit ADC
TMCS1108A4B sensor(A0, 5.0, 10);

void setup() {
  Serial.begin(9600);
  sensor.begin();  // Auto-calibrates
}

void loop() {
  float current = sensor.readCurrent();
  Serial.print("Current: ");
  Serial.print(current, 3);
  Serial.println(" A");
  delay(500);
}
```

### Constructor Parameters

```cpp
TMCS1108A4B(pin, vRef, adcResolution)
```

- **pin**: Analog pin number (e.g., A0)
- **vRef**: Reference voltage - 5.0 for 5V systems, 3.3 for 3.3V systems
- **adcResolution**: ADC bits - 10 for most Arduinos, 12 for Arduino Due/Zero

### Methods

#### `void begin()`
Initialize the sensor and perform automatic calibration. Call this in `setup()`.

#### `void calibrate(uint16_t samples = 100)`
Calibrate the zero-current offset. Ensure no current is flowing during calibration.

#### `float readCurrent()`
Read instantaneous current in Amps. Fast, minimal filtering.

#### `float readCurrentAvg(uint16_t samples = 10)`
Read averaged current over multiple samples for stability without over-filtering.

#### `float readCurrentRMS(uint16_t samples = 100)`
Calculate RMS current, ideal for AC measurements.

#### `float readCurrentPeak(uint16_t samples = 100)`
Find peak current magnitude over a sampling window.

#### `float readVoltage()`
Read the raw voltage at the sensor output.

#### `int readRawADC()`
Read the raw ADC value.

#### `void setZeroOffset(float offset)`
Manually set the zero-current voltage offset.

#### `float getZeroOffset()`
Get the current zero-current voltage offset.

#### `float getSensitivity()`
Get the sensor sensitivity (0.4 V/A for TMCS1108A4B).

## Examples

Four complete examples are included:

1. **BasicReading** - Simple current reading
2. **AveragedReading** - Averaged measurements for stability
3. **RMSReading** - AC current measurement with RMS and power calculation
4. **HighSpeedMonitoring** - Fast sampling to leverage 80kHz bandwidth

## Key Differences from ACS712 Library

This library addresses the issues mentioned with ACS712 libraries:

### ✅ Correct Math
- Uses accurate 400mV/A sensitivity for TMCS1108A4B
- Proper voltage-to-current conversion: `I = (V_out - V_zero) / sensitivity`
- No incorrect scaling factors

### ✅ Minimal Filtering
- Default methods use minimal averaging (10 samples or less)
- No heavy low-pass filtering that would compromise the 80kHz bandwidth
- High-speed reading method available for transient capture
- User controls the amount of averaging needed for their application

### ✅ Flexible Sampling
- Choose sample count based on your needs
- Fast response for transient detection
- More samples available when stability is needed
- Respects the sensor's 80kHz bandwidth capability

## Troubleshooting

### Readings drift or show offset
- Run calibration when no current is flowing: `sensor.calibrate(200)`
- Ensure stable power supply to the sensor
- Check that vRef matches your actual reference voltage

### Noisy readings
- Add a small capacitor (0.1µF) near the sensor's VCC and GND
- Use `readCurrentAvg()` with more samples if needed
- Check for proper grounding

### Wrong current readings
- Verify vRef parameter matches your system (5.0 or 3.3V)
- Verify ADC resolution parameter (10 or 12 bits)
- Check sensor wiring and connections

### For 3.3V systems
```cpp
TMCS1108A4B sensor(A0, 3.3, 10);  // Change vRef to 3.3
```

## License

MIT License - Feel free to use and modify

## References

- [TMCS1108 Datasheet](https://www.ti.com/product/TMCS1108)
- Texas Instruments Precision Current Sensing Application Notes


