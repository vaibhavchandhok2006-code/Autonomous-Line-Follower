# Version 1 hardware

## Chassis
- **Back plate:** motor mounts, PCB and battery; 4 mm PLA, 60% infill; slotted PCB mounting
- **Sensor arm:** bolted-on separate part; look-ahead adjustable from 8 to 20 cm using 1 cm cut grooves; 3 mm PLA, 70-80% infill
- Sensor height settled at about 5-6 mm; track line width 38 mm

## Pins (as used in the firmware)

| Function | ESP32 GPIO |
|---|---|
| Sensors 1-6 (ADC1) | 36, 39, 34, 35, 32, 33 |
| Sensors 7-8 (ADC2) | 25, 26 |
| PWMA, AIN1, AIN2 | 16, 17, 18 |
| PWMB, BIN1, BIN2 | 19, 13, 22 |
| STBY | 23 |
| Button | 4 |
| LEDs (calibration, run) | 2, 0 |

## Power
2S LiPo (7.4 V) -> switch -> motor driver VM, and LM2596 buck (5 V) for logic.

The [design-review diagram](v1-circuit-design-review.pdf) shows the early plan. The final wiring differs: encoders and battery sensing were dropped, and some pins moved.
