# Smart Cane

## Overview
Smart Cane is an Arduino-based assistive device designed to help visually impaired individuals navigate safely. It uses ultrasonic sensors to detect obstacles and provides real-time feedback through vibration and auditory alerts.

## Features
- **Obstacle Detection**: Detects obstacles at varying distances (far, medium, close)
- **Water Detection**: Alerts user to the presence of water
- **Multi-sensory Feedback**: Combines vibration patterns and buzzer tones for intuitive feedback
- **Distance-based Response**: Different alert intensities based on obstacle proximity

## Hardware Components
- Arduino Microcontroller
- Ultrasonic Sensor (HC-SR04)
- Water Sensor
- Vibration Motor
- Buzzer
- Connecting wires and breadboard

## Pin Connections

| Component | Pin |
|-----------|-----|
| Ultrasonic Trigger | 2 |
| Ultrasonic Echo | 3 |
| Water Sensor | A0 |
| Vibration Motor | 9 |
| Buzzer | 10 |

## Distance Thresholds

| Distance Range | Category | Response |
|---|---|---|
| 0-20 cm | **CLOSE** | Strong vibration + Low buzzer tone (500 Hz) |
| 21-50 cm | **MEDIUM** | Faster vibration + Medium buzzer tone (1000 Hz) |
| 51-100 cm | **FAR** | Slow vibration only |
| >100 cm | **Clear** | No feedback |

## Water Detection

- **Threshold**: 500 (adjustable)
- **Alert**: High-pitched buzzer tone (2000 Hz) + continuous vibration
- **Purpose**: Warns user of water obstacles (puddles, wet surfaces)

## How It Works

1. **Continuous Monitoring**: The device continuously measures distance and water levels
2. **Obstacle Detection**: Ultrasonic sensor calculates distance based on sound wave reflection
3. **Feedback Generation**: 
   - For obstacles: Vibration pattern and buzzer tone based on distance
   - For water: High-frequency alert with vibration
4. **Serial Output**: Sends distance and water sensor readings to Serial Monitor (9600 baud)

## Feedback Patterns

### Vibration Patterns
- **Pattern 1 (Far)**: 300ms ON, 300ms OFF (slow pulse)
- **Pattern 2 (Medium)**: 150ms ON, 150ms OFF (faster pulse)
- **Pattern 3 (Close)**: 500ms continuous vibration

### Buzzer Tones
- **Water Alert**: 2000 Hz for 200ms
- **Medium Obstacle**: 1000 Hz for 150ms
- **Close Obstacle**: 500 Hz for 300ms

## Configuration

To adjust sensitivity, modify these constants in the code:

```cpp
#define CLOSE_DISTANCE 20      // Obstacle too close
#define MEDIUM_DISTANCE 50     // Moderate distance
#define FAR_DISTANCE 100       // Far obstacle
#define WATER_THRESHOLD 500    // Water sensor sensitivity
```

## Installation & Usage

1. Connect all components to the Arduino according to pin definitions
2. Upload the sketch to your Arduino board
3. Power on the device
4. The cane will start detecting obstacles and water
5. Use Serial Monitor (9600 baud) to view real-time sensor readings

## Serial Output
```
Distance: XX cm | Water: XXX
```

## Future Enhancements
- GPS integration for navigation
- Mobile app connectivity
- Adjustable feedback intensity
- Multiple alert modes
- Battery level indicator

## License
Open source project for assistive technology

## Author
Smart Cane Project
