# V2 firmware (Arduino Nano)

| Sketch | What it is |
|---|---|
| `lfr_main` | The last working race code. Calibrates at every power-up |
| `lfr_eeprom` | Same control code plus EEPROM calibration and double-reset recalibration. Restored from the build notes, **not yet re-tested on the robot** |

Open `lfr_main/lfr_main.ino` in the Arduino IDE, select **Arduino Nano** and upload.
See [how it works](../../docs/v2-firmware.md).
