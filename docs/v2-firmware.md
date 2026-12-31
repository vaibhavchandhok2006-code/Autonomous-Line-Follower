# Version 2 firmware

Tabs: `lfr_main`, `read_sensor`, `SensorCalibration`, `motor`, `PID`.

## Sensing
- `ADCSRA = (ADCSRA & 0b11111000) | 0x04;` sets the ADC prescaler to 16
- Weights 10 to 80 (centre 45)
- Active sensors are grouped into clusters; the one nearest the previous position is followed
- A cluster is accepted if it is within 12 of the last position or has 3 or more sensors

## Calibration
- In-place spin, 3 sweeps of 4 steps, 300 ms per step at PWM 100
- Records each sensor's minimum and maximum and stores the midpoint threshold
- Runs at every power-up: 4 s of LED blinks, the spin, then a 3 s pause before the run
- In `lfr_main`, thresholds are held in RAM only

## EEPROM calibration (`lfr_eeprom` sketch)
- Address 0: magic byte `0xA5`; address 1: boot flag; addresses 2-17: eight thresholds
- Normal boot loads the saved thresholds and blinks 3 times quickly
- Press reset again during the 4 s blink window to recalibrate
- A board with nothing saved calibrates on first boot

## Control

| Setting | Value |
|---|---|
| Kp, Ki, Kd | 5.2, 0, 20 |
| Deadband | error of 5 or less treated as 0 |
| Derivative filter | `D = D * 0.85 + raw_D` |
| Base speed | 215, reduced to 135 when error is 15 or more |
| Maximum / recovery turn speed | 255 / 145 |
| Motor trim (left, right) | 0.95, 1.00 |
