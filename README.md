# IoT-Based Poultry Farm Monitoring Using NodeMCU ESP8266 and KiwisIoT

## 📌 Project Overview

The IoT-Based Poultry Farm Monitoring System is designed to monitor important environmental conditions inside a poultry shed using NodeMCU ESP8266 and multiple sensors.

The system measures temperature, humidity, water tank level, and lighting conditions. Sensor readings are transmitted to the KiwisIoT cloud platform through Wi-Fi, allowing farmers to monitor poultry farm conditions remotely.

An active buzzer provides an audible alert when predefined warning conditions are detected.

## 🎯 Objectives

- Monitor poultry shed temperature.
- Measure environmental humidity.
- Monitor water tank levels.
- Detect bright and dark lighting conditions.
- Generate buzzer alerts when warning conditions occur.
- Upload sensor readings to the KiwisIoT dashboard.
- Enable remote monitoring through the internet.

## 🛠️ Hardware Requirements

| Component | Quantity |
|---|---:|
| NodeMCU ESP8266 | 1 |
| DHT11 Temperature and Humidity Sensor | 1 |
| HC-SR04 Ultrasonic Sensor | 1 |
| LDR Light Sensor Module | 1 |
| Active Buzzer | 1 |
| Breadboard | 1 |
| Jumper Wires | As required |
| USB Cable | 1 |
| 1kΩ Resistor | 1 |
| 2kΩ Resistor | 1 |

## 💻 Software Requirements

- Arduino IDE
- ESP8266 Board Package
- DHT Sensor Library by Adafruit
- Adafruit Unified Sensor Library
- KiwisIoT Arduino Library
- KiwisIoT Account
- Wi-Fi Internet Connection

## 🔌 Circuit Connections

### 1. DHT11 Temperature and Humidity Sensor

| DHT11 Pin | NodeMCU ESP8266 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| DATA | D4 |

### 2. HC-SR04 Ultrasonic Sensor

| HC-SR04 Pin | NodeMCU ESP8266 |
|---|---|
| VCC | VIN / 5V |
| GND | GND |
| TRIG | D5 |
| ECHO | D6 through voltage divider |

**Important:** The HC-SR04 ECHO output can be 5V. Use a voltage divider with a 1kΩ and 2kΩ resistor to reduce the voltage before connecting it to the NodeMCU.

### 3. LDR Light Sensor Module

| LDR Pin | NodeMCU ESP8266 |
|---|---|
| VCC | 3V3 (if supported) |
| GND | GND |
| DO | D0 |

The LDR module detects bright and dark conditions through its digital output. Adjust the onboard potentiometer to set the detection threshold.

### 4. Active Buzzer

| Buzzer Pin | NodeMCU ESP8266 |
|---|---|
| Positive (+) | D7 through a suitable driver |
| Negative (-) | GND |

Use a transistor driver if the buzzer requires more current than the NodeMCU GPIO can safely provide.

**Note:** All sensor grounds must be connected to the common NodeMCU GND.

## ⚙️ Working Principle

1. NodeMCU ESP8266 initializes all connected sensors.
2. DHT11 measures the temperature and humidity inside the poultry shed.
3. HC-SR04 measures the distance between the ultrasonic sensor and the water surface.
4. NodeMCU calculates the water tank level percentage using the configured tank depth.
5. The LDR sensor detects whether the surrounding environment is bright or dark.
6. The controller compares sensor readings with predefined warning thresholds.
7. The active buzzer turns ON when a warning condition is detected.
8. Sensor readings and alert status are transmitted to KiwisIoT through Wi-Fi.
9. Users can monitor the collected information remotely through the KiwisIoT dashboard.

## ☁️ KiwisIoT Dashboard Configuration

The system uses the following data channel mapping:

| Channel | Parameter | Unit / Value |
|---|---|---|
| 0 | Temperature | °C |
| 1 | Humidity | % |
| 2 | Water Level | % |
| 3 | Light Status | 0 = Dark, 1 = Bright |
| 4 | Alarm Status | 0 = Normal, 1 = Warning |

The channel IDs configured in the KiwisIoT dashboard must match the channel IDs used in the Arduino program.

## 🚨 Alert Conditions

The buzzer is activated when one or more configured warning conditions are detected.

| Parameter | Warning Condition |
|---|---|
| Temperature | Above 35°C |
| Humidity | Above 80% |
| Water Level | Below 20% |

These are example programming thresholds. Adjust them according to poultry age, environmental requirements, and farm conditions.

## 📂 Project Structure

```text
IoT-Based-Poultry-Farm-Monitoring/
│
├── Poultry_Farm_Monitoring/
│   └── Poultry_Farm_Monitoring.ino
│
├── Images/
│   ├── circuit-diagram.png
│   └── project-setup.png
│
├── README.md
└── LICENSE
```

## 🚀 Installation and Setup

1. Download and install Arduino IDE.
2. Install the ESP8266 board package.
3. Install the DHT Sensor Library by Adafruit.
4. Install the Adafruit Unified Sensor Library.
5. Install the KiwisIoT Arduino Library.
6. Connect all sensors to NodeMCU ESP8266 according to the circuit connections.
7. Open the Arduino sketch.
8. Enter your Wi-Fi credentials.
9. Enter your KiwisIoT Topic ID.
10. Select NodeMCU ESP8266 as the development board.
11. Select the correct COM port.
12. Verify and upload the program.
13. Open the Serial Monitor at 115200 baud.
14. Check the sensor readings and KiwisIoT dashboard.

### Wi-Fi Configuration

Update these values in the Arduino program:

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";
const char* topic = "YOUR_KIWISIOT_TOPIC_ID";
```

Replace the placeholders with your Wi-Fi credentials and KiwisIoT Topic ID.

**Security:** Do not upload your actual Wi-Fi password or private credentials to a public GitHub repository.

## 📊 Expected Serial Monitor Output

```text
===== POULTRY FARM MONITORING =====

Temperature: 32.00 C
Humidity: 65.00 %
Water Distance: 10.00 cm
Water Level: 66.67 %
Light: BRIGHT
Alarm: NORMAL

[TX] Data sent to KiwisIoT

==================================
```

*The values shown are examples. Actual sensor readings depend on the environment and tank dimensions.*

## 🔄 Data Flow

```text
DHT11 Sensor
     |
     ├── Temperature
     └── Humidity
              |
              |
HC-SR04 ------|
     |
     └── Water Level
              |
              |
LDR Sensor ---|
     |
     └── Light Status
              |
              v
       NodeMCU ESP8266
              |
       Alert Condition Check
              |
        Active Buzzer
              |
              v
          Wi-Fi
              |
              v
          KiwisIoT
              |
              v
       Cloud Dashboard
```

## 🌍 Applications

- Poultry farm environmental monitoring.
- Smart poultry shed management.
- Water tank level monitoring.
- Lighting condition monitoring.
- Smart agriculture applications.
- Small-scale poultry farm monitoring.
- IoT-based farm management systems.

## 🔮 Future Improvements

- Automatic ventilation fan control.
- Automatic lighting control.
- Water pump automation.
- Mobile notifications for warning conditions.
- Advanced environmental data analysis.
- AI-based poultry farm condition monitoring.
- Remote control of poultry shed equipment.

## 📝 Conclusion

The IoT-Based Poultry Farm Monitoring System provides a simple and cost-effective approach to monitoring poultry shed environmental conditions and water availability.

By combining NodeMCU ESP8266, DHT11, HC-SR04 ultrasonic sensor, LDR light sensor, and an active buzzer with the KiwisIoT cloud platform, the system enables remote sensor monitoring and local warning alerts.

This project demonstrates the practical use of IoT technology in smart agriculture and poultry farm management.

## 🔗 Useful Links

- **KiwisIoT Platform:** https://kiwisiot.in/
- **KiwisIoT Arduino Library:** https://github.com/Kiwistron/KiwisIoT
- **Arduino IDE:** https://www.arduino.cc/en/software
- **ESP8266 Arduino Core:** https://github.com/esp8266/Arduino
- **DHT Sensor Library:** https://github.com/adafruit/DHT-sensor-library

## 📄 License

This project is licensed under the MIT License. See the `LICENSE` file for details.

---

## 🔗 Project Link

[AI-Based Health Parameter Anomaly Detection Using ESP8266 and KiwisIoT](https://www.hackster.io/prakatheesh2105/iot-based-poultry-farm-monitoring-using-esp8266-and-kiwisiot-9d6924)

**KiwisIoT Platform:** https://kiwisiot.in/

## 📚 Learn More

Explore more IoT projects and hardware experiments:

**GitHub – KiwisIoT Projects:**

https://github.com/Kiwistron/KiwisIoT-Projects
