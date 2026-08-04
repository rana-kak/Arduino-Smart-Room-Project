# Arduino-Based Smart Environment Monitoring System with IR Remote

An Arduino Uno project that monitors environmental conditions and automatically controls connected devices. 
The system supports **Automatic**, **Eco**, and **Manual** operating modes, allowing users to monitor temperature, ambient light, and fire detection while controlling devices through an IR remote.

This project was developed as part of a university Embedded Systems / Arduino course.

---

## Features

- 🌡️ Temperature monitoring using a DHT11 sensor
- 💡 Automatic lighting control using an LDR
- 🔥 Fire detection using a flame sensor
- 🚨 Automatic buzzer and water pump activation during fire detection
- 🌀 DC fan control for cooling
- 🔥 Heater simulation using an LED
- 🌈 RGB LED status indication
- 📺 LCD display showing system status and sensor readings
- 🎮 IR remote control for user interaction

### Operating Modes

**Automatic Mode**
- Monitors temperature and light continuously.
- Controls the fan, heater, and lighting automatically.
- RGB LED cycles continuously.
- Temperature and light thresholds can be adjusted using the remote.

**Eco Mode**
- Uses wider temperature thresholds.
- Reduces lighting brightness to save power.
- Disables RGB lighting.
- Maintains automatic monitoring with reduced energy consumption.

**Manual Mode**
- Allows direct control of:
  - Fan
  - Heater
  - Lighting LED
  - RGB LED
- Useful for testing, maintenance, and demonstrations.

---

## Hardware Components

- Arduino Uno
- DHT11 Temperature Sensor
- Flame Sensor
- LDR (Light Dependent Resistor)
- IR Receiver
- IR Remote Control
- 16×2 I2C LCD
- DC Fan
- Mini Water Pump
- Active Buzzer
- RGB LED
- White LED (heater simulation)
- Breadboard
- NPN Transistors (motor drivers)
- Flyback Diodes
- External battery pack for motors

---

## System Workflow

1. Read sensor values.
2. Check for fire detection.
3. If fire is detected:
   - Activate buzzer.
   - Activate water pump.
4. Otherwise:
   - Execute the selected operating mode.
5. Repeat continuously.

The fire protection system remains active regardless of the selected operating mode.

---

## Documentation

Additional documentation is available in the **Documents/** folder:

| Flow Chart | Circuit Diagram |
|------------|-----------------|
| ![](Documents/FlowChart.png) | ![](Documents/Tinkercard-Circuit.png) |

---



---

## Technologies Used

- Arduino C++
- Arduino IDE
- Tinkercad (Circuit Design)

---

## Future Improvements

Potential future enhancements include:

- Wi-Fi or Bluetooth connectivity
- Mobile application for remote monitoring
- Cloud-based data logging
- Smoke and gas sensors
- Real-time notifications
- Servo-controlled window opening
- Automatic irrigation system

---

## Author

Developed by **Rana Kak** as part of a Computer Science undergraduate project.
