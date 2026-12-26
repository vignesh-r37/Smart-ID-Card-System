# Smart ID Card System

An RFID-based Smart ID Card System developed using Arduino. The project provides automated entry and exit access using RFID authentication and IR sensor detection.

## Features

- RFID-based student identification.
- Authorized and unauthorized access detection.
- Automatic entry door control using a servo motor.
- IR sensor-based automatic exit door control.
- LCD display for student information.
- LED indication for access status.

## Components Required

| Component | Quantity |
|---|---:|
| Arduino Uno | 1 |
| MFRC522 RFID Module | 1 |
| RFID Cards/Tags | As required |
| 16x2 I2C LCD | 1 |
| Servo Motors | 2 |
| IR Sensor | 1 |
| LED | 1 |
| Jumper Wires | As required |
| Power Supply | As required |

## Pin Configuration

| Component | Arduino Pin |
|---|---|
| RFID SDA / SS | 10 |
| RFID RST | 9 |
| RFID MOSI | 11 |
| RFID MISO | 12 |
| RFID SCK | 13 |
| Entry Servo | 7 |
| Exit Servo | 6 |
| IR Sensor | 5 |
| LED | 2 |
| LCD SDA | A4 |
| LCD SCL | A5 |

## Required Arduino Libraries

- MFRC522
- LiquidCrystal_I2C
- Servo
- SPI
- Wire

SPI and Wire are included with the Arduino environment.

## Working Principle

1. The student scans their RFID card at the entry reader.
2. The Arduino checks the card UID against the authorized user list.
3. If authorized, the LCD displays the student information and the entry servo opens.
4. If unauthorized, access is denied.
5. At the exit, the IR sensor detects a person and activates the exit servo.

## How to Use

1. Install the required Arduino libraries.
2. Connect the components according to the pin configuration.
3. Add authorized RFID card details to the local code.
4. Upload the program to Arduino Uno.
5. Scan an RFID card to test the entry system.

## Note

Use placeholder student information in the public source code. Do not publish real student details or RFID card identifiers.

## Project Category

Embedded Systems | RFID | Arduino | Automation

