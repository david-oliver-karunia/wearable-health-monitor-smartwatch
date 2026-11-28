# How the Smartwatch Works

## Startup

When the physical power switch is turned on:

1. The ESP32-C3 starts.
2. The OLED turns on.
3. The ESP32 connects to Wi-Fi.
4. The device requests the current time from an NTP server.
5. The ESP32 saves the synchronised time.
6. The OLED displays the current time, date, battery estimate, and heart-rate reading.

## Display layout

```text
        14:35
     28 Nov 2026

Battery: 82%
Heart: 76 BPM
```

## Sleep mode

When the user presses the sleep button:

1. The ESP32 saves the current time reference.
2. The OLED turns off.
3. The ESP32 enters deep sleep.
4. The button remains configured as a wake source.
5. A 12-hour RTC timer is also configured as a wake source.

## Wake from sleep

When the user presses the button again:

1. The ESP32 wakes from deep sleep.
2. The firmware reads the saved time reference.
3. The firmware adds the elapsed RTC time.
4. The OLED displays the updated time.
5. The device returns to normal display mode.

## 12-hour resynchronisation

After 12 hours of continuous operation:

1. The RTC timer wakes the ESP32.
2. The device reconnects to Wi-Fi.
3. It obtains a fresh NTP time reading.
4. It corrects any accumulated time drift.
5. It saves the new time reference.
6. It returns to normal display mode.

## Full power-off

When the physical switch is turned off:

1. Power is disconnected.
2. The ESP32 loses all volatile memory.
3. The internal RTC timer stops.
4. The saved time reference is lost.
5. When the switch is turned on again, the device must reconnect to Wi-Fi and synchronise time again.

This is expected behaviour because the ESP32 internal RTC is not a battery-backed real-time clock.
