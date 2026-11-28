#ifndef CONFIG_H
#define CONFIG_H

//Wi-Fi
#define WIFI_SSID "YOUR_WIFI_NAME"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

//NTP
#define NTP_SERVER_1 "pool.ntp.org"
#define NTP_SERVER_2 "time.google.com"

//Indonesia Western Central Time: UTC+7 (Set to your local time)
#define TIMEZONE_OFFSET_SECONDS (7 * 3600)
#define DAYLIGHT_OFFSET_SECONDS 0

//OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_I2C_ADDRESS 0x3C
#define OLED_RESET_PIN -1

//I2C
#define I2C_SDA_PIN 8
#define I2C_SCL_PIN 9

//Button
#define SLEEP_BUTTON_PIN 2

//Battery ADC
#define BATTERY_ADC_PIN 4
#define ADC_REFERENCE_VOLTAGE 3.3
#define VOLTAGE_DIVIDER_RATIO 2.0
#define BATTERY_FULL_VOLTAGE 4.2
#define BATTERY_EMPTY_VOLTAGE 3.3

//Deep sleep
#define TWELVE_HOURS_IN_MICROSECONDS (12ULL * 60ULL * 60ULL * 1000000ULL)

//Battery variable
int batteryPercentage = 0;

#endif
