# ThingSpeak channel setup

Create a ThingSpeak channel and enable these fields:

| Field | Name | Value uploaded |
|---|---|---|
| Field 1 | Air Temperature | DHT11 temperature in °C |
| Field 2 | Air Humidity | DHT11 relative humidity in % |
| Field 3 | Soil Moisture | Calibrated estimate in % |
| Field 4 | pH Sensor Voltage | Analog voltage estimate in V (not pH) |
| Field 5 | Nitrogen | NPK Modbus register value |
| Field 6 | Phosphorus | NPK Modbus register value |
| Field 7 | Potassium | NPK Modbus register value |

## Configure the sketch
Copy the channel ID and **Write API Key** from the channel's API Keys tab into:
- `THINGSPEAK_CHANNEL_ID`
- `THINGSPEAK_WRITE_API_KEY`

Enter Wi-Fi credentials in `WIFI_SSID` and `WIFI_PASSWORD`.

Do not publish real Wi-Fi passwords or API keys in a public repository. If credentials were committed accidentally, regenerate the API key and remove the credentials from the source.

## Upload interval
The sketch uses a 20-second interval. ThingSpeak channel update limits depend on the account and service settings; keep the interval within the currently permitted rate.

## Interpretation notes
- Field 3 is only meaningful after calibrating the dry and wet ADC values for the actual probe and soil.
- Field 4 deliberately stores pH sensor voltage. Convert to pH only after calibration with known buffer solutions and suitable signal conditioning.
- Fields 5–7 depend on the exact NPK sensor Modbus register map and scaling. Verify the sensor manual before treating them as mg/kg or any other unit.
