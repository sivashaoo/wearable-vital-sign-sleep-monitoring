# Hardware connections
| Module | ESP32 |
|---|---|
| MAX30102 SDA / SCL | GPIO21 / GPIO22 |
| MPU6050 SDA / SCL | GPIO21 / GPIO22 |
| Both GND | GND |
| Both VCC | Per breakout datasheet; 3.3 V logic compatible |

Expected addresses: MAX30102 0x57, MPU6050 0x68 (AD0 low). Verify exact breakout supply requirements; raw MAX30102 chips require different supply rails. I2C pull-ups must go to 3.3 V, not 5 V. Check existing pull-ups before adding any. Use an enclosed USB power bank for wearable experiments, not exposed mains-powered wiring.