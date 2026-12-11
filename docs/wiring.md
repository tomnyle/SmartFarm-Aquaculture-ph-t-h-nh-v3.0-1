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
| 18 | RS485 RX (verify board revision) |
| 19 | RS485 TX (verify board revision) |
| 32 | RS485 driver enable (verify board revision) |

The pH and dissolved-oxygen amplifiers connect to ADS1115 inputs A0 and A1 at
I2C address `0x48`. The AGRINOVO TUR-100 and CO2-100 connect to the board's
RS485 bus, not ADS1115 A2/A3 or the opto-isolated digital inputs. The X8
digital input terminals are not used by this firmware.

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
  If GPIO4 is not exposed on the board, the firmware pin and wiring must be
  changed to a confirmed available GPIO before the sensor can be used.
- DHT22 DATA connects to GPIO5; use a 4.7-10 kOhm pull-up for a bare sensor.
- BH1750 SDA/SCL connect to GPIO21/GPIO22 and use I2C address `0x23`.
- Connect the pH amplifier output to ADS1115 A0 and the DO amplifier output to
  ADS1115 A1; set the calibration voltages in `include/app_config.h`.
- RS485 A connects to the TUR-100 yellow and CO2-100 yellow wires.
- RS485 B connects to the TUR-100 green and CO2-100 white wires.
- Power the TUR-100 red/black wires from a 12-24 V DC supply and the CO2-100
  red/black wires from a 9-27 V DC supply. Use a supply within both ranges, and
  connect power ground to the board/transceiver signal ground as required.
  Do not connect sensor supply wires to the A/B terminals.
- PCB proposal for the TUR-100 connector `J_TUR100`: 4-pin terminal, pin 1 =
  +12 V sensor supply, pin 2 = sensor GND, pin 3 = RS485 A, pin 4 = RS485 B.
  Protect/fuse the 12 V branch and confirm connector orientation on the PCB.
  Keep the sensor supply separate from the board's 5 V pin.
- Both probes default to Modbus address 1. Configure the CO2-100 separately to
  address 2 before joining the bus, or set distinct addresses in
  `include/app_config.h`. Both must use 9600 baud, 8N1. Consult the manufacturer
  documentation when changing addresses.
- The GPIO18/19/32 RS485 mapping is based on an X8 example; confirm it on the
  actual board revision before use. Verify A/B polarity and bus termination for
  the installation. Do not assume the header TX2/RX2 pads are RS485 A/B.
- TUR-100 reports NTU; this build is configured for the ordered 0-400 NTU
  variant. If another range is ordered, update `TURBIDITY_RANGE_MAX_NTU` to
  match. Calibrate per the manufacturer's instructions. Initial alert levels
  are maintained separately for shrimp and freshwater fish in
  `include/species_rules.h`: >20 NTU watch, >50 warning, >100 high, >200
  critical. Both profiles start with these same trial values; tune them from
  pond measurements and species-specific operating guidance. The former raw
  ADC turbidity thresholds are not NTU limits.
- TUR-100 is required for output profiles. A failed Modbus read invalidates its
  current measurement and locks outputs; verify this with a disconnected probe.
- CO2-100 readings are displayed for reference only and do not affect alarms,
  profile eligibility or outputs. Its manufacturer requires sample pH 4.8-5.2;
  a direct pond reading outside that range is not reliable. Do not acidify the
  pond to satisfy this requirement. Its specified accuracy is ±5% of full
  scale, so check suitability for the concentrations of interest. Calibrate
  per the manufacturer instructions. Firmware accepts the standard 0.2-2200
  ppm range, not the optional extended range.

For pH calibration, measure the ADS1115 voltage in two known buffer solutions
and set `PH_CALIBRATION_VOLTAGE_1/2` and their matching pH values. For DO,
measure the zero-oxygen voltage and the span voltage, then set the
`DO_CALIBRATION_*` values to the corresponding dissolved-oxygen readings.
Unchanged default calibration voltages intentionally make pH and DO invalid,
which blocks no-load and production profiles until calibration is entered.

Connect sensor grounds to the controller ground. Power sensors only at the
voltage specified by their modules; do not connect sensor outputs to the
board's relay contacts or 9-24 V supply input.

Manufacturer references: [TUR-100](https://agrinovo.io/developers/tur-100/) and
[CO2-100](https://agrinovo.io/developers/co2-100/).
