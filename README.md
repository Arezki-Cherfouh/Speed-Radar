# Ultrasonic Speed Radar

A two-sensor speed measurement system that calculates object velocity by timing passage between two ultrasonic detectors.

## Features

- **Dual-Sensor Timing**: Measures time between sensor triggers
- **Speed Calculation**: Converts time + known gap to km/h
- **Direction Detection**: Shows left-to-right or right-to-left
- **OLED Display**: 128x64 screen shows all data in real-time
- **Speed Alert**: Buzzer triggers when over 15 km/h
- **Auto-Reset**: Waits for both sensors clear before rearming

## Hardware Required

- Arduino (Uno/Nano/Mega)
- 2x HC-SR04 Ultrasonic Sensors
- SSD1306 OLED Display (128x64, I2C)
- Passive buzzer
- Power supply
- Jumper wires
- Mounting structure (10cm sensor spacing)

## Wiring Diagram

```
Sensor 1 (Left):
  VCC  → 5V
  GND  → GND
  Trig → Pin 2
  Echo → Pin 3

Sensor 2 (Right):
  VCC  → 5V
  GND  → GND
  Trig → Pin 4
  Echo → Pin 5

OLED (I2C):
  VCC  → 5V
  GND  → GND
  SDA  → A4 (Uno) / D21 (Mega)
  SCL  → A5 (Uno) / D22 (Mega)

Buzzer:
  Positive → Pin 8
  Negative → GND
```

## How It Works

### Measurement Logic

1. **Sensor Placement**: Mount sensors exactly 10cm apart
2. **Detection**: First triggered sensor records timestamp
3. **Timing**: Second triggered sensor records second timestamp
4. **Calculation**: Speed = Gap distance ÷ Time difference
5. **Direction**: Determined by which sensor triggered first

### Speed Formula

```
Speed (cm/s) = 10cm ÷ Δt (seconds)
Speed (km/h) = Speed(cm/s) × 0.036
```

## Configuration

### Adjust Sensor Gap

```cpp
const float SENSOR_GAP = 10.0;     // Distance between sensors (cm)
```

### Change Speed Limit

```cpp
const float SPEED_LIMIT_KMH = 15.0;  // Trigger buzzer above this
```

### Modify Detection Range

```cpp
const int TRIGGER_DIST = 20;  // Detection threshold (cm)
```

## Installation

1. Mount sensors exactly 10cm apart on straight path
2. Connect all components per wiring diagram
3. Upload code to Arduino
4. Power on system - "READY..." displays
5. Move object past sensors to trigger measurement

## Display Output Example

```
DIR: L >> R
12.3 km/h

(When over speed limit, adds:)
! OVER SPEED !
```

## Serial Debug (Add if needed)

```cpp
Serial.begin(9600);
Serial.print("Speed: ");
Serial.println(speedKMH);
```

## Calibration Tips

### Accurate Spacing

- Measure sensor center-to-center precisely
- Adjust `SENSOR_GAP` in code if spacing differs

### Timeout Handling

- 30ms pulseIn timeout prevents hanging
- Returns 400cm if no object detected

### Noise Reduction

- Add small capacitors across sensor power
- Use shielded cables for long runs

## Troubleshooting

| Problem               | Solution                                |
| --------------------- | --------------------------------------- |
| No detection          | Check trigger/echo pins; reduce timeout |
| Incorrect speeds      | Verify sensor spacing; calibrate gap    |
| False triggers        | Increase `TRIGGER_DIST`; add hysteresis |
| Display not working   | Check I2C address (0x3C or 0x3D)        |
| Always shows 0.0 km/h | Check sensor alignment; swap sensors    |

## Applications

- Educational physics experiments
- Model car speed traps
- Conveyor belt monitoring
- Sports training (running speed)
- Automatic door safety checks

## Customization Ideas

### Add Data Logging

```cpp
// Store speeds in EEPROM
EEPROM.put(index, speedKMH);
```

### Multiple Speed Limits

```cpp
if (speedKMH > 30) {
  tone(BUZZER_PIN, 2000);  // High-pitch for extreme speed
} else if (speedKMH > 15) {
  tone(BUZZER_PIN, 1000);  // Medium alert
}
```

### Average Speed Display

```cpp
// Store last 5 readings and display average
```

## License

MIT - Free for learning and modification

```

```
