// Florion - Smart Plant Monitoring and Automatic Irrigation
// Public source code. Store real credentials in the ignored secrets.h file.
#include "secrets.h"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// ---------------- WIFI ----------------
char ssid[] = WIFI_SSID;
char pass[] = WIFI_PASSWORD;

// ---------------- LCD ----------------
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- DHT11 ----------------
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ---------------- SENSOR PINS ----------------
#define WATER_PIN 32
#define SOIL_PIN  35
#define RAIN_PIN  27
#define LDR_PIN   34

// ---------------- RELAY PINS ----------------
#define RELAY_BUZZER 15
#define RELAY_PUMP   5
#define RELAY_FAN    18
#define RELAY_LED    19

// Active LOW Relay
#define RELAY_ON  LOW
#define RELAY_OFF HIGH

// ---------------- CALIBRATION ----------------
#define WATER_EMPTY_RAW 800
#define WATER_FULL_RAW  3000

#define SOIL_DRY_RAW 4000
#define SOIL_WET_RAW 1300

#define LDR_THRESHOLD 1800

// LDR: Lower reading means darkness
#define DARK_WHEN_LOW true

// Rain Sensor
#define RAIN_ACTIVE LOW

// ---------------- THRESHOLDS ----------------
#define SOIL_PUMP_ON  35
#define SOIL_PUMP_OFF 45

#define FAN_ON_TEMP  40.0
#define FAN_OFF_TEMP 35.0

// ---------------- BLYNK VIRTUAL PINS ----------------
// V0 = Water Level
// V1 = Soil Moisture
// V2 = Temperature
// V3 = Humidity
// V4 = Rain Status

BlynkTimer timer;

// ---------------- VARIABLES ----------------
int waterRaw = 0;
int soilRaw = 0;
int ldrRaw = 0;

int waterLevel = 0;
int soilMoisture = 0;

float temperature = 0;
float humidity = 0;

bool rainDetected = false;
bool darkDetected = false;

bool pumpState = false;
bool fanState = false;
bool ledState = false;
bool buzzerState = false;

int lcdPage = 0;

// ---------------- ANALOG AVERAGE ----------------
int readAnalogAverage(int pin) {

  long total = 0;

  for (int i = 0; i < 10; i++) {
    total += analogRead(pin);
    delay(5);
  }

  return total / 10;
}

// ---------------- RELAY CONTROL ----------------
void setRelay(int pin, bool state) {

  digitalWrite(pin, state ? RELAY_ON : RELAY_OFF);
}

// ---------------- SENSOR READING ----------------
void readSensors() {

  // Read sensors separately
  waterRaw = readAnalogAverage(WATER_PIN);
  soilRaw = readAnalogAverage(SOIL_PIN);
  ldrRaw = readAnalogAverage(LDR_PIN);

  // Water Level Calculation
  // Used ONLY for monitoring

  waterLevel = map(
    waterRaw,
    WATER_EMPTY_RAW,
    WATER_FULL_RAW,
    0, 100
  );

  waterLevel = constrain(waterLevel, 0, 100);

  // Soil Moisture Calculation
  // Used for Water Pump Control

  soilMoisture = map(
    soilRaw,
    SOIL_DRY_RAW,
    SOIL_WET_RAW,
    0, 100
  );

  soilMoisture = constrain(soilMoisture, 0, 100);

  // DHT11 Reading
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (!isnan(t) && !isnan(h)) {
    temperature = t;
    humidity = h;
  }

  // Rain Detection
  rainDetected = (digitalRead(RAIN_PIN) == RAIN_ACTIVE);

  // LDR Detection
  if (DARK_WHEN_LOW) {
    darkDetected = (ldrRaw < LDR_THRESHOLD);
  }
  else {
    darkDetected = (ldrRaw > LDR_THRESHOLD);
  }

  // Serial Monitoring
  Serial.println("---------------------------");

  Serial.print("Water Raw: ");
  Serial.print(waterRaw);

  Serial.print(" | Water Level: ");
  Serial.print(waterLevel);
  Serial.println("%");

  Serial.print("Soil Raw: ");
  Serial.print(soilRaw);

  Serial.print(" | Soil Moisture: ");
  Serial.print(soilMoisture);
  Serial.println("%");

  Serial.print("LDR Raw: ");
  Serial.print(ldrRaw);

  Serial.print(" | Light: ");
  Serial.println(darkDetected ? "DARK" : "BRIGHT");

  Serial.print("Temperature: ");
  Serial.println(temperature);

  Serial.print("Humidity: ");
  Serial.println(humidity);
}

// ---------------- AUTOMATIC CONTROL ----------------
void automaticControl() {

  // WATER PUMP CONTROL
  if (soilMoisture <= SOIL_PUMP_ON) {
    pumpState = true;
  }
  else if (soilMoisture >= SOIL_PUMP_OFF) {
    pumpState = false;
  }

  // BUZZER CONTROL
  // Buzzer ON when soil is dry
  if (soilMoisture <= SOIL_PUMP_ON) {
    buzzerState = true;
  }
  else if (soilMoisture >= SOIL_PUMP_OFF) {
    buzzerState = false;
  }

  // COOLING FAN CONTROL
  if (temperature >= FAN_ON_TEMP) {
    fanState = true;
  }
  else if (temperature <= FAN_OFF_TEMP) {
    fanState = false;
  }

  // LED CONTROL
  // LED ON in bright conditions
  // LED OFF in darkness
  ledState = !darkDetected;
}

// ---------------- APPLY OUTPUTS ----------------
void applyOutputs() {

  setRelay(RELAY_PUMP, pumpState);

  setRelay(RELAY_FAN, fanState);

  setRelay(RELAY_LED, ledState);

  setRelay(RELAY_BUZZER, buzzerState);
}

// ---------------- LCD DISPLAY ----------------
void displayLCD() {

  lcd.clear();

  switch (lcdPage) {

    case 0:

      lcd.setCursor(0, 0);
      lcd.print("Water:");
      lcd.print(waterLevel);
      lcd.print("%");

      lcd.setCursor(0, 1);
      lcd.print("Soil:");
      lcd.print(soilMoisture);
      lcd.print("% AUTO");

      break;

    case 1:

      lcd.setCursor(0, 0);
      lcd.print("Temp:");
      lcd.print(temperature, 1);
      lcd.print(" C");

      lcd.setCursor(0, 1);
      lcd.print("Humidity:");
      lcd.print(humidity, 0);
      lcd.print("%");

      break;

    case 2:

      lcd.setCursor(0, 0);
      lcd.print("Rain:");
      lcd.print(rainDetected ? "DETECTED" : "NO RAIN");

      lcd.setCursor(0, 1);
      lcd.print("Light:");
      lcd.print(darkDetected ? "DARK" : "BRIGHT");

      break;

    case 3:

      lcd.setCursor(0, 0);
      lcd.print("Pump:");
      lcd.print(pumpState ? "ON " : "OFF");

      lcd.print(" Fan:");
      lcd.print(fanState ? "ON" : "OFF");

      lcd.setCursor(0, 1);
      lcd.print("LED:");
      lcd.print(ledState ? "ON " : "OFF");

      lcd.print("Buzz:");
      lcd.print(buzzerState ? "ON" : "OFF");

      break;
  }

  lcdPage++;

  if (lcdPage > 3) {
    lcdPage = 0;
  }
}

// ---------------- BLYNK UPDATE ----------------
void sendBlynkData() {

  if (!Blynk.connected()) return;

  Blynk.virtualWrite(V0, waterLevel);
  Blynk.virtualWrite(V1, soilMoisture);

  Blynk.virtualWrite(V2, temperature);
  Blynk.virtualWrite(V3, humidity);

  Blynk.virtualWrite(V4, rainDetected ? 1 : 0);
}

// ---------------- MAIN SYSTEM TASK ----------------
void systemTask() {

  readSensors();

  automaticControl();

  applyOutputs();

  Serial.print("Pump: ");
  Serial.println(pumpState ? "ON" : "OFF");

  Serial.print("Fan: ");
  Serial.println(fanState ? "ON" : "OFF");

  Serial.print("LED: ");
  Serial.println(ledState ? "ON" : "OFF");
}

// ---------------- SETUP ----------------
void setup() {

  Serial.begin(115200);

  // Relay Initialization
  pinMode(RELAY_BUZZER, OUTPUT);
  pinMode(RELAY_PUMP, OUTPUT);
  pinMode(RELAY_FAN, OUTPUT);
  pinMode(RELAY_LED, OUTPUT);

  // All Relays OFF Initially
  setRelay(RELAY_BUZZER, false);
  setRelay(RELAY_PUMP, false);
  setRelay(RELAY_FAN, false);
  setRelay(RELAY_LED, false);

  // Sensor Initialization
  pinMode(RAIN_PIN, INPUT);

  analogReadResolution(12);

  analogSetPinAttenuation(WATER_PIN, ADC_11db);
  analogSetPinAttenuation(SOIL_PIN, ADC_11db);
  analogSetPinAttenuation(LDR_PIN, ADC_11db);

  dht.begin();

  // LCD Initialization
  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Irrigation");

  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  delay(2000);

  lcd.clear();

  // WiFi and Blynk Connection
  Blynk.begin(
    BLYNK_AUTH_TOKEN,
    ssid,
    pass
  );

  // Timer Configuration
  timer.setInterval(2000L, systemTask);

  timer.setInterval(2500L, displayLCD);

  timer.setInterval(3000L, sendBlynkData);

  // Initial Update
  systemTask();
  displayLCD();

  Serial.println("===========================");
  Serial.println("Smart Irrigation Started");
  Serial.println("Automatic Mode Enabled");
  Serial.println("Pump: Soil Sensor Only");
  Serial.println("LED: ON in Light");
  Serial.println("===========================");
}

// ---------------- LOOP ----------------
void loop() {

  Blynk.run();

  timer.run();
}
