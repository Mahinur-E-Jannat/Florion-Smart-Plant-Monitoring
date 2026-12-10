# Florion — Smart Plant Monitoring & Automatic Irrigation

Florion is an ESP32-based embedded systems and IoT prototype for monitoring plant and environmental conditions and automating selected outputs such as irrigation, ventilation, lighting, and alerts. It combines sensor readings, relay-based control, an I2C LCD, and Blynk cloud monitoring.

> **Project scope:** This repository contains the firmware source, setup guidance, pin mapping, and a prototype photo. It intentionally does not include PDF reports, annexures, private credentials, or generated academic documents.
>
> **Safety note:** This is an academic prototype. Test electrical connections and pumps/fans with appropriate power supplies, relay ratings, isolation, and supervision. Do not connect mains-voltage loads unless qualified to do so.

## Prototype

## Prototype

![Florion Hardware Prototype](images/florion-prototype.png.jpeg)
*Prototype photograph from the project materials.*

## Main capabilities

- Reads soil moisture, water-tank level, temperature, humidity, rainfall status, and ambient light.
- Calculates soil-moisture and water-level percentages from configurable raw sensor calibration values.
- Automatically controls a water pump and buzzer based on soil-moisture thresholds.
- Controls a cooling fan using temperature thresholds.
- Controls an LED according to detected light conditions.
- Displays readings and output states across four pages on a 16×2 I2C LCD.
- Sends selected readings to Blynk virtual pins when connected.
- Prints sensor readings and output states to the Serial Monitor.

## Hardware used

- ESP32 development board
- Capacitive soil-moisture sensor
- Water-level sensor
- DHT11 temperature and humidity sensor
- Rain sensor
- LDR light sensor
- 16×2 LCD with I2C backpack
- Relay channels for pump, buzzer, fan, and LED
- Mini DC water pump, buzzer, fan, and LED
- Suitable power supply, wiring, and prototype mounting materials

## Firmware overview

The sketch is located at `firmware/Florion/Florion.ino`.

### Automatic control rules

| Condition | Action |
|---|---|
| Soil moisture ≤ 35% | Pump ON; buzzer ON |
| Soil moisture ≥ 45% | Pump OFF; buzzer OFF |
| Temperature ≥ 40 °C | Fan ON |
| Temperature ≤ 35 °C | Fan OFF |
| Bright condition | LED ON |
| Dark condition | LED OFF |

The 35–45% soil-moisture band and 35–40 °C temperature band provide hysteresis to reduce rapid relay switching. Values between each ON and OFF threshold retain the previous output state.

### LCD pages

1. Water level and soil moisture
2. Temperature and humidity
3. Rain and light status
4. Pump, fan, LED, and buzzer states

### Blynk virtual pins

| Virtual pin | Data |
|---|---|
| V0 | Water level (%) |
| V1 | Soil moisture (%) |
| V2 | Temperature |
| V3 | Humidity |
| V4 | Rain status (0/1) |

## Pin configuration

See [`docs/pin-configuration.md`](docs/pin-configuration.md) for the complete GPIO map, LCD I2C pins, relay polarity, and calibration constants used in the firmware.

## Software requirements

- Arduino IDE 2.x (or compatible Arduino build environment)
- ESP32 board support package
- Blynk library
- LiquidCrystal_I2C library
- DHT sensor library
- Adafruit Unified Sensor library (dependency of many DHT library installations)

The `WiFi.h` library is supplied by the ESP32 Arduino core.

## Setup and upload

### 1. Prepare credentials

The real Wi-Fi password and Blynk authentication token must remain private. They are not included in this repository.

1. Open `firmware/Florion/`.
2. Copy `secrets.example.h` and name the copy `secrets.h`.
3. Edit `secrets.h` and enter your own Blynk template ID, Blynk auth token, Wi-Fi SSID, and Wi-Fi password.
4. Do **not** commit `secrets.h`; the repository `.gitignore` excludes it.

### 2. Install libraries

Install the required libraries from Arduino IDE Library Manager:

- Blynk
- LiquidCrystal_I2C
- DHT sensor library (Adafruit)
- Adafruit Unified Sensor

Select the correct ESP32 board and serial port.

### 3. Open and upload

Open `firmware/Florion/Florion.ino`, verify the GPIO connections and sensor calibration values for your own hardware, then compile and upload to the ESP32.

### 4. Configure Blynk

Create or open a Blynk template/device, configure the virtual datastreams V0–V4 as listed above, and use the matching credentials in your local `secrets.h` file.

## Calibration and configuration

Sensor calibration constants are defined near the top of the sketch, including water-empty/full raw readings, soil-dry/wet raw readings, and the LDR threshold. These values depend on the actual sensors, wiring, and environment. Calibrate them against measured conditions before relying on percentage readings or automation.

The firmware uses active-low relay logic (`RELAY_ON` is `LOW`, `RELAY_OFF` is `HIGH`). Confirm that this matches your relay board before powering connected loads.

## Repository structure

```text
Florion-Smart-Plant-Monitoring/
├── README.md
├── .gitignore
├── firmware/
│   └── Florion/
│       ├── Florion.ino
│       └── secrets.example.h
├── docs/
│   └── pin-configuration.md
└── images/
    └── florion-prototype.png
```

## Limitations

- Readings depend on sensor calibration and the physical sensor quality.
- The firmware reports rain status to the LCD and Blynk; automatic pump control is based on soil moisture.
- Water-level readings are monitored and reported; the firmware does not implement a separate water-transfer controller.
- Blynk monitoring requires network access and valid, privately configured credentials.
- This repository documents an academic prototype, not a commercially certified irrigation controller.

## Author and contribution

**Project:** Florion — Smart Plant Monitoring & Automatic Irrigation System  
**Course context:** Microprocessors and Microcontrollers Lab / Embedded Systems project

Individual contributions should be credited accurately. This repository describes the system and firmware; add a separate contributor/credit section only after confirming team members' preferred names and permissions.
