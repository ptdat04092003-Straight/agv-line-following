# Line Following AGV Robot

## Overview
This project is a line-following Automated Guided Vehicle (AGV) using Arduino. The robot is designed to follow a predefined path using sensor-based navigation.

## System Description
The robot uses line sensors to detect the path and adjusts motor speed and direction accordingly to stay on track.

## Components
- Arduino (microcontroller)
- Line sensors (IR sensors)
- Motor driver
- DC motors

## Working Principle
- Sensors detect the line position (left/right/center)
- Arduino processes sensor signals
- Control logic adjusts motor speed:
  - Move forward when centered
  - Turn left/right when deviating

## Features
- Automatic path tracking
- Real-time sensor-based control
- Simple and efficient navigation logic

## Technologies Used
- Arduino IDE (C/C++)
- Embedded control logic

## Author
- Pham Tien Dat
