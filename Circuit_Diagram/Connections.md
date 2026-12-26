# AGRI-BOT wiring assumptions

These are proposed connections for the firmware. Confirm voltage levels and pin labels on your exact modules before powering the circuit.

## ESP8266 / NodeMCU connections

| Module | Module pin | NodeMCU pin |
|---|---|---|
| DHT11 | DATA | D4 |
| MAX485 | RO | D1 (ESP8266 RX) |
| MAX485 | DI | D2 (ESP8266 TX) |
| MAX485 | DE and RE (tied together) | D0 |
| CD4051 | S0 | D5 |
| CD4051 | S1 | D6 |
| CD4051 | S2 | D7 |
| CD4051 | Z / COM | A0 |
| CD4051 | X0 | Soil moisture analog output |
| CD4051 | X1 | pH module analog output |

## Power and ground
- Connect all module grounds to a common ground.
- Power each sensor according to its own datasheet.
- Check whether the NPK probe requires a separate supply and whether its RS485 transceiver is built in.
- Do not apply 5 V directly to ESP8266 GPIO pins.
- Verify the NodeMCU A0 input range. The bare ESP8266 ADC input is limited; some NodeMCU boards include an onboard divider that permits a wider A0 range.
- Ensure the analog signal presented to A0 never exceeds the board's specified limit.

## NPK RS485
Connect the NPK sensor's RS485 A/B pair to the MAX485 A/B terminals. If communication fails, check A/B polarity, baud rate, slave ID, parity, register address and required request format in the sensor manual. Some modules label A/B with opposite conventions.

## Analog multiplexer
The ESP8266 has one ADC input. This wiring uses a CD4051 to select the moisture or pH signal for A0. The sketch selects channel 0 for moisture and channel 1 for pH. Use a suitable signal-conditioning circuit if sensor output voltage exceeds the ADC limit.

## Important
This pin map is a suggested configuration, not a claim about the physical wiring already assembled. Confirm every connection against your actual board and modules before upload.
