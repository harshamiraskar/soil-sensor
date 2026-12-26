# AGRI-BOT – IoT Soil and Weather Monitoring

Arduino IDE firmware and setup notes for an ESP8266-based soil and weather monitoring prototype.

## Hardware covered
- NodeMCU ESP8266
- DHT11 temperature and relative-humidity sensor
- Analog soil-moisture sensor
- Analog pH sensor module
- RS485 NPK soil sensor (Modbus RTU) and MAX485 transceiver
- CD4051 analog multiplexer (required to read both analog sensors through the ESP8266's single A0 input)
- Wi-Fi and ThingSpeak

> **Important:** Sensor models and calibration values vary. The firmware uses configurable example Modbus settings for the NPK sensor and placeholder pH/moisture calibration values. Verify these against the labels/datasheets for your exact modules before relying on readings. Do not present uncalibrated readings as laboratory-grade measurements.

## Repository contents
- `Arduino_Code/AgriBot_ESP8266.ino` – main firmware
- `Circuit_Diagram/Connections.md` – wiring assumptions
- `Libraries/Required_Libraries.md` – Arduino IDE libraries
- `ThingSpeak/Channel_Setup.md` – channel field mapping and setup

## Quick start
1. Install the ESP8266 board package in Arduino IDE and select your NodeMCU board.
2. Install the libraries listed in `Libraries/Required_Libraries.md`.
3. Wire the hardware using `Circuit_Diagram/Connections.md`.
4. Open the sketch and enter your Wi-Fi SSID/password and ThingSpeak Write API Key.
5. Check the NPK sensor's Modbus address, baud rate, register map and calibration values. Change the constants in the sketch to match the sensor manual.
6. Upload the sketch and open Serial Monitor at 115200 baud.
7. Confirm stable sensor values locally before enabling routine cloud logging.

## ThingSpeak
The sketch sends temperature, humidity, soil moisture, pH voltage, and N/P/K values to fields 1–7. See `ThingSpeak/Channel_Setup.md`.

## Safety and accuracy
- Never connect a sensor output above the ESP8266 ADC input limit. Many NodeMCU boards scale A0 to about 3.3 V, but bare ESP8266 ADC input range is lower; verify your board.
- Use a suitable regulated supply and common ground. Do not power high-current sensor loads from an ESP8266 GPIO.
- RS485 A/B polarity and register maps differ between vendors.
- Calibrate pH with suitable buffer solutions and moisture with dry/wet soil references.
- This prototype monitors sensor readings; it does not independently validate soil nutrient availability or provide agronomic recommendations.
