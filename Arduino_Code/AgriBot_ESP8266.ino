/*
  AGRI-BOT – ESP8266 soil and weather monitoring
  Hardware assumptions:
    - DHT11 on D4
    - Soil moisture analog output -> CD4051 channel 0
    - pH module analog output -> CD4051 channel 1
    - CD4051 common/Z output -> NodeMCU A0
    - CD4051 S0/S1/S2 -> D5/D6/D7
    - RS485 MAX485 RO -> D1, DI -> D2, DE+RE tied -> D0
    - NPK sensor is Modbus RTU, default address 1, 4800 baud,
      function 0x03, starting register 0x001E (VERIFY with sensor manual)
  Change all pin/register/calibration settings for your actual modules.
*/

#include <ESP8266WiFi.h>
#include <ThingSpeak.h>
#include <DHT.h>
#include <SoftwareSerial.h>

// ---------- USER CONFIGURATION ----------
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

unsigned long THINGSPEAK_CHANNEL_ID = 0;  // Replace with your channel ID
const char* THINGSPEAK_WRITE_API_KEY = "YOUR_WRITE_API_KEY";

// ---------- PIN CONFIGURATION ----------
#define DHT_PIN D4
#define DHT_TYPE DHT11
#define MUX_S0 D5
#define MUX_S1 D6
#define MUX_S2 D7
#define RS485_RX D1
#define RS485_TX D2
#define RS485_DE_RE D0

// ---------- SENSOR CONFIGURATION ----------
const uint8_t NPK_SLAVE_ID = 1;
const uint32_t NPK_BAUD = 4800;
const uint16_t NPK_START_REGISTER = 0x001E; // VERIFY against your NPK sensor manual

// Calibrate these using your own sensor and reference samples.
const int MOISTURE_DRY_ADC = 850;
const int MOISTURE_WET_ADC = 350;

// pH calibration: measure ADC voltage in pH 7 and pH 4 buffer solutions.
// These are placeholders, not universal values.
const float PH7_VOLTAGE = 2.50f;
const float PH4_VOLTAGE = 3.00f;

const unsigned long UPLOAD_INTERVAL_MS = 20000; // ThingSpeak minimum update interval
const unsigned long MODBUS_TIMEOUT_MS = 1000;

DHT dht(DHT_PIN, DHT_TYPE);
SoftwareSerial npkSerial(RS485_RX, RS485_TX);
WiFiClient wifiClient;

unsigned long lastUpload = 0;

uint16_t modbusCRC(const uint8_t* data, uint8_t length) {
  uint16_t crc = 0xFFFF;
  for (uint8_t pos = 0; pos < length; pos++) {
    crc ^= data[pos];
    for (uint8_t i = 0; i < 8; i++) {
      if (crc & 1) crc = (crc >> 1) ^ 0xA001;
      else crc >>= 1;
    }
  }
  return crc;
}

void selectMuxChannel(uint8_t channel) {
  digitalWrite(MUX_S0, channel & 0x01);
  digitalWrite(MUX_S1, (channel >> 1) & 0x01);
  digitalWrite(MUX_S2, (channel >> 2) & 0x01);
  delay(10); // allow multiplexer and ADC input to settle
}

int readMuxADC(uint8_t channel) {
  selectMuxChannel(channel);
  (void)analogRead(A0); // discard first reading after switching channels
  delay(5);
  return analogRead(A0);
}

float moisturePercent(int raw) {
  float pct = (float)(MOISTURE_DRY_ADC - raw) * 100.0f /
              (float)(MOISTURE_DRY_ADC - MOISTURE_WET_ADC);
  return constrain(pct, 0.0f, 100.0f);
}

float adcToVoltage(int raw) {
  // NodeMCU A0 scaling varies by board. Verify the actual A0 range/scaling.
  return raw * (3.3f / 1023.0f);
}

float estimatePH(float voltage) {
  // Linear interpolation from the two calibration voltages.
  if (fabs(PH7_VOLTAGE - PH4_VOLTAGE) < 0.001f) return NAN;
  float ph = 7.0f + (voltage - PH7_VOLTAGE) * (4.0f - 7.0f) /
             (PH4_VOLTAGE - PH7_VOLTAGE);
  return constrain(ph, 0.0f, 14.0f);
}

bool readNPK(uint16_t &nitrogen, uint16_t &phosphorus, uint16_t &potassium) {
  while (npkSerial.available()) npkSerial.read();

  uint8_t request[8] = {
    NPK_SLAVE_ID, 0x03,
    (uint8_t)(NPK_START_REGISTER >> 8),
    (uint8_t)(NPK_START_REGISTER & 0xFF),
    0x00, 0x03, 0, 0
  };
  uint16_t crc = modbusCRC(request, 6);
  request[6] = crc & 0xFF;
  request[7] = crc >> 8;

  digitalWrite(RS485_DE_RE, HIGH);
  delay(2);
  npkSerial.write(request, sizeof(request));
  npkSerial.flush();
  delay(2);
  digitalWrite(RS485_DE_RE, LOW);

  uint8_t response[11];
  uint8_t count = 0;
  unsigned long start = millis();
  while (millis() - start < MODBUS_TIMEOUT_MS && count < sizeof(response)) {
    if (npkSerial.available()) response[count++] = npkSerial.read();
    yield();
  }

  if (count != 11 || response[0] != NPK_SLAVE_ID ||
      response[1] != 0x03 || response[2] != 0x06) {
    Serial.println(F("NPK Modbus response missing/invalid. Check wiring and register settings."));
    return false;
  }

  uint16_t receivedCRC = response[9] | ((uint16_t)response[10] << 8);
  if (modbusCRC(response, 9) != receivedCRC) {
    Serial.println(F("NPK Modbus CRC error."));
    return false;
  }

  nitrogen   = ((uint16_t)response[3] << 8) | response[4];
  phosphorus = ((uint16_t)response[5] << 8) | response[6];
  potassium  = ((uint16_t)response[7] << 8) | response[8];
  return true;
}

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  Serial.print(F("Connecting to Wi-Fi"));
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(500);
    Serial.print('.');
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print(F("Wi-Fi connected. IP: "));
    Serial.println(WiFi.localIP());
  } else {
    Serial.println(F("Wi-Fi connection failed; will retry later."));
  }
}

void setup() {
  Serial.begin(115200);
  delay(100);

  pinMode(MUX_S0, OUTPUT);
  pinMode(MUX_S1, OUTPUT);
  pinMode(MUX_S2, OUTPUT);
  pinMode(RS485_DE_RE, OUTPUT);
  digitalWrite(RS485_DE_RE, LOW);

  dht.begin();
  npkSerial.begin(NPK_BAUD);
  connectWiFi();
  ThingSpeak.begin(wifiClient);

  Serial.println(F("AGRI-BOT started."));
}

void loop() {
  if (millis() - lastUpload < UPLOAD_INTERVAL_MS) {
    delay(50);
    return;
  }
  lastUpload = millis();

  connectWiFi();

  float airTemp = dht.readTemperature();
  float humidity = dht.readHumidity();

  int moistureRaw = readMuxADC(0);
  float moisture = moisturePercent(moistureRaw);

  int phRaw = readMuxADC(1);
  float phVoltage = adcToVoltage(phRaw);
  float phValue = estimatePH(phVoltage);

  uint16_t nitrogen = 0, phosphorus = 0, potassium = 0;
  bool npkValid = readNPK(nitrogen, phosphorus, potassium);

  Serial.println(F("\n----- AGRI-BOT SENSOR DATA -----"));
  if (isnan(airTemp) || isnan(humidity)) {
    Serial.println(F("DHT11 read failed."));
  } else {
    Serial.printf("Air temperature: %.1f C\n", airTemp);
    Serial.printf("Air humidity: %.1f %%\n", humidity);
  }
  Serial.printf("Soil moisture raw: %d, estimated: %.1f %%\n", moistureRaw, moisture);
  Serial.printf("pH ADC raw: %d, voltage: %.3f V, estimated pH: %.2f\n",
                phRaw, phVoltage, phValue);

  if (npkValid) {
    Serial.printf("N: %u, P: %u, K: %u\n", nitrogen, phosphorus, potassium);
  } else {
    Serial.println(F("NPK values unavailable; check sensor manual/settings."));
  }

  if (WiFi.status() == WL_CONNECTED && THINGSPEAK_CHANNEL_ID != 0 &&
      String(THINGSPEAK_WRITE_API_KEY) != "YOUR_WRITE_API_KEY") {
    ThingSpeak.setField(1, isnan(airTemp) ? 0 : airTemp);
    ThingSpeak.setField(2, isnan(humidity) ? 0 : humidity);
    ThingSpeak.setField(3, moisture);
    ThingSpeak.setField(4, phVoltage); // Upload voltage; calibrated pH is printed locally
    if (npkValid) {
      ThingSpeak.setField(5, nitrogen);
      ThingSpeak.setField(6, phosphorus);
      ThingSpeak.setField(7, potassium);
    }

    int status = ThingSpeak.writeFields(THINGSPEAK_CHANNEL_ID, THINGSPEAK_WRITE_API_KEY);
    Serial.println(status == 200 ? F("ThingSpeak update successful.")
                                : String("ThingSpeak update failed. HTTP status: ") + status);
  } else {
    Serial.println(F("Cloud upload skipped: configure Wi-Fi and ThingSpeak credentials."));
  }
}
