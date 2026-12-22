# Smart Parking System

Arduino-based parking system with entry/exit detection, a servo gate
and a 7-segment display showing available slots.

![Project setup](project.jpg)

## Features
- Detects entry and exit from the order in which two sensors trigger
- Opens and closes the gate automatically
- Shows available slots (maximum 6)
- Blocks entry when parking is full
- Resets if the second sensor is not triggered within 2 seconds

## Components
- Arduino Uno
- 2 push switches (simulating IR sensors)
- 1 servo motor
- 1 common cathode 7-segment display
- Resistors, breadboard and jumper wires

## Pin Connections
| Component | Arduino Pin |
|---|---|
| 7-segment a, b, c, d, e, f, g | 2, 3, 4, 5, 6, 7, 8 |
| Servo signal | 9 |
| Outside sensor (S1) | 10 |
| Inside sensor (S2) | 11 |

## How It Works
- Entry: Outside sensor, then Inside sensor
- Exit: Inside sensor, then Outside sensor

## How to Run
1. Open `smart_parking_system/smart_parking_system.ino` in Arduino IDE
2. Select the board and port
3. Click Upload
4. Open Serial Monitor at 9600 baud
