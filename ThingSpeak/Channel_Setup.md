# ThingSpeak channel setup

Create a ThingSpeak channel and enable these three fields:

| Field | Name | Value |
|---|---|---|
| Field 1 | Air Temperature | DHT11 temperature in °C |
| Field 2 | Air Humidity | DHT11 relative humidity in % |
| Field 3 | Soil Moisture | Calibrated estimate in % |

## Configure the Arduino sketch
Copy the Channel ID and Write API Key from the channel's API Keys tab into:
- `CHANNEL_ID`
- `WRITE_API_KEY`

Enter your Wi-Fi details in:
- `WIFI_SSID`
- `WIFI_PASSWORD`

Do not publish real Wi-Fi passwords or API keys in a public repository. If credentials were committed accidentally, regenerate the API key.

## Upload interval
The sketch uploads every 20 seconds. Keep the interval within your ThingSpeak account's permitted update rate.

## Reading accuracy
The soil moisture percentage is an estimate based on dry and wet calibration readings from your own sensor. It is not a universal measurement and should be calibrated using your soil and probe.
