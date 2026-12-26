/*
  AGRI-BOT – ESP8266 + DHT11 + Soil Moisture + ThingSpeak

  Hardware:
    - NodeMCU ESP8266
    - DHT11 data pin -> D4
    - Soil moisture sensor analog output (AO) -> A0
    - Sensor VCC and GND -> suitable supply and common GND

  Configure Wi-Fi, ThingSpeak channel ID and Write API Key below.
  Calibrate MOISTURE_DRY_RAW and MOISTURE_WET_RAW for your sensor.
*/

#include <ESP8266WiFi.h>
#include <ThingSpeak.h>
#include <DHT.h>

// -------- Wi-Fi credentials --------
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// -------- ThingSpeak credentials --------
unsigned long CHANNEL_ID = 0; // Replace with your ThingSpeak channel ID
const char* WRITE_API_KEY = "YOUR_WRITE_API_KEY";

// -------- Sensor configuration --------
#define DHT_PIN D4
#define DHT_TYPE DHT11
#define SOIL_PIN A0

// Change these after testing your sensor in dry and wet soil.
// Typical example values only; your readings may differ.
const int MOISTURE_DRY_RAW = 850; // reading in dry condition
const int MOISTURE_WET_RAW = 350; // reading in wet condition

// ThingSpeak free channels generally require at least 15 seconds between updates.
// Use 20 seconds to provide a margin.
const unsigned long UPLOAD_INTERVAL_MS = 20000;

DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient client;
unsigned long lastUploadTime = 0;

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.print("Connecting to Wi-Fi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long startTime = millis();
  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 20000) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Wi-Fi connected!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("Wi-Fi connection failed. Will retry later.");
  }
}

float getSoilMoisturePercent(int rawValue) {
  // Many resistive/capacitive modules produce a lower ADC value when wet.
  // If your sensor behaves oppositely, swap the dry and wet calibration values.
  if (MOISTURE_DRY_RAW == MOISTURE_WET_RAW) return 0.0;

  float percentage =
      (float)(MOISTURE_DRY_RAW - rawValue) * 100.0 /
      (float)(MOISTURE_DRY_RAW - MOISTURE_WET_RAW);

  return constrain(percentage, 0.0, 100.0);
}

void setup() {
  Serial.begin(115200);
  delay(100);

  dht.begin();
  connectWiFi();
  ThingSpeak.begin(client);

  Serial.println();
  Serial.println("AGRI-BOT sensor monitoring started.");
}

void loop() {
  if (millis() - lastUploadTime < UPLOAD_INTERVAL_MS) {
    delay(100);
    return;
  }
  lastUploadTime = millis();

  connectWiFi();

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  int soilRaw = analogRead(SOIL_PIN);
  float soilMoisture = getSoilMoisturePercent(soilRaw);

  Serial.println();
  Serial.println("------ AGRI-BOT SENSOR READINGS ------");

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT11 reading failed. Check wiring.");
  } else {
    Serial.print("Air temperature: ");
    Serial.print(temperature);
    Serial.println(" °C");

    Serial.print("Air humidity: ");
    Serial.print(humidity);
    Serial.println(" %");
  }

  Serial.print("Soil moisture raw ADC: ");
  Serial.println(soilRaw);

  Serial.print("Estimated soil moisture: ");
  Serial.print(soilMoisture);
  Serial.println(" %");

  if (WiFi.status() == WL_CONNECTED &&
      CHANNEL_ID != 0 &&
      String(WRITE_API_KEY) != "YOUR_WRITE_API_KEY") {

    // ThingSpeak fields:
    // Field 1 = Air temperature (°C)
    // Field 2 = Air humidity (%)
    // Field 3 = Soil moisture (%)
    if (!isnan(temperature)) ThingSpeak.setField(1, temperature);
    if (!isnan(humidity)) ThingSpeak.setField(2, humidity);
    ThingSpeak.setField(3, soilMoisture);

    int responseCode =
        ThingSpeak.writeFields(CHANNEL_ID, WRITE_API_KEY);

    if (responseCode == 200) {
      Serial.println("ThingSpeak update successful.");
    } else {
      Serial.print("ThingSpeak update failed. HTTP error: ");
      Serial.println(responseCode);
    }
  } else {
    Serial.println("Cloud upload skipped. Check Wi-Fi and ThingSpeak credentials.");
  }
}
