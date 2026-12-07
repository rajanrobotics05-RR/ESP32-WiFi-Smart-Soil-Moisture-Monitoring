ESP32 Wi-Fi Smart Soil Moisture Monitoring System

Rajan Robotics | ESP32 Project 11

Overview

This project demonstrates an IoT-based soil moisture monitoring system using an ESP32 DevKit V1 and a capacitive soil moisture sensor.

The sensor measures changes in soil moisture and provides an analog output. ESP32 reads this value and classifies the soil condition as Dry, Moist or Wet.

A Wi-Fi web dashboard allows users to monitor the sensor readings and soil condition using a smartphone or computer.

The ESP32 operates as a Wi-Fi Access Point, so no external internet connection is required.

Features

- Capacitive soil moisture sensing
- Live analog sensor readings
- Dry / Moist / Wet soil classification
- Smartphone-accessible web dashboard
- Automatic dashboard refresh
- ESP32 Wi-Fi Access Point
- No internet connection required

Components Required

Component| Quantity
ESP32 DevKit V1| 1
Capacitive soil moisture sensor| 1
Breadboard| 1
Jumper wires| 3
Plant and soil| 1

Circuit Connections

Sensor Pin| ESP32 Pin
VCC| 3.3V
GND| GND
AO / AOUT| GPIO 34

Important: Confirm that the sensor's analog output does not exceed the ESP32's 3.3V GPIO input limit. Powering the sensor from 3.3V is recommended for this connection arrangement.

Wi-Fi Configuration

Parameter| Value
Wi-Fi SSID| Rajan_Robotics
Password| RR123456
ESP32 IP Address| 192.168.4.1
Dashboard URL| http://192.168.4.1

Working Principle

1. The capacitive sensor detects changes in soil moisture.
2. The sensor produces an analog output.
3. ESP32 reads the analog value through GPIO 34.
4. The program compares the reading with calibrated thresholds.
5. The soil condition is classified as Dry, Moist or Wet.
6. The smartphone dashboard displays the current reading and condition.

Sensor Calibration

Sensor readings vary depending on the sensor model, soil type, placement and supply voltage.

1. Record the reading in dry soil.
2. Record the reading in moderately moist soil.
3. Record the reading in thoroughly wet soil.
4. Adjust "DRY_THRESHOLD" and "WET_THRESHOLD" in the Arduino sketch.
5. Verify whether higher or lower readings indicate wetter soil.
6. Set "WET_IS_LOWER" accordingly.

The dashboard displays raw ADC values. The classification is an approximate indication and is not a calibrated measurement of volumetric water content.

Arduino IDE Setup

1. Install the ESP32 board package.
2. Select ESP32 Dev Module.
3. Connect ESP32 to the computer.
4. Open "ESP32_Soil_Moisture_Monitor.ino".
5. Select the correct COM port.
6. Upload the program.
7. Open Serial Monitor at 115200 baud.

No additional Arduino libraries are required.

How to Use

1. Assemble the circuit according to the connection table.
2. Insert the sensor into the plant's soil.
3. Upload the Arduino program.
4. Connect your smartphone to "Rajan_Robotics".
5. Enter the password "RR123456".
6. Open "http://192.168.4.1".
7. Monitor the soil sensor reading and condition.

Applications

- Indoor plant monitoring
- Home gardening
- Smart agriculture demonstrations
- Greenhouse monitoring prototypes
- IoT and embedded systems education

Learning Outcomes

- Capacitive sensor interfacing
- ESP32 analog input and ADC
- Sensor calibration
- Conditional programming
- Wi-Fi Access Point configuration
- Web server implementation
- Real-time IoT monitoring

Future Improvements

- Automatic plant watering using a pump
- OLED display for local readings
- Multiple soil moisture sensors
- Historical moisture readings
- Cloud-based plant monitoring
- Low-moisture notifications

Project Information

Project: ESP32 Project 11
Developed by: Rajan Robotics
Category: ESP32 | IoT | Smart Agriculture
Hardware: ESP32 DevKit V1

![ESP32 Smart Soil Moisture Monitoring](ESP32_Soil_Moisture_Monitoring.png)

Vision to Reality – Rajan Robotics
