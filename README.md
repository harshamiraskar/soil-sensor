# AGRI-BOT – IoT Soil and Weather Monitoring

Arduino IDE firmware for an ESP8266-based monitoring prototype using only the hardware currently available in the project.

## Hardware
- NodeMCU ESP8266
- DHT11 temperature and humidity sensor
- Analog soil moisture sensor
- Wi-Fi connection
- ThingSpeak IoT channel

**Not included:** NPK sensor and pH sensor. The current firmware does not measure or report NPK or soil pH.

## Repository contents
- `Arduino_Code/AgriBot_ESP8266.ino` – Arduino IDE sketch
- `Circuit_Diagram/Connections.md` – wiring guide
- `Libraries/Required_Libraries.md` – board package and libraries
- `ThingSpeak/Channel_Setup.md` – ThingSpeak channel fields

## Quick setup
1. Install the ESP8266 board package in Arduino IDE.
2. Install the required libraries.
3. Connect DHT11 DATA to D4 and soil moisture sensor AO to A0.
4. Enter Wi-Fi name/password and ThingSpeak channel ID/Write API Key in the sketch.
5. Calibrate the dry and wet soil ADC values in the sketch.
6. Select your NodeMCU ESP8266 board and correct COM port.
7. Upload and open Serial Monitor at 115200 baud.

## ThingSpeak fields
- Field 1: Air temperature (°C)
- Field 2: Air humidity (%)
- Field 3: Soil moisture (estimated %)

## Important notes
Sensor calibration values are examples and must be measured for your actual sensor. Verify the NodeMCU A0 input range before connecting the analog output. Some NodeMCU boards accept up to about 3.3 V at A0 due to an onboard divider, while the bare ESP8266 ADC input range is lower. Never exceed the specification of your particular board.
