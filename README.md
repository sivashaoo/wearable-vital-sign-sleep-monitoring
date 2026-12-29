# Wearable Vital Sign and Sleep Monitoring — Educational Prototype
ESP32 optical pulse and motion sensing using MAX30102 and MPU6050.

![Wiring overview](hardware/circuit-diagram.svg)

## Components Required

| Quantity | Component | Purpose |
| --- | --- | --- |
| 1 | ESP32 DevKit | Controller |
| 1 | MAX30102 breakout (3.3 V logic compatible) | Optical pulse sensing |
| 1 | MPU6050 breakout (3.3 V logic compatible) | Motion sensing |
| 2, if absent | Appropriate I²C pull-up resistors to 3.3 V | SDA/SCL pull-ups |
| 1 | Enclosed USB power bank and cable | Low-voltage power |
| As needed | Jumper wires / secure module mounting | Bench connections |

## Features
Optical beat detection, smoothed experimental BPM, contact threshold, stale pulse suppression, acceleration and gyroscope based stillness detection, serial output.

## Setup
Install SparkFun MAX3010x Pulse and Proximity Sensor Library (MAX30105 class supports MAX30102), Adafruit MPU6050, Adafruit Unified Sensor and Adafruit BusIO. Select ESP32 in Arduino IDE. Open [WearableMonitor.ino](WearableMonitor/WearableMonitor.ino), follow [wiring](hardware/connections.md), and use Serial Monitor at 115200 baud.

## Limitations
Not a medical device. No SpO2, clinical alerts, sleep staging or sleep diagnosis. Prolonged stillness (60 seconds) is not proof of sleep. Contact threshold and motion thresholds are illustrative. Pulse estimates may be inaccurate, especially during movement; FIFO timing can introduce error. Sensor startup failures require restart. Compilation and hardware testing pending. No personal data is uploaded.

Author: Sivasahoo
