# STM32 PWM LED Brightness Control

## Objective

To generate a basic PWM signal using the STM32 NUCLEO-C031C6 and control LED brightness in Wokwi.

## Components

- STM32 NUCLEO-C031C6
- Red LED
- 220 Ω resistor
- Wokwi simulator

## Pin Connections

- STM32 D5 → 220 Ω resistor → LED Anode (+)
- LED Cathode (-) → GND

## Code

The saved sketch uses `analogWrite(pwm_pin, 64)`, which produces approximately 25% duty cycle.

```cpp
const int pwm_pin = D5;

void setup() {
  pinMode(pwm_pin, OUTPUT);
  analogWrite(pwm_pin, 64);
}

void loop() {
}
```

To reproduce the other brightness levels, change the `analogWrite()` value and run the simulation again.

## PWM Duty Cycle

Duty Cycle = (ON Time / Total Period) × 100

| `analogWrite()` Value | Approx. Duty Cycle |
|---:|---:|
| 64 | 25% |
| 128 | 50% |
| 192 | 75% |
| 255 | 100% |

## Implementation Note

This experiment uses basic PWM through the Arduino `analogWrite()` function. It does not configure TIM1 registers directly, so it is not a register-level TIM1 PWM experiment.

## Key Learnings

- Configured GPIO D5 as an output.
- Used `analogWrite()` to generate a basic PWM signal.
- Understood PWM duty cycle.
- Observed LED brightness changes at different PWM values.
- Learned how PWM controls average output power.

## Test Evidence

Screenshots of all four PWM tests are available in the `evidence/` folder:

- [25% duty cycle — `analogWrite(pwm_pin, 64)`](evidence/pwm-25-percent.png)
- [50% duty cycle — `analogWrite(pwm_pin, 128)`](evidence/pwm-50-percent.png)
- [75% duty cycle — `analogWrite(pwm_pin, 192)`](evidence/pwm-75-percent.png)
- [100% duty cycle — `analogWrite(pwm_pin, 255)`](evidence/pwm-100-percent.png)

## Simulation

[Open Wokwi Simulation](https://wokwi.com/projects/484668930796591105)

## Testing Status

Simulation-tested using Wokwi. No physical hardware testing has been performed.
