# Version 2 hardware

## Parts
- Arduino Nano (ATmega328P)
- TB6612FNG dual motor driver
- 8-channel analog IR reflectance array
- CD74HC4067 16-channel analog multiplexer
- 2 x N20 600 RPM gear motors
- Battery pack at about 10.2 V, 5 V buck regulator, high-side power switch

## Power

```mermaid
flowchart LR
  B[Battery +10.2 V] --> S[Power switch]
  S --> VM[TB6612FNG VM]
  S --> R[5 V regulator]
  R --> N[Nano]
  R --> L[TB6612FNG VCC]
  R --> M[Multiplexer]
  R --> I[IR array]
```
Ground is common and never switched.

## Pins

| Module pin | Nano pin |
|---|---|
| Mux S0, S1, S2 | A0, A1, A2 |
| Mux SIG | A3 |
| Mux S3, EN | GND |
| Mux C0-C7 | IR outputs, left to right |
| STBY | D12 |
| Left motor PWMA, AIN1, AIN2 | D9, D8, D7 |
| Right motor PWMB, BIN1, BIN2 | D10, D4, D5 |
| Status LED | D13 |

## Reserved, not yet wired
TCS3200 colour sensor (S2 = D6, S3 = D11, OUT = D2, optional LED = D3). DIP switch on A4/A5 and D3 (D3 is shared with the optional colour-sensor LED).
