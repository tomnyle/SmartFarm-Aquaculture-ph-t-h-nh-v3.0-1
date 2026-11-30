# Sensor Specifications & Calibration

## Temperature Sensor (DS18B20)

### Specifications
- Sensor: Dallas DS18B20
- Protocol: 1-Wire (GPIO23 on DC812)
- Resolution: 12-bit
- Accuracy: ±0.5°C (-10 to 85°C)
- Response Time: ~750ms
- Cost: ~$1-2

### Wiring
```
DS18B20
  ├─ VCC (Red) → 3.3V or 5V
  ├─ GND (Black) → GND
  └─ DATA (Yellow) → GPIO23 (with 4.7k pull-up to 3.3V)
```

### Calibration
DS18B20 has built-in calibration. Optional offset correction:

```cpp
sensor.setCalibrationOffset(offset_degrees_C);
```

## pH Sensor

### Specifications
- Electrode: Glass electrode (analog output)
- Amplifier Module: PH meter analog module
- ADC: ADS1115 (16-bit, I2C)
- Sensitivity: ~59mV per pH unit (at 25°C)
- Accuracy: ±0.2 pH (after calibration)
- Response Time: 30-60 seconds
- Cost: $15-30

### Wiring
```
PH Electrode → Amplifier → ADS1115 A1
  ├─ VCC → 3.3V
  ├─ GND → GND
  └─ OUT → ADS1115 A1

ADS1115 → ESP32
  ├─ VCC → 3.3V
  ├─ GND → GND
  ├─ SDA → GPIO21
  └─ SCL → GPIO22
```

DC812 firmware mapping: ADS1115 address `0x48`, SDA/SCL to GPIO21/GPIO22,
turbidity on A0, pH on A1, and dissolved oxygen on A2. Power the ADS1115 at
3.3V and do not allow any analog input to exceed 3.3V.

### Calibration (Two-Point)

Must do two-point calibration before use:

1. **Calibration Point 1 (pH 7.0 or 6.86)**
   - Place electrode in buffer solution pH 7.0
   - Record the voltage printed by the firmware.

2. **Calibration Point 2 (pH 4.0 or 10.0)**
   - Place electrode in second buffer solution
   - Record the voltage printed by the firmware.

Enter both voltage/pH pairs in `include/app_config.h`, then set
`PH_CALIBRATION_ENABLED` to `1`.

### Maintenance
- Storage: Keep electrode in storage solution
- Cleaning: Rinse with distilled water before use
- Replacement: Electrode typically lasts 1-2 years

## Dissolved Oxygen Sensor

### Specifications
- Type: Optical DO probe or analog DO sensor
- ADC: ADS1115 (16-bit, I2C)
- Range: 0-20 mg/L (or 0-100%)
- Accuracy: ±0.3 mg/L (after calibration)
- Response Time: 10-30 seconds
- Cost: $40-100 (most expensive sensor)

### Wiring
```
DO Probe → Amplifier → ADS1115 A2
  ├─ VCC → 3.3V or 5V
  ├─ GND → GND
  └─ OUT → ADS1115 A2
```

### Calibration (Two-Point Recommended)

1. **Zero Calibration (0% DO)**
   - Use nitrogen gas or boiled water
   - Record voltage
   - Record the zero-oxygen voltage printed by the firmware.

2. **Span Calibration (100% DO)**
   - Expose probe to air-saturated water
   - Record voltage at 100% saturation
   - Note: 100% varies by temperature and altitude
   - At sea level, 25°C: about 8.2 mg/L for freshwater

Set `DO_ZERO_VOLTAGE` and `DO_SATURATION_VOLTAGE` in
`include/app_config.h`, then set `DO_CALIBRATION_ENABLED` to `1`. The firmware
uses a freshwater, sea-level temperature estimate to convert saturation
percentage to mg/L; follow the probe manufacturer's procedure where it differs.

### Turbidity calibration

The firmware reads the A0 voltage and maps 0–3.3V to 0–4095 ADC counts. Verify
the clean-water and expected high-turbidity readings, then tune the
species-specific `turbidity_max` values in `include/species_rules.h`. Set
`TURBIDITY_CALIBRATION_ENABLED` to `1` only after verifying these thresholds.

## Water Level Sensor

### Specifications
- Type: Ultrasonic or capacitive water level sensor
- Signal: 0-5V analog (read via ADS1115)
- Accuracy: ±2-5% of range
- Response Time: <100ms
- Cost: $10-20

### Wiring
```
Water Level Sensor
  ├─ VCC → 5V
  ├─ GND → GND
  └─ OUT → an unused ADS1115 channel (not available in the current DC812 mapping)
```

### Calibration

1. **Measure empty level (0%)**
   ```cpp
   sensor.setMinMaxLevel(0, 100);  // in cm
   ```

2. **Measure full level (100%)**
   ```cpp
   sensor.setCalibrationPoints(adc_empty, adc_full, 0, 100);
   ```

## Sensor Selection Strategy

### Phase 1 (V0.1) - Essential Only
✓ Temperature (DS18B20)
✓ pH (via ADS1115)
✓ Dissolved Oxygen (via ADS1115)
✓ Water Level (via ADS1115)

### Phase 2 - Enhanced Monitoring
- ORP (Oxidation potential)
- Conductivity/Salinity

### Phase 3 - Advanced Analysis
- Ammonia/Nitrite/Nitrate
- Turbidity
- Pressure/Depth

## Recommended Suppliers

- **Sensors**: AliExpress, DFRobot, Adafruit
- **Modules**: Taobao, Amazon
- **Electrodes**: YSI, Hach (expensive but accurate)

## Cost Estimate (Phase 1)

| Component | Cost | Notes |
|-----------|------|-------|
| DS18B20 | $2 | Temperature |
| PH Probe + Module | $25 | Full kit |
| DO Probe + Module | $80 | Most expensive |
| Water Level | $15 | Ultrasonic |
| ADS1115 (2x) | $5 | ADC modules |
| **Total** | **~$127** | USD |

Note: Prices vary significantly by region and supplier quality.
