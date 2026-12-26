# AGRI-BOT – Hardware connections

The current firmware uses a NodeMCU ESP8266, DHT11 and analog soil moisture sensor only.

## Wiring table

| Component | Pin | NodeMCU ESP8266 |
|---|---|---|
| DHT11 | VCC | 3.3 V (or module-rated supply) |
| DHT11 | GND | GND |
| DHT11 | DATA | D4 |
| Soil moisture sensor | VCC | Supply as specified by sensor |
| Soil moisture sensor | GND | GND |
| Soil moisture sensor | AO / Analog Out | A0 |

Use a common ground between the sensors and NodeMCU.

## Important voltage warning
Check the analog output voltage of the soil moisture module and the permitted A0 input range of your exact NodeMCU board before connecting it. Some NodeMCU boards include an input divider; the bare ESP8266 ADC does not accept 3.3 V directly. Use a suitable voltage divider or signal conditioning if needed. Do not connect a 5 V analog output directly to A0.

## Calibration
1. Upload the sketch and open Serial Monitor at 115200 baud.
2. Note the raw ADC reading with the probe in dry soil/air.
3. Note the raw ADC reading in well-watered soil (avoid immersing electronics unless the probe is designed for it).
4. Put these values into `MOISTURE_DRY_RAW` and `MOISTURE_WET_RAW` in the sketch.
5. Check the displayed percentage against several real soil conditions.

If your sensor gives a higher raw value when wet, swap the calibration values or reverse the formula.
