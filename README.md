# ESP32-C3 Smartwatch Prototype

This is an ongoing wearable electronics project: a low-power smartwatch prototype built around an ESP32-C3 SuperMini, a 0.96-inch I2C OLED display, a 3.7v 550mAh 402030 LiPo battery and charging module, a physical power switch, and a MAX30102-based optical heart-rate sensor.

The device synchronises its time and date from the internet using NTP, displays the information on an OLED screen, estimates remaining battery charge from the LiPo voltage, and measures an approximate heart rate when a finger is placed on the optical sensor.

The project is currently a **hardware-assembled prototype with firmware under development**. It is not a medical device and its heart-rate readings should be treated as experimental estimates only.

## Current status

- [✔] Hardware assembled
- [✔] OLED display connected through I2C
- [✔] MAX30102 heart-rate sensor connected
- [✔] LiPo battery and charging module connected
- [✔] Physical power switch installed
- [✔] Deep-sleep button installed
- [✔] Firmware completed
- [✔] NTP time synchronisation tested
- [✔] Battery-percentage estimation tested
- [✔] Heart-rate display tested
- [✔] Deep-sleep and wake behaviour tested
- [✔] 12-hour automatic time resynchronisation tested

## Features

### Time and date display

When the device is switched on, it connects to Wi-Fi and requests the current time from an NTP server. The OLED displays the current time in a large font in the centre of the screen, with the date displayed below it in a smaller font.

Example display layout:

```text
        14:35
     28 Nov 2026

Battery: 82%
Heart: 76 BPM
```

### Internet time synchronisation

The ESP32-C3 connects to Wi-Fi when powered on and synchronises its clock using NTP. This allows the device to display an accurate time and date after startup.

The watch is designed to resynchronise its time after 12 hours of continuous operation. This reduces the need for frequent Wi-Fi connections while helping correct accumulated timing drift.

### Deep sleep

A push button allows the user to place the device into deep sleep. During deep sleep, the OLED is turned off and the ESP32-C3 enters a low-power state.

The same button is used to wake the device. When it wakes, the display turns on again and shows the current time calculated from the last NTP synchronisation and the elapsed time measured by the ESP32 RTC timer.

### 12-hour resynchronisation

The device is designed to wake automatically after 12 hours of continuous operation. It reconnects to Wi-Fi, obtains a fresh NTP time reading, and updates its internal time reference.

This reduces timing drift during long periods of use.

### Battery monitoring

The LiPo battery voltage is measured through the ESP32 ADC using a voltage divider. The firmware converts the measured voltage into an approximate battery-percentage value.

The displayed percentage is an estimate, not a precision fuel-gauge measurement. Lithium-polymer battery voltage does not decrease perfectly linearly, and the ADC reading can be affected by temperature, load, and component tolerance.

### Heart-rate sensing

The MAX30102 optical sensor estimates heart rate by detecting changes in infrared light absorption caused by blood flow beneath the skin.

The user places a finger over the sensor. The firmware reads the optical signal, detects pulse peaks, and displays an estimated beats-per-minute value.

This is an educational prototype feature. It is not intended for medical diagnosis, monitoring, or clinical use.

## Hardware

### Main components

| Component | Purpose |
|---|---|
| ESP32-C3 SuperMini | Main microcontroller, Wi-Fi, RTC timer, deep sleep |
| 0.96-inch OLED display | Displays time, date, battery level, and heart rate |
| MAX30102 heart-rate sensor | Measures optical pulse signal |
| LiPo battery | Provides portable power |
| LiPo charging module | Charges the battery and supplies power to the system |
| Slide switch | Physically turns the device on and off |
| Push button | Controls sleep and wake mode |
| Voltage divider | Reduces battery voltage for safe ADC measurement |

### Important electrical note

The ESP32-C3 ADC input must not be exposed directly to a fully charged 4.2 V LiPo battery. A voltage divider is used to reduce the battery voltage to a safe measurable range.

The exact resistor values and ESP32 pin assignment should be checked against the specific ESP32-C3 SuperMini board revision before powering the ADC input.

## Firmware

The firmware is written for the Arduino IDE using the ESP32 board package.

### Required libraries

Install the following libraries through the Arduino IDE Library Manager:

| Library | Purpose |
|---|---|
| `Adafruit SSD1306` | Controls the 0.96-inch OLED display |
| `Adafruit GFX Library` | Provides drawing and text functions for the OLED |
| `SparkFun MAX3010x Pulse and Proximity Sensor Library` | Reads the MAX30102 optical sensor |
| `WiFi` | Included with the ESP32 Arduino core |
| `time` | Included with the ESP32 Arduino core |

The OLED library supports 128 × 64 and 128 × 32 monochrome SSD1306 displays. [Adafruit SSD1306 documentation](https://github.com/adafruit/Adafruit_SSD1306)

The SparkFun MAX3010x library supports MAX30102-based pulse sensors and includes heart-rate examples based on optical pulse detection. [SparkFun MAX3010x library](https://github.com/sparkfun/SparkFun_MAX3010x_Sensor_Library)

### Firmware behaviour

1. The user turns on the physical power switch.
2. The ESP32-C3 starts and connects to Wi-Fi.
3. The device obtains the current time using NTP.
4. The OLED displays time, date, battery estimate, and heart-rate reading.
5. The user presses the sleep button.
6. The ESP32 saves the current time reference and enters deep sleep.
7. The OLED turns off.
8. The user presses the same button again to wake the device.
9. The ESP32 calculates the current time using the saved time reference and elapsed RTC time.
10. After 12 hours of continuous operation, the device reconnects to Wi-Fi and resynchronises the time.

## Repository structure

```text
esp32-smartwatch-prototype/
│
├── README.md
├── LICENSE
│
├── firmware/
│   └── smartwatch_firmware/
│       └── smartwatch_firmware.ino
│
├── docs/
│   ├── wiring.md
│   ├── bill_of_materials.md
│   ├── operation.md
│   ├── firmware_plan.md
│   └── limitations.md
│
├── hardware/
│   ├── photos/
│   └── diagrams/
│
└── media/
    └── demo_video.mp4
```

## Photos

Add real photos of your completed hardware here.

| Photo | Description |
|---|---|
| `01_front_view.jpg` | Front view of the assembled smartwatch |
| `02_side_view.jpg` | Side view showing thickness and enclosure |
| `03_internal_wiring.jpg` | Internal wiring, ESP32, OLED, sensor, and battery |
| `04_display_working.jpg` | OLED displaying time, date, battery, and heart rate |

## Demo video

A short demonstration video should show:

1. Turning the watch on
2. Wi-Fi connection
3. Time and date appearing on the OLED
4. Battery percentage display
5. Heart-rate measurement
6. Pressing the button to enter deep sleep
7. Pressing the button again to wake the device
8. The display returning with the updated time

## Future improvements

- Improve battery-percentage accuracy using a dedicated fuel-gauge IC
- Add a real-time clock module with battery backup
- Improve heart-rate signal filtering
- Add sleep-time tracking
- Add step counting using an accelerometer
- Add Bluetooth Low Energy connectivity
- Design a custom PCB
- Design a wearable 3D-printed enclosure
- Add low-battery warning
- Add configurable Wi-Fi credentials
- Add alarm functionality

## Limitations

- The heart-rate reading is experimental and not medically accurate.
- The battery percentage is estimated from voltage and is not a precision measurement.
- The ESP32 internal RTC does not retain the real time after the physical power switch is turned off.
- The device must reconnect to Wi-Fi after a complete power cycle.
- The current prototype is not waterproof.
- The device should not be worn while charging.
- The MAX30102 sensor requires stable finger contact for a usable reading.

## Licence

This project is released under the MIT Licence.
