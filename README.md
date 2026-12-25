# DESIGN-AND-IMPLEMENTATION-OF-CAN-BUS-BAESD-VEHICLE-DASHBOARD-USING-LPC2129

A major project demonstrating vehicle dashboard functions with three ARM7 LPC2129 microcontrollers communicating over the CAN bus.

## Features
- Left and right indicator control using shifting LED patterns
- Wiper movement demonstration using a servo motor
- Dashboard status shown on a 20×4 LCD
- Communication between controllers over CAN

## System Architecture

| Node | Role | Hardware |
|------|------|----------|
| Controller 1 | Transmitter | Switches, 20×4 LCD |
| Controller 2 | Indicator receiver | 8 onboard active-low LEDs |
| Controller 3 | Wiper receiver | Servo motor |

## Working
1. The transmitter reads the physical switches.
2. It shows the selected operation on the LCD.
3. It sends the corresponding message over the CAN bus.
4. The indicator node or wiper node acts on the message.

## Components Used
- 3 × LPC2129 boards
- CAN transceivers
- 20×4 alphanumeric LCD
- Switches
- 8 onboard LEDs
- Servo motor

## Software
- Embedded C

## Demo
Add your video link or photos here.

## Author
**Dhivakar S**  
Vector Institute, Chennai | Vector ID: V26CE1S5  
Course: Embedded System
Wiper movement demonstration using a servo motor
Dashboard status shown on a 20×4 LCD
Communication between controllers over CAN
