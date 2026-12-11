# SmartFarm Aquaculture Controller V0.3

ESP32-based aquaculture controller for family pond management with MQTT & Home Assistant integration.

## Features

- **Autonomous Control**: Works independently even without Home Assistant
- **Multi-Species Support**: Profiles for Koi, Catfish, Shrimp, Tilapia, and more
- **4 Operating Modes**: AUTO, MANUAL, SCHEDULE, SAFE
- **Safe Runtime Operation Profiles**: `SENSOR_TEST`, `NO_LIVESTOCK_TEST`, and `PRODUCTION`
- **Commissioning Interlocks**: Separate `can_no_load_test`, `can_production`, retained block reasons, and livestock confirmation
- **Core Sensors**:
  - Water Temperature (DS18B20)
  - pH Level (via ADS1115)
  - Dissolved Oxygen (via ADS1115)
  - Turbidity (AGRINOVO TUR-100, RS485)
  - CO2 (AGRINOVO CO2-100, RS485, reference only)

- **Relay Control** (8-channel):
  - Aerator (Máy sục khí)
  - Water Pump (Bơm cấp nước)
  - Circulation Pump (Bơm tuần hoàn)
  - Feeder (Máy cho ăn)
  - Valve (Van)
  - Light (Đèn)
  - 2x Spare

## Hardware Requirements

- DC812 / ESP32 Relay X8 board matching the shift-register wiring in `docs/wiring.md`
- DS18B20 Temperature Sensor
- pH Electrode + ADS1115 ADC Module
- Dissolved Oxygen Probe + ADS1115
- AGRINOVO TUR-100 and CO2-100 RS485 probes, with distinct Modbus addresses
- Water Level Sensor
- Sensor power supply rated for the connected modules
- DC supply rated for the board revision (the X8 reference board uses 9-24V DC)

The X8 board drives its eight relays through shift registers, not individual ESP32 GPIO pins. Firmware relay numbering and sensor wiring are documented in [`docs/wiring.md`](docs/wiring.md). Verify the board revision and sensor signal voltages before connecting equipment.

## Getting Started

### 1. Clone Repository
```bash
git clone https://github.com/tomnyle/SmartFarm-Aquaculture.git
cd SmartFarm-Aquaculture
```

### 2. Configure
Edit `include/app_config.h`:
- WiFi SSID & Password
- MQTT Broker Address
- Device Name & Location
- pH and dissolved-oxygen calibration voltage points
- RS485 sensor addresses and the shrimp/freshwater turbidity alert thresholds in `include/species_rules.h`
- `SENSOR_TEST_MODE` (`false` permits profile eligibility checks; leave `true` during sensor-only checkout)

### 3. Build & Upload
```bash
platformio run -e esp32dev -t upload
```

### 4. Monitor Serial Output
```bash
platformio device monitor -b 115200
```

## System Architecture

```
         Home Assistant
              │
             MQTT
              │
      Aquaculture ESP32
              │
    ┌─────────┼─────────┐
    │         │         │
Sensors  Rule Engine  Outputs
    │         │         │
    └─────────┼─────────┘
         Local Controller
```

## Operating Modes

### AUTO Mode
ESP32 automatically controls relays based on sensor readings and active profile thresholds.

### MANUAL Mode
Control relays directly from Home Assistant. Manual relay commands do not
require valid or visible sensor readings, but ON commands remain blocked while
`SENSOR_TEST_MODE=true` or mode is `SAFE`. OFF commands remain available.

### SCHEDULE Mode
Execute predefined schedules (e.g., feeding times).

### SAFE Mode
Activated when critical errors detected:
- Sensor failures
- Water level too low
- Temperature critical
- DO critical

## Operation Profile State Machine

The firmware now keeps a second safety layer for commissioning and production selection:

- `SENSOR_TEST`
  - Sensor-only validation.
  - AUTO outputs stay locked OFF; MANUAL commands can operate relays if
    `SENSOR_TEST_MODE=false` and mode is not `SAFE`.
  - ON commands are suppressed while `SENSOR_TEST_MODE=true` or mode is `SAFE`.
  - AUTO rules are skipped.
- `NO_LIVESTOCK_TEST`
  - Wet / no-load test with no animals.
  - Allowed only when:
    - required sensors are valid (`water_temp`, `pH`, `DO`, `turbidity`) and the turbidity alarm limit is configured
    - no required sensor fault is active
    - `SENSOR_TEST_MODE=false`
    - no critical condition is active
    - no external output lock is active (currently `SAFE` mode)
    - relay test status is `PASSED`
- `PRODUCTION`
  - Real livestock production.
  - Requires everything from `NO_LIVESTOCK_TEST`, plus:
    - retained `livestock_present=ON`
    - no active alarm is present

Runtime note:

- `SENSOR_TEST_MODE` is its own blocker and always forces the active profile back to `SENSOR_TEST`.
- The active `SENSOR_TEST` profile locks AUTO outputs. MANUAL is an explicit
  override for missing/invalid sensors only; it cannot override `SAFE` or
  `SENSOR_TEST_MODE`.

Requested profile changes from Home Assistant are never trusted blindly:

- Unsafe `NO_LIVESTOCK_TEST` requests are downgraded to `SENSOR_TEST`.
- Unsafe `PRODUCTION` requests are downgraded to the safest valid profile:
  - `PRODUCTION` when fully eligible
  - otherwise `NO_LIVESTOCK_TEST` when commissioning-safe
  - otherwise `SENSOR_TEST`

Stable blocker codes published by the firmware:

- `required_sensor_invalid`
- `sensor_fault_active`
- `relay_test_not_passed`
- `outputs_locked`
- `sensor_test_mode_enabled`
- `active_alarm`
- `livestock_not_confirmed`
- `critical_condition_active`

## Profiles

Each species has predefined parameter ranges:

```json
{
  "name": "shrimp",
  "temperature": { "min": 28, "max": 32 },
  "ph": { "min": 7.5, "max": 8.5 },
  "do": { "min": 5.0 }
}
```

## MQTT Topics

Core retained topics:

- `smartfarm/aquaculture/sensor/*` - Sensor readings
- `smartfarm/aquaculture/sensor/turbidity_status` - Turbidity status based on the active species profile
- `smartfarm/aquaculture/output/*` - Output states
- `smartfarm/aquaculture/control/*/set` - Output commands
- `smartfarm/aquaculture/config/mode/set|state`
- `smartfarm/aquaculture/config/species/set|state`
- `smartfarm/aquaculture/config/operation_profile/set|selected|actual`
- `smartfarm/aquaculture/config/livestock_present/set|state`
- `smartfarm/aquaculture/config/relay_test/set|requested|state`
- `smartfarm/aquaculture/eligibility/can_no_load_test`
- `smartfarm/aquaculture/eligibility/can_production`
- `smartfarm/aquaculture/eligibility/outputs_locked`
- `smartfarm/aquaculture/eligibility/required_sensors_valid`
- `smartfarm/aquaculture/eligibility/sensor_fault_active`
- `smartfarm/aquaculture/eligibility/any_active_alarm`
- `smartfarm/aquaculture/eligibility/critical_condition_active`
- `smartfarm/aquaculture/eligibility/block_reason_codes`
- `smartfarm/aquaculture/eligibility/block_reason_summary`
- `smartfarm/aquaculture/eligibility/production_block_reason`
- `smartfarm/aquaculture/eligibility/active_reminder`
- `smartfarm/aquaculture/eligibility/blockers/*`

Home Assistant MQTT discovery also creates entities for:

- operation profile selector
- active profile sensor
- livestock present switch
- relay test request selector and status sensor
- can no-load test
- can production
- outputs locked
- production block reason / active reminder
- per-blocker reminder indicators

Binary-sensor style eligibility and blocker topics publish retained `ON` / `OFF` payloads. Select entities publish fixed option strings such as `SENSOR_TEST`, `NO_LIVESTOCK_TEST`, `PRODUCTION`, `NOT_STARTED`, `IN_PROGRESS`, `PASSED`, and `FAILED`.

## Home Assistant Automation Example

Example persistent notification when a requested profile is rejected or the active block reason changes:

```yaml
automation:
  - alias: Aquaculture profile blocked
    trigger:
      - platform: state
        entity_id:
          - sensor.aquaculture_operation_profile_block_summary
          - sensor.aquaculture_active_profile
    condition:
      - condition: template
        value_template: >
          {{ states('sensor.aquaculture_operation_profile_block_summary') not in
             ['All profile conditions satisfied', 'unknown', 'unavailable'] }}
    action:
      - service: persistent_notification.create
        data:
          title: Aquaculture profile reminder
          message: >
            Requested={{ states('select.aquaculture_operation_profile') }}
            Actual={{ states('sensor.aquaculture_active_profile') }}
            Summary={{ states('sensor.aquaculture_operation_profile_block_summary') }}
```

## Documentation

See `/docs` folder for:
- `architecture.md` - System design
- `sensors.md` - Sensor specifications & calibration
- `wiring.md` - Hardware wiring diagram
- `mqtt.md` - MQTT protocol details

## License

MIT License - See LICENSE file

## Author

Tom Nyle (tomnyle) - 2026
