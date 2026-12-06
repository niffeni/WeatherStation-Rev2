# WeatherStation-Rev2

A simple weather station based on ESP32-C3, designed to measure temperature, humidity and display the results on an OLED 0.96" with an I2C interface.

The project is a continuation of my previous development, an Arduino Nano-based weather station with an LCD1602 I2C display.

In Rev2, the hardware platform was updated, the information display system was changed, and the device's capabilities were expanded.

## Features

- Outdoor temperature measurement using **DS18B20**
- Indoor temperature and humidity measurement using **DHT22**
- Output of readings from sensors on **OLED 0.96"**
- Red/Green LED indication of sensors status

## Components

| Component  | Purpose                                      |
|------------|----------------------------------------------|
| ESP32-C3   | Main control board                           |
| DS18B20    | Outdoor temperature measurement              |
| DHT22      | Indoor temperature and humidity measurement  |
| OLED 0.96" | Data display                                 |
| Red LED    | Error indication — sensor error              |
| Green LED  | Normal operation indication                  |

## Connection diagram

The picture shows a visual diagram of the connection of all devices.

![Connection diagram](Wokwi/diagram.png)

### DS18B20

| DS18B20 | ESP32-C3    |
|---------|-------------|
| VCC     | 3.3V        |
| GND     | GND         |
| DATA    | GPIO3       |

A pull-up resistor **4.7 kOhm** to VCC is used for the DATA line.

### DHT22

| DHT22   | ESP32-C3    |
|---------|-------------|
| VCC     | 3.3V        |
| GND     | GND         |
| DATA    | GPIO4       |

A pull-up resistor **4.7 kOhm** to VCC is used for the DATA line.

### OLED 0.96"

| OLED 0.96" | ESP32-C3    |
|------------|-------------|
| VCC        | 3.3V        |
| GND        | GND         |
| SDA        | GPIO6       |
| SCL        | GPIO5       |

The display address is 0x3C.

### Red LED

| Red LED | ESP32-C3    |
|---------|-------------|
| SIGNAL  | GPIO7       |
| GND     | GND         |

A current-limiting resistor **330 Ohm** is used for the red LED.

### Green LED

| Green LED | ESP32-C3    |
|-----------|-------------|
| SIGNAL    | GPIO10      |
| GND       | GND         |

A current-limiting resistor **10 kOhm** is used for the green LED (chosen to match the brightness of the red LED, which uses 330 Ohm).

## Operating algorithm

Below is the complete algorithm for the device’s operation presented in the form of a flowchart.

## setup()

```mermaid
flowchart TD
    A([setup]) --> B["Serial 115200, init DS18B20 (12-bit) and DHT22"]
    B --> C["Start I2C and OLED display"]
    C --> D["Show 'Starting' screen and firmware version"]
    D --> E["Warm-up: 3 dummy reads, 2 s delay each"]
    E --> F["Set LED pins as outputs, onboard LED = LOW"]
    F --> G([Go to loop])
```

## loop()

```mermaid
flowchart TD
    S([loop]) --> Q1{"2.5 s elapsed?"}
    Q1 -- No --> S
    Q1 -- Yes --> R["Read TempOut, TempIn, HumIn"]
    R --> Q2{"Sensor error?"}

    Q2 -- Yes --> E1["Show Error screen"]
    E1 --> E2["Red LED on, green LED off"]
    E2 --> E3["Serial: Check DS18B20 and/or Check DHT22"]
    E3 --> END1([Return to loop])

    Q2 -- No --> M{"DisplayMode"}
    M -- 0 --> M0["Indoor temperature"]
    M -- 1 --> M1["Indoor humidity"]
    M -- 2 --> M2["Outdoor temperature"]
    M0 --> L
    M1 --> L
    M2 --> L
    L["Green LED on, red LED off, print values to Serial"] --> Q3{"10 s elapsed?"}
    Q3 -- Yes --> INC["DisplayMode++, wrap to 0 after 2"]
    INC --> END2([Return to loop])
    Q3 -- No --> END2

    classDef decision fill:#EEEDFE,stroke:#534AB7,color:#3C3489
    classDef err fill:#FAECE7,stroke:#993C1D,color:#712B13
    class Q1,Q2,Q3,M decision
    class E1,E2,E3 err
```

## Required libraries

The following libraries are used to run the project:

- [OneWire](https://github.com/PaulStoffregen/OneWire)
- [DallasTemperature](https://github.com/milesburton/Arduino-Temperature-Control-Library)
- [DHT sensor library](https://github.com/adafruit/DHT-sensor-library)
- [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306)
- [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library)

## License

This project is distributed under the [MIT](LICENSE).