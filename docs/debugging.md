# Debugging log

| Version | Problem | Cause | Fix |
|---|---|---|---|
| V1 | Power supply browned out when the IR array was connected | Faulty (shorted) sensor board | Developed on a borrowed array until it was replaced |
| V1 | Line position about 3x weaker than expected | Raw readings carried a white-surface offset | Per-sensor min/max calibration |
| V1 | Readings jumped on track folds | Sensor mounted 1-2 mm high | Flattened the track, raised to 5-6 mm |
| V1 | Robot turned the wrong way at junctions | Motor wiring polarity was reversed | Corrected the direction in software |
| V2 | -7 V across VM and GND with power off; driver heating | Switch was on the ground line, causing back-feeding | Moved the switch to the positive line |
| V2 | One wheel dragged at low PWM | Under investigation: mechanical friction suspected | Inspection checklist; no confirmed fix yet |
