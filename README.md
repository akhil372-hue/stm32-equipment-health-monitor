# STM32 Equipment Health Monitor

A simulation-first embedded systems project using the STM32 NUCLEO-C031C6.

## Project Overview

The goal is to monitor simulated equipment sensor readings, detect abnormal conditions, and display appropriate warnings.

## Target Board

- Board: STM32 NUCLEO-C031C6
- MCU: STM32C031C6
- Simulator: Wokwi

## Current Implementation

- GPIO output configuration using STM32 registers
- LED control using full-register and masked Output Data Register (ODR) operations
- LED control using the Bit Set/Reset Register (BSRR)
- Basic LED brightness control using Arduino `analogWrite()`
- External LED experiment using PA6 / D12
- Onboard LED: LD4 (PA5)

## Experiments

### 1. Output Data Register (ODR) — Full-Register Assignment

**Folder:** `experiments/01-odr/`

This experiment uses full-register writes to the Output Data Register (ODR) to control the onboard LD4 LED on PA5:

- PA5 is configured as a GPIO output.
- `GPIOA->ODR = (1U << 5);` writes the whole ODR register, driving PA5 HIGH and turning LD4 ON.
- `GPIOA->ODR = 0;` writes the whole ODR register again, driving PA5 LOW and turning LD4 OFF.
- A full-register write replaces every bit in ODR, which can change unrelated output pins. Masked read-modify-write operations are used in experiment 4 to preserve PA6.

**Wokwi:** [Open the existing ODR Wokwi project](https://wokwi.com/projects/484451834423881729)

The local `experiments/01-odr/sketch.ino` matches the linked Wokwi project, so the full-register ODR experiment is reproducible in simulation.

**Evidence:** [GPIO-04 LD4 ON — Wokwi 00:02.626](docs/evidence/odr-full-register-pa5-on.png) · [GPIO-05 LD4 OFF — Wokwi 00:01.359](docs/evidence/odr-full-register-pa5-off.png)

![GPIO-04 LD4 ON evidence at Wokwi 00:02.626](docs/evidence/odr-full-register-pa5-on.png)

![GPIO-05 LD4 OFF evidence at Wokwi 00:01.359](docs/evidence/odr-full-register-pa5-off.png)

### 2. Bit Set/Reset Register (BSRR)

**Folder:** `experiments/02-bsrr/`

This experiment demonstrates atomic pin control using the Bit Set/Reset Register (BSRR):

- Setting bit 5 (`1U << 5`) drives PA5 HIGH and turns LD4 on.
- Setting bit 21 (`1U << 21`) resets PA5 LOW and turns LD4 off.
- BSRR changes only the selected pin, so other output pins are not affected.

**Wokwi:** [Open BSRR Wokwi Simulation](https://wokwi.com/projects/484452148789102593)

### 3. Basic PWM LED Brightness Control

**Folder:** `experiments/03-pwm/`

**Documentation:** [PWM experiment README](experiments/03-pwm/README.md)

This experiment uses the Arduino `analogWrite()` function on pin D5 to control LED brightness:

- The saved sketch uses `analogWrite(pwm_pin, 64)`, which is approximately 25% duty cycle.
- Changing the value to 128, 192, or 255 gives approximately 50%, 75%, or 100% duty cycle.
- Higher duty cycle keeps the LED on for a larger fraction of each period, so it appears brighter.

This is basic PWM through the Arduino framework, not register-level TIM1 PWM configuration. The experiment does not directly configure TIM1 registers.

**Wokwi:** [Open PWM Wokwi Simulation](https://wokwi.com/projects/484668930796591105)

**Evidence:** [25%](experiments/03-pwm/evidence/pwm-25-percent.png) · [50%](experiments/03-pwm/evidence/pwm-50-percent.png) · [75%](experiments/03-pwm/evidence/pwm-75-percent.png) · [100%](experiments/03-pwm/evidence/pwm-100-percent.png)

### 4. External LED with ODR (PA6 / D12) — Masked ODR Preservation

**Folder:** `experiments/04-odr-external-led/`

This experiment adds an external LED on Arduino pin D12, which is controlled through PA6, and verifies masked ODR preservation:

- PA6 is configured as an output and set HIGH to keep the external LED on.
- PA5 is toggled using masked ODR operations (`|=` and `&= ~`) to blink the onboard LD4 LED.
- PA6 keeps its previous state while PA5 toggles, so the external LED remains ON.

**Wokwi:** [Open External LED ODR Wokwi Simulation](https://wokwi.com/projects/484576016844558337)

The local `experiments/04-odr-external-led/sketch.ino` and diagram match the linked Wokwi project.

**Test status:** GPIO-06 and GPIO-07 are PASS (simulation) with evidence below.

**Evidence (running simulation):** [PA5 OFF, PA6 ON](docs/evidence/odr-masked-pa5-off-pa6-on.png) · [PA5 ON, PA6 ON](docs/evidence/odr-masked-pa5-on-pa6-on.png)

**Code/wiring reference:** [GPIO-06 code and wiring screenshot](docs/evidence/odr-pa5-pa6-pass.png) — shows the masked ODR code and external-LED wiring. The simulation is not running in this capture, so it is retained as a code/wiring reference only and is not used as active-behavior evidence.

![GPIO-06 code and wiring reference (simulation not running)](docs/evidence/odr-pa5-pa6-pass.png)

![GPIO-06/GPIO-07 running simulation: PA5 OFF, PA6 ON](docs/evidence/odr-masked-pa5-off-pa6-on.png)

![GPIO-06/GPIO-07 running simulation: PA5 ON, PA6 ON](docs/evidence/odr-masked-pa5-on-pa6-on.png)

## Test Results

GPIO test documentation is in:

- [GPIO Test Plan](docs/gpio-test-plan.md)
- [Test Results](docs/test-results.md)

Current recorded status:

- GPIO-01, GPIO-02, GPIO-03: PASS (simulation)
- GPIO-04, GPIO-05: PASS (simulation) with evidence above
- GPIO-06, GPIO-07: PASS (simulation) with evidence above
- RCC-01: NOT TESTED / pending
- Basic PWM: simulation screenshots exist for 25%, 50%, 75%, and 100%; formal test entries are not yet recorded in the GPIO test documents

## Documentation

- [Project Brief](docs/project-brief.md)
- [Board Reference](docs/board-reference.md)
- [GPIO Test Plan](docs/gpio-test-plan.md)
- [Test Results](docs/test-results.md)
- [PWM Experiment README](experiments/03-pwm/README.md)

## Development Status

Current implementation has been tested in Wokwi simulation only.

Physical hardware validation has not been performed.

## Future Development

- Equipment sensor monitoring
- Abnormal-condition detection
- Fault indication and warning logic
- Automated testing and validation
