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
- LED control using Output Data Register (ODR)
- LED control using Bit Set/Reset Register (BSRR)
- Onboard LED: LD4 (PA5)

## GPIO Register Experiments

### 1. Output Data Register (ODR)

Demonstrates direct GPIO output control using ODR.

- Sets PA5 HIGH using a bit mask.
- Clears the ODR register.
- Demonstrates how full-register assignment can affect unrelated output pins.

**Files:** `experiments/odr/`

[Open ODR Wokwi Simulation](https://wokwi.com/projects/484451834423881729)

### 2. Bit Set/Reset Register (BSRR)

Demonstrates individual GPIO pin control using atomic set/reset operations.

- Sets PA5 using bit 5.
- Resets PA5 using bit 21.
- Preserves unrelated output pin states.

**Files:** `experiments/bsrr/`

[Open BSRR Wokwi Simulation](https://wokwi.com/projects/484452148789102593)

## Test Results

GPIO tests are documented in:

- `docs/gpio-test-plan.md`
- `docs/test-results.md`

## Documentation

- [Project Brief](docs/project-brief.md)
- [Board Reference](docs/board-reference.md)
- [GPIO Test Plan](docs/gpio-test-plan.md)
- [Test Results](docs/test-results.md)

## Development Status

Current implementation has been tested in Wokwi simulation only.

Physical hardware validation has not been performed.

## Future Development

- Equipment sensor monitoring
- Abnormal-condition detection
- Fault indication and warning logic
- Automated testing and validation