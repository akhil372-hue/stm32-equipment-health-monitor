# GPIO Register Test Plan

**Board:** STM32 NUCLEO-C031C6  

**Simulator:** Wokwi  

**LED:** LD4 — PA5

## Acceptance Criteria

1. PA5 must be configured as a GPIO output.

2. BSRR SET must turn PA5 HIGH.

3. BSRR RESET must turn PA5 LOW.

4. ODR assignment must turn PA5 HIGH and LOW.

5. Masked ODR operations must preserve unrelated output bits.

6. Results must be reproducible in Wokwi.

7. RCC clock-enable behavior must be independently investigated.

## Test Cases

| ID | Test | Expected result | Status |

|---|---|---|---|

| GPIO-01 | Configure PA5 output | PA5 configured as output | PASS |

| GPIO-02 | BSRR SET bit 5 | LD4 ON | PASS |

| GPIO-03 | BSRR RESET bit 21 | LD4 OFF | PASS |

| GPIO-04 | ODR assign bit 5 | LD4 ON | NOT TESTED |

| GPIO-05 | ODR assign zero | LD4 OFF | NOT TESTED |

| GPIO-06 | Masked ODR operations | Unrelated output bits preserved | PASS (Simulation) |

| RCC-01 | Test without GPIOA clock enable | Determine whether simulation enforces clock enable | NOT TESTED |

## Test Environment

- Board: STM32 NUCLEO-C031C6

- Simulator: Wokwi

- Validation: Simulation only

## Limitations

Wokwi may not fully reproduce peripheral clock behavior.

Simulation results do not establish physical hardware behavior.

Physical hardware testing has not been performed.
