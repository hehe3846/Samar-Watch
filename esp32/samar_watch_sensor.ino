/*
  Samar Watch - ESP32 sensor node
  Reads 1 capacitive soil moisture sensor + 1 DS18B20 soil temperature sensor
  and sends the readings to the Google Sheet every 10 minutes.

  WIRING
    Moisture sensor:  VCC -> 3V3   GND -> GND   AOUT -> GPIO 34
    DS18B20:          red -> 3V3   black -> GND   yellow (data) -> GPIO 4
                      4.7k resistor between yellow (GPIO 4) and 3V3 (skip if your sensor has a module board)

  MOVING THE SENSOR BETWEEN PLANTS
    Press the BOOT button on the ESP32 to switch plant.
    Blue LED blinks 1 time = SW-01, 2 times = SW-02.
    After switching, it waits 30 seconds for the soil to settle, then sends a reading.

  LIBRARIES (Arduino IDE > Tools > Manage Libraries)
    "OneWire" by Paul Stoffregen
    "DallasTemperature" by Miles Burton
*/

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// ---------- CHANGE THESE ----------
const char* WIFI_NAME     = "YOUR_WIFI_NAME";        // must be 2.4 GHz (phone hotspot works)
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* SCRIPT_URL    = "https://script.google.com/macros/s/AKfycbwHnhrfLLrD4VDJ_3RnNZV2WZh8FoTsVir-nbuUmF330_Uvix9En7jHouPsVAGeZoVK/exec";
const char* API_KEY       = "ghaf2026green";   // same as in apps_script.gs

const char* TREE_IDS[] = {"SW-02", "SW-03"};         // the plants you move the sensor between
const int NUM_TREES = 2;

// Calibration: run the sketch, open Serial Monitor (115200),
// note the "raw" number with the sensor in dry air and in a cup of water, then put them here.
const int DRY_RAW = 4095;   // sensor in dry air
const int WET_RAW = 1465;   // sensor in water

const unsigned long SEND_EVERY_MS = 10UL * 60UL * 1000UL;  // 10 minutes
const unsigned long SETTLE_MS     = 30UL * 1000UL;         // wait after moving the sensor
// -----------------------------------

const int MOISTURE_PIN = 34;   // ADC1 pin (works with Wi-Fi on)
const int TEMP_PIN     = 4;
const int BUTTON_PIN   = 0;    // BOOT button
const int LED_PIN      = 2;    // on-board blue LED

OneWire oneWire(TEMP_PIN);
DallasTemperature tempSensor(&oneWire);

int currentTree = 0;
unsigned long lastSend = 0;
unsigned long switchedAt = 0;
bool pendingAfterSwitch = false;

void blink(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_PIN, HIGH); delay(250);
    digitalWrite(LED_PIN, LOW);  delay(250);
  }
}

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  Serial.print("Connecting to Wi-Fi");
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(WiFi.status() == WL_CONNECTED ? " connected" : " FAILED (check name/password, 2.4 GHz)");
}

int readMoistureRaw() {
  long total = 0;
  for (int i = 0; i < 10; i++) {   // average 10 readings to reduce noise
    total += analogRead(MOISTURE_PIN);
    delay(20);
  }
  return total / 10;
}

float rawToPercent(int raw) {
  float pct = 100.0 * (DRY_RAW - raw) / (float)(DRY_RAW - WET_RAW);
  if (pct < 0) pct = 0;
  if (pct > 100) pct = 100;
  return pct;
}

float readTempC() {
  tempSensor.requestTemperatures();
  return tempSensor.getTempCByIndex(0);   // -127 means not connected / missing resistor
}

void sendReading() {
  int raw = readMoistureRaw();
  float moisture = rawToPercent(raw);
  float temp = readTempC();

  Serial.printf("Plant %s | raw %d | moisture %.1f%% | soil temp %.1f C\n",
                TREE_IDS[currentTree], raw, moisture, temp);

  connectWiFi();
  if (WiFi.status() != WL_CONNECTED) return;

  String body = String("{\"key\":\"") + API_KEY +
                "\",\"type\":\"reading\",\"tree_id\":\"" + TREE_IDS[currentTree] +
                "\",\"moisture_pct\":" + String(moisture, 1);
  if (temp > -100) body += ",\"soil_temp_c\":" + String(temp, 1);   // skip if sensor missing
  body += "}";

  WiFiClientSecure client;
  client.setInsecure();   // fine for a prototype
  HTTPClient http;
  http.begin(client, SCRIPT_URL);
  http.addHeader("Content-Type", "application/json");
  http.setFollowRedirects(HTTPC_DISABLE_FOLLOW_REDIRECTS);
  int code = http.POST(body);
  // Google answers 302 (redirect) after saving the row. That counts as success.
  Serial.printf("Sent to sheet, response code %d %s\n", code,
                (code == 200 || code == 302) ? "(OK)" : "(problem: check SCRIPT_URL and deployment)");
  http.end();
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  analogReadResolution(12);
  tempSensor.begin();
  connectWiFi();
  blink(currentTree + 1);
  sendReading();
  lastSend = millis();
}

void loop() {
  // Button: switch plant
  if (digitalRead(BUTTON_PIN) == LOW) {
    delay(50);
    if (digitalRead(BUTTON_PIN) == LOW) {
      currentTree = (currentTree + 1) % NUM_TREES;
      Serial.printf("Switched to plant %s. Reading in 30 seconds...\n", TREE_IDS[currentTree]);
      blink(currentTree + 1);
      switchedAt = millis();
      pendingAfterSwitch = true;
      while (digitalRead(BUTTON_PIN) == LOW) delay(10);   // wait for release
    }
  }

  if (pendingAfterSwitch && millis() - switchedAt >= SETTLE_MS) {
    pendingAfterSwitch = false;
    sendReading();
    lastSend = millis();
  }

  if (!pendingAfterSwitch && millis() - lastSend >= SEND_EVERY_MS) {
    sendReading();
    lastSend = millis();
  }

  delay(20);
}
