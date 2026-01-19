# Accident Warning System using Ultrasonic Sensor

## Project Overview
This project implements a real-time accident and distance warning system using an ultrasonic sensor and an LCD display. The system alerts drivers when objects are too close and provides a manual accident alert mode using a push button.



## Problem Statement
Road accidents and close-distance collisions are major safety concerns. Drivers need immediate visual warnings when an obstacle is too close or when an accident occurs ahead.



## System Logic
1. Ultrasonic sensor measures distance to nearby objects.
2. If distance is below a safety threshold, a warning is displayed.
3. A push button activates accident alert mode.
4. Accident alert remains active for 30 seconds.
5. Messages are displayed on a 16x2 I2C LCD.



## Hardware Used
- Arduino
- Ultrasonic Sensor (HC-SR04)
- Push Button
- I2C LCD (16x2)
- Jumper wires



## Software & Tools
- Arduino IDE
- Embedded C/C++



## Output
- Distance-based warning messages
- Accident alert notification for nearby drivers



## Applications
- Road safety systems
- Driver assistance systems
- Smart transportation solutions



## Future Improvements
- Integrate AI-based accident detection
- Add wireless alert transmission
- Combine with GPS for location-based alerts
