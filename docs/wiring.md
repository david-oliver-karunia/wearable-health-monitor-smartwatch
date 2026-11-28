# Wiring and Pin Connections

This document records the electrical connections used in the smartwatch prototype.

Important: the exact GPIO numbers depend on the ESP32-C3 SuperMini board revision and the available free pins. Before uploading the firmware, verify every connection with a multimeter and confirm that the selected ADC pin supports analog input.

## Power system

| Connection | From | To | Notes |
|---|---|---|---|
| Battery positive | LiPo battery + | LiPo charging module B+ | Battery input |
| Battery negative | LiPo battery - | LiPo charging module B- | Battery ground |
| Charger output positive | Charging module OUT+ | ESP32-C3 5V or 3V3 input | Depends on charger module output |
| Charger output negative | Charging module OUT- | ESP32-C3 GND | Common ground |
| Power switch | Charging module OUT+ | ESP32-C3 power input | Physically disconnects power |

Do not connect the raw LiPo battery directly to an ESP32 ADC pin. Use a voltage divider.

## OLED display

The 0.96-inch OLED is an I2C display, typically using the SSD1306 controller.

| OLED pin | ESP32-C3 pin | Notes |
|---|---|---|
| VCC | 3V3 | Check display voltage requirement |
| GND | GND | Common ground |
| SCL | GPIO assigned as SCL | I2C clock |
| SDA | GPIO assigned as SDA | I2C data |

The OLED and MAX30102 share the same I2C bus.

## MAX30102 heart-rate sensor

| MAX30102 pin | ESP32-C3 pin | Notes |
|---|---|---|
| VIN | 3V3 | Sensor power |
| GND | GND | Common ground |
| SCL | Same SCL as OLED | Shared I2C clock |
| SDA | Same SDA as OLED | Shared I2C data |

The MAX30102 uses I2C communication. [SparkFun MAX3010x documentation](https://github.com/sparkfun/SparkFun_MAX3010x_Sensor_Library)

## Sleep button

| Button terminal | ESP32-C3 pin | Other terminal |
|---|---|---|
| Button pin 1 | Selected GPIO | GND |
| Button pin 2 | GND | Selected GPIO |

The firmware uses the button both as:

- A normal input to enter deep sleep
- A deep-sleep wakeup source

## Battery voltage measurement

Use a resistor divider before connecting the battery voltage to the ESP32 ADC.

Example divider:

```text
LiPo BAT+ ── 100kΩ ──┬── ESP32 ADC pin
                      │
                    100kΩ
                      │
                     GND
```

With equal resistors, the ADC sees half of the battery voltage.

```text
ADC voltage = battery voltage / 2
```

The firmware must multiply the measured ADC voltage by 2 to estimate the real battery voltage.

Example:

```text
If ADC reads 1.95 V:
Battery voltage = 1.95 × 2 = 3.90 V
```

## Safety notes

- Do not short the LiPo battery terminals.
- Do not charge the battery unattended.
- Do not use a damaged or swollen LiPo battery.
- Do not connect the battery directly to an ADC pin without a voltage divider.
- Do not wear the device while charging.
- Disconnect power before modifying wiring.
