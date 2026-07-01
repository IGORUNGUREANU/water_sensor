# Arduino Water Presence Detector (UNO + ROHS LCD)

This project reads a water sensor on an **Arduino UNO**, detects whether water is present, and shows live status on a **16x2 I2C LCD display** (often marked ROHS).

## Hardware

- Arduino UNO
- Water sensor module (analog output)
- 16x2 I2C LCD display (ROHS-marked module)
- Jumper wires

## Wiring

### Water sensor -> Arduino UNO

- VCC -> 5V
- GND -> GND
- S -> A3

### I2C LCD -> Arduino UNO

- VCC -> 5V
- GND -> GND
- SDA -> A4
- SCL -> A5

## Sketch location

- `water_sensor_display/water_sensor_display.ino`

## Arduino IDE setup

1. Open `water_sensor_display/water_sensor_display.ino` in Arduino IDE.
2. Install library: **LiquidCrystal I2C** (by Frank de Brabander or compatible).
3. Select board: **Arduino Uno**.
4. Select port: **COM3**.
5. Upload.

## Operation

- LCD line 1 shows raw analog value.
- LCD line 2 shows water status: `DETECTED` or `NONE`.
- Built-in LED (pin 13) turns ON when water is detected.
- Serial Monitor at 9600 baud prints sensor and state.

## Calibration

1. Keep sensor dry and note typical value.
2. Touch sensor with water and note typical value.
3. Adjust in sketch:
   - `WATER_THRESHOLD`
   - `HYSTERESIS`

Example: If dry is around 120 and wet is around 650, a threshold near 300-400 works well.

## If LCD is blank

In the sketch, change LCD address from `0x27` to `0x3F`:

```cpp
LiquidCrystal_I2C lcd(0x3F, 16, 2);
```
