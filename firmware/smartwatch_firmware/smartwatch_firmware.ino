#include <WiFi.h>
#include <time.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SparkFun_MAX3010x_Sensor_Library.h>
#include "config.h"
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET_PIN);
MAX30105 heartSensor;
RTC_DATA_ATTR uint32_t lastSyncEpoch = 0;
RTC_DATA_ATTR bool timeWasSynced = false;

const byte RATE_SIZE = 4;
byte rates[RATE_SIZE];
byte rateSpot = 0;
long lastBeat = 0;
float beatsPerMinute = 0;
int beatAvg = 0;

void setup() {
  Serial.begin(115200);
  pinMode(SLEEP_BUTTON_PIN, INPUT_PULLUP);
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDRESS)) {
    Serial.println("OLED initialization failed");
    while (true) {
      delay(1000);
    }
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Starting...");
  display.display();
  bool wokeFromSleep = false;
  if (esp_sleep_get_wakeup_cause() != ESP_SLEEP_WAKEUP_UNDEFINED) {
    wokeFromSleep = true;
  }
  bool needNtpSync = false;
  if (!timeWasSynced) {
    needNtpSync = true;
  }
  if (esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_TIMER) {
    needNtpSync = true;
  }
  if (needNtpSync) {
    connectToWiFi();
    syncTimeFromNTP();
  }
  initialiseHeartSensor();
  showMainScreen();
}
void loop() {
  updateHeartRate();
  updateBatteryPercentage();
  showMainScreen();
  if (digitalRead(SLEEP_BUTTON_PIN) == LOW) {
    delay(50);
    if (digitalRead(SLEEP_BUTTON_PIN) == LOW) {
      prepareDeepSleep();
    }
  }
  delay(200);
}
void connectToWiFi() {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Connecting WiFi...");
  display.display();
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  unsigned long startTime = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startTime < 15000) {
    delay(250);
  }
  if (WiFi.status() == WL_CONNECTED) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("WiFi connected");
    display.display();
    delay(500);
  } else {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("WiFi failed");
    display.display();
    delay(1000);
  }
}
void syncTimeFromNTP() {
  configTime(TIMEZONE_OFFSET_SECONDS, DAYLIGHT_OFFSET_SECONDS, NTP_SERVER_1, NTP_SERVER_2);
  struct tm timeInfo;
  unsigned long startTime = millis();
  while (!getLocalTime(&timeInfo) && millis() - startTime < 10000) {
    delay(250);
  }
  if (getLocalTime(&timeInfo)) {
    time_t now = mktime(&timeInfo);
    lastSyncEpoch = (uint32_t)now;
    timeWasSynced = true;
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("Time synchronised");
    display.display();
    delay(500);
  }
}
void initialiseHeartSensor() {
  if (!heartSensor.begin(Wire, I2C_SPEED_FAST)) {
    Serial.println("MAX30102 not found");
    return;
  }
  heartSensor.setup();
  heartSensor.setPulseAmplitudeRed(0x0A);
  heartSensor.setPulseAmplitudeGreen(0);
}
void updateHeartRate() {
  long infraredValue = heartSensor.getIR();
  if (infraredValue < 50000) {
    beatAvg = 0;
    return;
  }
  if (checkForBeat(infraredValue)) {
    long now = millis();
    long delta = now - lastBeat;
    lastBeat = now;
    if (delta > 0) {
      beatsPerMinute = 60 / (delta / 1000.0);
      if (beatsPerMinute > 20 && beatsPerMinute < 255) {
        rates[rateSpot++] = (byte)beatsPerMinute;
        rateSpot %= RATE_SIZE;
        beatAvg = 0;
        for (byte i = 0; i < RATE_SIZE; i++) {
          beatAvg += rates[i];
        }
        beatAvg /= RATE_SIZE;
      }
    }
  }
}
void updateBatteryPercentage() {
  int rawADC = analogRead(BATTERY_ADC_PIN);
  float adcVoltage = (rawADC / 4095.0) * ADC_REFERENCE_VOLTAGE;
  float batteryVoltage = adcVoltage * VOLTAGE_DIVIDER_RATIO;
  batteryPercentage = constrain(
    map(batteryVoltage * 100, BATTERY_EMPTY_VOLTAGE * 100, BATTERY_FULL_VOLTAGE * 100, 0, 100),
    0,
    100
  );
}
void showMainScreen() {
  struct tm timeInfo;
  if (!getLocalTime(&timeInfo)) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("Time not available");
    display.display();
    return;
  }
  char timeBuffer[9];
  char dateBuffer[20];
  strftime(timeBuffer, sizeof(timeBuffer), "%H:%M", &timeInfo);
  strftime(dateBuffer, sizeof(dateBuffer), "%d %b %Y", &timeInfo);
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(20, 0);
  display.println(timeBuffer);
  display.setTextSize(1);
  display.setCursor(24, 20);
  display.println(dateBuffer);
  display.setCursor(0, 38);
  display.print("Battery: ");
  display.print(batteryPercentage);
  display.println("%");
  display.setCursor(0, 50);
  if (beatAvg > 0) {
    display.print("Heart: ");
    display.print(beatAvg);
    display.println(" BPM");
  } else {
    display.println("Place finger...");
  }
  display.display();
}
void prepareDeepSleep() {
  time_t now = time(nullptr);
  if (now > 0) {
    lastSyncEpoch = (uint32_t)now;
    timeWasSynced = true;
  }
  display.clearDisplay();
  display.display();
  esp_sleep_enable_timer_wakeup(TWELVE_HOURS_IN_MICROSECONDS);
  esp_deep_sleep_enable_gpio_wakeup(
    (1ULL << SLEEP_BUTTON_PIN),
    ESP_GPIO_WAKEUP_GPIO_LOW
  );
  esp_deep_sleep_start();
}
