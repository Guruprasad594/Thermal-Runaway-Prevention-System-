# Thermal Runaway Prevention System

Thermal Runaway Prevention System (TRPS) is an ESP32-based battery monitoring and protection project. It reads battery voltage, current, and temperature, calculates discharge power, displays live values on an I2C LCD, sends telemetry to ThingSpeak, and activates cooling plus a buzzer warning when the battery temperature crosses the configured limit.

The project is intended for mini-project or prototype work around battery safety, battery management systems, and early thermal runaway warning.

## Features

- Monitors battery voltage using an analog voltage sensor or divider.
- Monitors battery current using an ACS712-30A current sensor.
- Monitors battery temperature using a DS18B20 digital temperature sensor.
- Calculates discharge rate as `voltage * current`.
- Shows voltage, current, temperature, and discharge rate on a 16x2 I2C LCD.
- Sends sensor data to ThingSpeak over Wi-Fi.
- Turns on a cooling output when temperature is high.
- Blinks a buzzer and shows a warning message during unsafe temperature conditions.

## Project Structure

```text
.
|-- README.md
|-- block diagram .png
|-- flow chart.docx
|-- frount page design .pdf
|-- research paper.pdf
|-- synopsis .pdf
`-- esp_prog
    |-- FINALCODE
    |   `-- FINALCODE.ino
    |-- current_sensor_esp32
    |   |-- current_sensor_esp32.ino
    |   `-- altered_code
    |       `-- altered_code.ino
    `-- temp_thingspeak_ESP32
        `-- temp_thingspeak_ESP32.ino
```

`esp_prog/FINALCODE/FINALCODE.ino` is the main firmware. The other sketches are test or development sketches for individual temperature/current sensing and alternate logic.

## Hardware Requirements

- ESP32 development board
- Battery pack under test
- BMS or battery protection circuit suitable for the battery chemistry
- ACS712-30A current sensor module
- Voltage sensor module or properly rated resistor divider
- DS18B20 temperature sensor
- 16x2 LCD with I2C backpack, usually address `0x27`
- Buzzer for driver/user warning
- Cooling system, such as fan, relay-controlled cooling unit, or thermoelectric cooler
- MOSFET, transistor driver, or relay module for the cooling system
- External power supply for the cooling load, if required
- Jumper wires, breadboard or PCB, connectors, fuses, and suitable battery wiring

## Hardware Connections

The main firmware uses the following ESP32 pins:

| Function | ESP32 Pin | Notes |
| --- | --- | --- |
| Voltage sensor output | GPIO34 | Analog input |
| ACS712 current sensor output | GPIO35 | Analog input |
| DS18B20 data | GPIO4 | Use a 4.7k pull-up resistor to 3.3V |
| Buzzer | GPIO15 | Output |
| Cooler driver input 1 | GPIO32 | Output to driver circuit |
| Cooler driver input 2 | GPIO33 | Output to driver circuit |
| I2C LCD SDA | GPIO21 | ESP32 default SDA pin |
| I2C LCD SCL | GPIO22 | ESP32 default SCL pin |

Important hardware notes:

- Do not connect a cooler, fan, Peltier module, or other high-current load directly to ESP32 GPIO pins. Use a relay module, MOSFET driver, or motor driver.
- Keep all ESP32 analog inputs at or below 3.3V. If a sensor can output 5V, use a voltage divider or level conditioning before connecting it to the ESP32.
- The ACS712-30A sensor has about 66 mV/A sensitivity and needs zero-current calibration before reliable readings.
- The voltage calculation in the firmware assumes a scaling factor of `5.0`. Adjust this factor to match the actual voltage divider or voltage sensor module.
- Share a common ground between the ESP32, sensors, and driver circuits.
- Use proper fusing, insulation, and battery safety practices. Battery packs can be dangerous if shorted, overcharged, overheated, or incorrectly wired.

## Software Requirements

- Arduino IDE or Arduino CLI
- ESP32 board package for Arduino
- Libraries:
  - `LiquidCrystal_I2C`
  - `OneWire`
  - `DallasTemperature`

The main sketch also uses built-in ESP32 Arduino libraries:

- `WiFi.h`
- `HTTPClient.h`

Some test sketches use the `ThingSpeak` Arduino library.

## Setup

1. Install the ESP32 board support package in Arduino IDE.
2. Install the required libraries from the Arduino Library Manager.
3. Open `esp_prog/FINALCODE/FINALCODE.ino`.
4. Update the Wi-Fi credentials:

   ```cpp
   const char* ssid = "YOUR_WIFI_NAME";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```

5. Update the ThingSpeak write API key:

   ```cpp
   const char* writeAPIKey = "YOUR_THINGSPEAK_WRITE_API_KEY";
   ```

6. Select the correct ESP32 board and port.
7. Upload the sketch.
8. Open the Serial Monitor at `74880` baud to view readings and status messages.

## ThingSpeak Fields

The main firmware sends data to ThingSpeak using these fields:

| Field | Data |
| --- | --- |
| Field 1 | Battery voltage |
| Field 2 | Battery current |
| Field 3 | Battery temperature |
| Field 4 | Discharge rate / power |

Create a ThingSpeak channel with at least four enabled fields before running the full firmware.

## Control Logic

In `FINALCODE.ino`, the temperature threshold is set to `35.0` degrees Celsius. When the measured temperature is above this value:

- the cooling outputs on GPIO32 and GPIO33 are activated,
- the buzzer blinks at a 250 ms interval,
- the LCD displays a high-temperature warning,
- the warning is also printed to Serial Monitor.

When the temperature returns below the threshold, the buzzer and cooler outputs are turned off and normal readings are displayed again.

## Calibration

Before using the system with a real battery pack:

1. Power the ESP32 and sensors with no current flowing through the ACS712.
2. Let the firmware calculate the current sensor offset during startup.
3. Compare voltage readings with a multimeter.
4. Adjust the voltage scaling factor in the code if needed.
5. Compare current readings with a known load and ammeter.
6. Test the cooling and buzzer logic using a safe heat source before connecting to the final battery setup.

## Safety Notes

This project deals with batteries, current sensing, and heat. Use it as a prototype and learning system, not as the only protection layer for a real vehicle or high-energy battery pack.

- Always use a proper BMS for the battery pack.
- Use fuses and current-rated wiring.
- Avoid working on live high-current wiring.
- Keep the DS18B20 sensor firmly attached to the battery surface for meaningful temperature readings.
- Make sure the cooling system has its own suitable power path.
- Test at low voltage and low current before moving to the final battery pack.

## Documentation

Additional project documents are included in the repository:

- `block diagram .png`
- `flow chart.docx`
- `synopsis .pdf`
- `research paper.pdf`
- `frount page design .pdf`

These files describe the project concept, block-level design, flow, and report material.
