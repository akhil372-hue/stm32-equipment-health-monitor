# STM32 Equipment Health Monitor

A simulation-first embedded systems project using the STM32 NUCLEO-C031C6.

## Project Overview
The goal is to monitor simulated equipment sensor readings, detect abnormal conditions, and display appropriate warnings.

## Target Board
- STM32 NUCLEO-C031C6
- MCU: STM32C031C6
- Simulator: Wokwi

## Current Implementation
- GPIO output configuration using registers
- LED control using ODR
- LED control using BSRR
- Onboard LED: LD4 (PA5)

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
Current work has been tested in Wokwi simulation only. Physical hardware validation has not been performed.

## Future Development
Additional equipment-monitoring functionality will be developed in later project stages.