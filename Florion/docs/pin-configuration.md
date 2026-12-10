# Florion pin configuration

The following mapping is taken from the provided firmware. Verify it against the actual wiring before uploading or energizing the hardware.

## ESP32 GPIO mapping

| Component | ESP32 GPIO | Firmware symbol |
|---|---:|---|
| DHT11 data | 4 | `DHTPIN` |
| Water-level sensor analog output | 32 | `WATER_PIN` |
| Soil-moisture sensor analog output | 35 | `SOIL_PIN` |
| Rain sensor digital output | 27 | `RAIN_PIN` |
| LDR analog output | 34 | `LDR_PIN` |
| Buzzer relay input | 15 | `RELAY_BUZZER` |
| Pump relay input | 5 | `RELAY_PUMP` |
| Fan relay input | 18 | `RELAY_FAN` |
| LED relay input | 19 | `RELAY_LED` |
| LCD SDA | 21 | `Wire.begin(21, 22)` |
| LCD SCL | 22 | `Wire.begin(21, 22)` |

## LCD and relay configuration

- LCD address: `0x27`
- LCD size: 16 columns × 2 rows
- Relay polarity: active LOW (`LOW` = ON, `HIGH` = OFF)

## Calibration constants in firmware

| Constant | Value |
|---|---:|
| `WATER_EMPTY_RAW` | 800 |
| `WATER_FULL_RAW` | 3000 |
| `SOIL_DRY_RAW` | 4000 |
| `SOIL_WET_RAW` | 1300 |
| `LDR_THRESHOLD` | 1800 |
| `SOIL_PUMP_ON` | 35% |
| `SOIL_PUMP_OFF` | 45% |
| `FAN_ON_TEMP` | 40 °C |
| `FAN_OFF_TEMP` | 35 °C |

The calibration values are project defaults from the supplied sketch. Recalibrate for the actual sensors and physical setup.
