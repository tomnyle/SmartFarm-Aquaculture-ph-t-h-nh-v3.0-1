# DC812 / ESP32 Relay X8 Wiring

This firmware uses the same shift-register board interface as the SmartGarden
`feature/x8-relay-input-mqtt` firmware. Confirm that the DC812 board revision
matches this pinout before flashing or connecting loads.

## Board GPIO map

| ESP32 GPIO | Board function |
| --- | --- |
| 13 | Shift-register output enable (active low) |
| 25 | Shared shift-register latch |
| 26 | Shared shift-register clock |
| 33 | Relay shift-register data |
| 27 | Input shift-register data |
| 5 | DHT22 data |
| 21 | I2C SDA (BH1750) |
| 22 | I2C SCL (BH1750) |
| 4 | DS18B20 1-Wire data |
| 35 | Turbidity analog input |
| 39 | CO2 analog input |
| 34, 36 | Not assigned by this firmware |

The pH and dissolved-oxygen amplifiers connect to ADS1115 inputs A0 and A1 at
I2C address `0x48`. GPIO35 and GPIO39 are ESP32 ADC1 inputs for turbidity and
CO2; they are not the board's opto-isolated digital inputs. Keep analog signals
within their module's permitted voltage range. The X8 digital input terminals
are not used by this firmware.

## Relay mapping

Relay numbers correspond to the numbers printed on the board:

| Board relay | Aquaculture output |
| --- | --- |
| 1 | Water pump |
| 2 | Aerator |
| 3 | Circulation pump |
| 4 | Feeder |
| 5 | Valve |
| 6 | Light |
| 7 | Spare 1 |
| 8 | Spare 2 |

The firmware commands all relays OFF during startup. Relay states published to
MQTT are commanded states; the board does not provide contact feedback. Test
each relay with a low-voltage load before attaching pumps, heaters or mains
equipment. Keep `SENSOR_TEST_MODE` enabled during sensor-only checkout. Setting
it to `false` only permits profile eligibility checks; it does not validate the
hardware or replace commissioning. Do not select `PRODUCTION` until the sensors,
calibration, relay wiring, and safeguards have been verified on the actual board.

## Sensors

- DS18B20 DATA connects to GPIO4 with a 4.7 kOhm pull-up to 3.3 V.
- DHT22 DATA connects to GPIO5; use a 4.7-10 kOhm pull-up for a bare sensor.
- BH1750 SDA/SCL connect to GPIO21/GPIO22 and use I2C address `0x23`.
- Connect the pH amplifier output to ADS1115 A0 and the DO amplifier output to
  ADS1115 A1; set the calibration voltages in `include/app_config.h`.
- Turbidity and CO2 analog outputs connect to GPIO35 and GPIO39 respectively.

For pH calibration, measure the ADS1115 voltage in two known buffer solutions
and set `PH_CALIBRATION_VOLTAGE_1/2` and their matching pH values. For DO,
measure the zero-oxygen voltage and the span voltage, then set the
`DO_CALIBRATION_*` values to the corresponding dissolved-oxygen readings.
Unchanged default calibration voltages intentionally make pH and DO invalid,
which blocks no-load and production profiles until calibration is entered.

Connect sensor grounds to the controller ground. Power sensors only at the
voltage specified by their modules; do not connect sensor outputs to the
board's relay contacts or 9-24 V supply input.
