\# STM32 GPIO Test Results



\## Test Environment



\- Board: STM32 NUCLEO-C031C6

\- Simulator: Wokwi

\- LED: LD4 (PA5)

\- Physical hardware: Not tested



\## GPIO-01: PA5 Output Configuration



\*\*Expected:\*\* PA5 configured as GPIO output.



\*\*Actual:\*\* PA5 output configuration used in the working BSRR experiment.



\*\*Status:\*\* PASS



\## GPIO-02: BSRR SET



\*\*Expected:\*\* LD4 turns ON.



\*\*Actual:\*\* LD4 turned ON during the BSRR blink experiment.



\*\*Status:\*\* PASS



\## GPIO-03: BSRR RESET



\*\*Expected:\*\* LD4 turns OFF.



\*\*Actual:\*\* LD4 turned OFF during the BSRR blink experiment.



\*\*Status:\*\* PASS



\## GPIO-04: ODR Assignment HIGH



\*\*Expected:\*\* LD4 turns ON using ODR assignment.



\*\*Actual:\*\* Not independently recorded.



\*\*Status:\*\* NOT TESTED



\## GPIO-05: ODR Assignment LOW



\*\*Expected:\*\* LD4 turns OFF using ODR assignment.



\*\*Actual:\*\* Not independently recorded.



\*\*Status:\*\* NOT TESTED



\## GPIO-06: Masked ODR Preservation



\*\*Expected:\*\* Changing PA5 must preserve unrelated output bits.



\*\*Actual:\*\* Test not performed.



\*\*Status:\*\* NOT TESTED



\## RCC-01: GPIOA Clock Enable



\*\*Expected:\*\* Investigate whether Wokwi enforces GPIOA clock enable.



\*\*Actual:\*\* Not independently verified.



\*\*Status:\*\* NOT TESTED



\## Validation Limitations



All recorded PASS results are simulation-based.



Physical STM32 hardware validation remains pending.


## GPIO-06 — Masked ODR Preservation Test

- **Date:** 27 December 2026
- **Board:** STM32 NUCLEO-C031C6
- **Environment:** Wokwi simulation
- **Status:** PASS — Simulation

### Configuration
- PA5 configured as output.
- PA6 configured as output.
- PA6 initialized HIGH.
- PA5 toggled using masked ODR read-modify-write operations.

### Test Operations
- `GPIOA->ODR |= (1U << 5);`
- `GPIOA->ODR &= ~(1U << 5);`

### Observed Behaviour
- PA5 alternated between HIGH and LOW.
- PA6 remained HIGH during PA5 toggling.
- External LED on PA6 remained ON.

### Conclusion
The simulation demonstrated that masked ODR operations on PA5 preserve the state of PA6.

**Limitation:** Verified in Wokwi simulation only. Physical hardware validation remains pending.