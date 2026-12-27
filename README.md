# Wearable Vital Sign and Sleep Monitoring — Educational Prototype
ESP32 optical pulse and motion sensing using MAX30102 and MPU6050.

![Wiring overview](hardware/circuit-diagram.svg)

## Features
Optical beat detection, smoothed experimental BPM, contact threshold, stale pulse suppression, acceleration and gyroscope based stillness detection, serial output.

## Setup
Install SparkFun MAX3010x Pulse and Proximity Sensor Library (MAX30105 class supports MAX30102), Adafruit MPU6050, Adafruit Unified Sensor and Adafruit BusIO. Select ESP32 in Arduino IDE. Open [WearableMonitor.ino](WearableMonitor/WearableMonitor.ino), follow [wiring](hardware/connections.md), and use Serial Monitor at 115200 baud.

## Limitations
Not a medical device. No SpO2, clinical alerts, sleep staging or sleep diagnosis. Prolonged stillness (60 seconds) is not proof of sleep. Contact threshold and motion thresholds are illustrative. Pulse estimates may be inaccurate, especially during movement; FIFO timing can introduce error. Sensor startup failures require restart. Compilation and hardware testing pending. No personal data is uploaded.

Author: Sivasahoo
