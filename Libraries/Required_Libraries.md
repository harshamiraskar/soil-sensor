# Required Arduino IDE libraries

Install these through Arduino IDE Library Manager:

1. **ThingSpeak** – MathWorks ThingSpeak library.
2. **DHT sensor library** – Adafruit.
3. **Adafruit Unified Sensor** – dependency for the Adafruit DHT library.

Also install the ESP8266 board support package:
- Arduino IDE → Preferences → Additional Boards Manager URLs
- Add: `https://arduino.esp8266.com/stable/package_esp8266com_index.json`
- Tools → Board → Boards Manager → search for **esp8266** and install.
- Select the correct NodeMCU ESP8266 board under Tools → Board.

The sketch uses ESP8266 core networking and SoftwareSerial support. These are provided by the ESP8266 board package; no separate Modbus library is required because the sketch includes a basic Modbus RTU read implementation.

Use a compatible ThingSpeak library version and restart Arduino IDE after installation if the includes are not detected.
