# Limitations and Safety Notes

## Heart-rate sensing

The MAX30102 provides an experimental optical pulse reading. It is not a medical-grade heart-rate monitor.

Readings may be inaccurate if:

- The finger is not placed steadily on the sensor
- The user moves during measurement
- Ambient light interferes with the sensor
- The sensor is dirty or poorly aligned
- The user has low perfusion or cold fingers

This project is not intended for medical diagnosis, treatment, or clinical monitoring.

## Battery percentage

The battery percentage is calculated from battery voltage. This is only an estimate.

Lithium-polymer battery voltage does not decrease linearly with capacity. The estimate may become inaccurate near full charge or low charge.

A dedicated battery fuel-gauge IC would provide more accurate state-of-charge measurement.

## Time accuracy

The ESP32 internal RTC can count elapsed time during deep sleep, but it is not a battery-backed real-time clock.

If the physical power switch is turned off, the device loses its time reference. It must reconnect to Wi-Fi and synchronise using NTP after the next power-on.

## Power safety

- Do not short-circuit the LiPo battery.
- Do not charge a swollen or damaged battery.
- Do not leave the battery charging unattended.
- Do not wear the device while charging.
- Use appropriate wire gauge and insulation.
- Disconnect power before changing wiring.

## Water resistance

This prototype is not waterproof. Avoid rain, splashes, sweat exposure, and high humidity.
