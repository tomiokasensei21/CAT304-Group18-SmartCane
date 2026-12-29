# Smart Cane: Real-Time Obstacle and Supplementary Near-Ground Object Detection and Haptic Alert System for Visually Impaired Individuals

An Arduino-based assistive cane designed to support safer and more independent navigation for visually impaired individuals through ultrasonic obstacle detection, supplementary infrared sensing, and vibration-based feedback.

## 1. Project Overview

The Smart Cane uses an Arduino Uno to coordinate two sensors, a three-position mode switch, and a vibration motor.

The **HC-SR04 ultrasonic sensor** acts as the primary forward obstacle detector, while the **FC-51 infrared sensor** provides supplementary detection of nearby reflective objects. When a detection condition is identified, the system activates a vibration motor to communicate the corresponding alert to the user.

The system provides two operating modes with different ultrasonic detection ranges:

- **Indoor Mode:** Maximum detection range of 120 cm.
- **Outdoor Mode:** Maximum detection range of 200 cm.

A third position, **OFF Mode**, disables the detection system.

## 2. Project Features

- Real-time forward obstacle detection using the HC-SR04 ultrasonic sensor.
- Supplementary reflective-object detection using the FC-51 IR sensor.
- Indoor and Outdoor modes with configurable ultrasonic detection ranges.
- Three-position switch for operating mode selection.
- Different vibration patterns for different alert levels.
- Ultrasonic alert prioritisation over supplementary IR detection.
- OFF and INVALID mode handling to prevent unintended vibration alerts.
- Serial Monitor output for system monitoring and debugging.

## 3. Hardware Components

| Component | Function |
|---|---|
| Arduino Uno | Main controller |
| HC-SR04 Ultrasonic Sensor | Primary forward obstacle detection |
| FC-51 IR Sensor | Supplementary reflective-object detection |
| Three-Position Switch | Indoor, Outdoor and OFF mode selection |
| Vibration Motor Module | Provides tactile feedback |
| Jumper Wires | Hardware connections |
| Power Supply | Supplies power to the system |

## 4. Hardware Pin Configuration

| Arduino Pin | Component | Connection |
|---|---|---|
| D2 | Indoor Switch | Indoor mode input |
| D3 | Outdoor Switch | Outdoor mode input |
| D6 | HC-SR04 | ECHO |
| D7 | HC-SR04 | TRIG |
| D9 | Vibration Motor Module | Motor control |
| A0 | FC-51 IR Sensor | OUT |
| 5V | Supported modules | Power supply |
| GND | All modules | Common ground |

**Note:** The FC-51 OUT signal is read as a digital input using `digitalRead()`, even though it is connected to the Arduino A0 pin.

## 5. System Operating Modes

The system uses a three-position switch connected to D2 and D3.

| D2 | D3 | Operating Mode | System Behaviour |
|---|---|---|---|
| LOW | HIGH | INDOOR | Ultrasonic range set to 120 cm |
| HIGH | LOW | OUTDOOR | Ultrasonic range set to 200 cm |
| HIGH | HIGH | OFF | Detection disabled and motor OFF |
| LOW | LOW | INVALID | Error-handling state; detection disabled and motor OFF |

**INVALID Mode:** This state is included for error handling. The switch configuration is intended to activate only one of the Indoor or Outdoor inputs at a time. If both inputs are LOW simultaneously, the controller identifies an invalid switch condition and disables detection-related alerts.

## 6. Sensor and Alert Logic

The system applies priority-based alert selection.

1. The Arduino reads the selected operating mode.
2. The HC-SR04 measures the distance to an obstacle within the configured range.
3. The controller classifies the ultrasonic reading into an alert level.
4. The FC-51 provides supplementary reflective-object detection.
5. The controller selects the final alert based on the detection results.
6. The vibration motor produces the corresponding feedback.

**Alert prioritisation:**

- Ultrasonic alerts take priority over IR detection.
- The IR alert is selected only when there is no active ultrasonic alert and IR detection is confirmed.
- No detection-related vibration is generated in OFF or INVALID mode.

## 7. Vibration Feedback Patterns

| Alert Level | Vibration Pattern |
|---|---|
| LOW | Single pulse |
| MEDIUM | Double pulse |
| IR | Triple pulse |
| CRITICAL | Continuous vibration |
| NONE | Motor OFF |

The vibration motor provides tactile feedback so users can receive alerts without relying on loud sound alarms.

## 8. Software Structure

The project uses modular programming to separate the main controller from individual hardware functions.

| File | Responsibility |
|---|---|
| `main.ino` | Main program and overall system coordination |
| `SmartCaneConfig.h` | Pin definitions, constants and shared configurations |
| `mode_switch.h` / `mode_switch.cpp` | Operating mode selection and detection range |
| `ultrasonic.h` / `ultrasonic.cpp` | HC-SR04 distance measurement and alert classification |
| `ir_sensor.h` / `ir_sensor.cpp` | FC-51 digital detection and debounce handling |
| `vibration.h` / `vibration.cpp` | Vibration motor control and alert patterns |

## 9. Software Requirements

- Arduino IDE
- Arduino Uno board
- USB cable for programming and Serial Monitor communication

The project uses Arduino's built-in functions and libraries. No external database or internet connection is required for normal system operation.

## 10. Installation and Setup

1. Download or clone this repository.
2. Open the project source files in Arduino IDE.
3. Ensure all `.ino`, `.h`, and `.cpp` files are placed in the appropriate Arduino sketch directory.
4. Connect the hardware components according to the pin configuration table.
5. Connect the Arduino Uno to the computer using a USB cable.
6. Select **Arduino Uno** under Tools → Board.
7. Select the correct port under Tools → Port.
8. Upload the program to the Arduino Uno.
9. Open the Serial Monitor and set the baud rate to **9600**.
10. Select the desired operating mode using the physical switch.

## 11. Serial Monitor

The Serial Monitor displays the system's operating status, including:

- Selected operating mode.
- Ultrasonic distance reading.
- Maximum detection range.
- IR sensor status.
- Ultrasonic alert level.
- Final selected alert.

The Serial Monitor is intended for system monitoring and debugging. The vibration motor remains the primary feedback output for the user.

## 12. Testing and Evaluation

The system is evaluated through unit testing, integration testing, and system testing.

Testing focuses on:

- HC-SR04 distance measurement and alert classification.
- FC-51 reflective-object detection.
- Vibration motor response for each alert pattern.
- Indoor and Outdoor mode selection.
- Ultrasonic and IR alert prioritisation.
- OFF mode operation.
- INVALID switch-condition handling.

Test observations and supporting evidence are documented in the project report.

## 13. System Limitations

- The HC-SR04 detection performance may be affected by obstacle shape, surface, angle, and environmental conditions.
- The FC-51 detects reflected infrared signals and cannot reliably identify water, puddles, or wet and dry surface conditions.
- The system is an assistive supplementary device and does not replace a conventional white cane or other established mobility aids.
- The prototype requires further refinement and evaluation before practical deployment.

## 14. Project Information

**Project Title:** Real-Time Obstacle and Surface Hazard Detection and Haptic Alert System for Visually Impaired Individuals

**Course:** CAT304

**Project Type:** Arduino-Based Embedded System

**Sustainable Development Goal:** SDG 3 – Good Health and Well-being

---

*Developed as part of the CAT304 academic project.*
