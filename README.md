# Competitive High-Speed Line-Following Robot

A differential-drive line follower designed, wired and programmed from scratch, taken from a first prototype (**V1**: ESP32, ESP-IDF) to a faster competition build (**V2**: Arduino Nano, 600 RPM motors).

https://github.com/user-attachments/assets/777bb6b0-b48a-4bef-a663-7740a31162ed

## From V1 to V2

| | Version 1 | Version 2 |
|---|---|---|
| Controller | ESP32 DevKit (WROOM-32) | Arduino Nano (ATmega328P) |
| Firmware | ESP-IDF (C) | Arduino (C++), 5 tabs |
| Motors | N20, 6 V, 200 RPM | N20, 600 RPM |
| Sensing | 8 analog IR channels on two ADCs | 8 analog IR channels through a CD74HC4067 multiplexer |
| Line position | Weighted average | Contiguous sensor cluster nearest the last position |
| Control | PID form (Ki = 0), filtered derivative | PD (Ki = 0), accumulating derivative filter, variable base speed |
| Calibration | Button-triggered min/max sweep | Automatic spin at every power-up |
| Junctions | Left-junction detection and classification | Passes crossings and T-junctions |

## Version 1: learning the fundamentals

https://github.com/user-attachments/assets/957353e7-e7a1-45bc-880e-2dd9f4b1e193

- Two-part 3D-printed chassis with an **adjustable sensor arm** (look-ahead distance) and adjustable mounting height
- Firmware written in **ESP-IDF**, learned for this project
- Weighted line-position estimate with closed-loop control
- Left-junction detection with a straight probe to tell an L-turn from a T or cross
- Permanent hand-soldered perfboard

> Note: junction turning and saved calibration were also worked on for V1 (see the build log), but that version of the code is not in this repository.

Details: [hardware](docs/v1-hardware.md) · [bill of materials](docs/v1-bom.md) · [firmware](firmware/v1-esp32-idf)

| | |
|---|---|
| ![Top view](media/photos/v1/01_top_view.jpg) | ![Angled view](media/photos/v1/02_angled_view.jpg) |
| ![Controller board](media/photos/v1/03_controller_board_closeup.jpg) | ![Underside](media/photos/v1/04_underside_sensor_array.jpg) |
| ![Sensor array](media/photos/v1/05_front_view_sensor_array.jpg) | ![Side view](media/photos/v1/06_side_view.jpg) |

## Version 2: built to compete

Rebuilt on the same chassis with a new controller, faster motors and a new perfboard.

https://github.com/user-attachments/assets/777bb6b0-b48a-4bef-a663-7740a31162ed

**[Download the original V2 video (MP4, 3.7 MB)](https://github.com/vaibhavchandhok2006-code/Autonomous-Line-Follower/raw/main/media/videos/v2/v2_fast_demo.mp4)**

- ADC prescaler set to 16, cutting a read from about 112 µs to about 16 µs per channel
- Parallel-line rejection by following the sensor cluster closest to the previous position
- Sharp-corner slow-down and pivot recovery when the line is lost
- Automatic in-place spin calibration with a separate threshold for each sensor
- EEPROM storage of calibration, with double-reset to recalibrate ([`lfr_eeprom`](firmware/v2-arduino-nano/lfr_eeprom))

Details: [hardware](docs/v2-hardware.md) · [firmware](docs/v2-firmware.md) · [firmware folder](firmware/v2-arduino-nano)

## Build and flash

**V1** (ESP-IDF, developed on v6.0.2):

```bash
cd firmware/v1-esp32-idf
idf.py set-target esp32
idf.py build flash monitor
```

**V2** (Arduino IDE): see [firmware/v2-arduino-nano](firmware/v2-arduino-nano).

## Repository layout

```
firmware/  v1-esp32-idf/   v2-arduino-nano/
docs/      hardware, BOM, firmware notes, debugging log
cad/       SolidWorks parts, assembly, STL
media/     photos/ and videos/, split by version
```

## Problems solved

See the [debugging log](docs/debugging.md). The day-by-day journey is in the [build log](BUILDLOG.md).

## CAD

SolidWorks parts, assembly and STL files are in [`cad/parts`](cad/parts).

## Limitations and next steps

- Maze exploration and shortest-path solving were researched but **not completed**
- V1 motor encoders were planned but not wired
- V2 junction handling was tested in a separate tab and rolled back to keep the race firmware stable
- The race sketch (`lfr_main`) has no finish-line stop and does not save calibration; EEPROM saving is in the separate `lfr_eeprom` sketch, not yet re-tested on the robot
- Planned: TCS3200 colour sensor, mode-select DIP switch, modular junction logic

## Credits

- Built by **Vaibhav Chandhok**, Mechanical Engineering, NIT Trichy, as an RMI (Robotics and Machine Intelligence) club test-rig project
- V2 control structure follows Aslam Hossain's line-follower tutorial code
- Motor, mount and wheel CAD models from GrabCAD
