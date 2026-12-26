# GPIO Register Test Plan

**Board:** STM32 NUCLEO-C031C6  
**Simulator:** Wokwi  
**LED:** LD4 — PA5

## Acceptance Criteria

1. PA5 must be configured as a GPIO output.
2. BSRR SET must turn PA5 HIGH.
3. BSRR RESET must turn PA5 LOW.
4. ODR assignment must turn PA5 HIGH and LOW.
5. ODR bitwise SET/RESET must preserve unrelated output bits.
6. Results must be reproducible in Wokwi.

## Test Cases

| ID | Test | Expected result | Status |
|---|---|---|---|
| GPIO-01 | Configure PA5 output | PA5 configured as output | PASS |
| GPIO-02 | BSRR SET bit 5 | LD4 ON | PASS |
| GPIO-03 | BSRR RESET bit 21 | LD4 OFF | PASS |
| GPIO-04 | ODR assign bit 5 | LD4 ON | PASS |
| GPIO-05 | ODR assign zero | LD4 OFF | PASS |
| GPIO-06 | Preserve unrelated output bits | Other output bits unchanged using masked ODR operations | NOT TESTED |

## Test Environment

Wokwi simulation using NUCLEO-C031C6.

Physical hardware testing has not been performed.

## Limitations

Wokwi reports partial RCC simulation support. Results are limited to the simulated environment.