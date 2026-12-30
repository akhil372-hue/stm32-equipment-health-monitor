# STM32 PWM LED Brightness Control

## Objective
To generate a PWM signal using the STM32 Nucleo-C031C6 and control LED brightness.

## Components
- STM32 Nucleo-C031C6
- Red LED
- 220Ω resistor
- Wokwi simulator

## Pin Connections
- STM32 D5 → 220Ω resistor → LED Anode (+)
- LED Cathode (-) → GND

## Code

```cpp
const int pwm_pin = D5;

void setup() {
  pinMode(pwm_pin, OUTPUT);
  analogWrite(pwm_pin, 128);
}

void loop() {
}
```

## PWM Duty Cycle

Duty Cycle = (ON Time / Total Period) × 100

| analogWrite() Value | Approx. Duty Cycle |
|---:|---:|
| 64 | 25% |
| 128 | 50% |
| 192 | 75% |

## Key Learnings
- Configured GPIO D5 as OUTPUT.
- Used analogWrite() to generate PWM.
- Understood PWM duty cycle.
- Observed LED brightness changes at different PWM values.
- Learned how PWM controls the average output power.

## Test Evidence
Screenshots of the 25%, 50%, and 75% PWM tests are available in the `evidence/` folder.

## Simulation
[Open Wokwi Simulation](https://wokwi.com/projects/484668930796591105)

## Testing Status
Simulation-tested using Wokwi. No physical hardware testing performed.