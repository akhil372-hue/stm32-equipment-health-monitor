# STM32 GPIO Test Results

## Test Environment

- Board: STM32 NUCLEO-C031C6

- Simulator: Wokwi

- LED: LD4 (PA5)

- Physical hardware: Not tested

## GPIO-01: PA5 Output Configuration

**Expected:** PA5 configured as GPIO output.

**Actual:** PA5 output configuration used in the working BSRR experiment.

**Status:** PASS

## GPIO-02: BSRR SET

**Expected:** LD4 turns ON.

**Actual:** LD4 turned ON during the BSRR blink experiment.

**Status:** PASS

## GPIO-03: BSRR RESET

**Expected:** LD4 turns OFF.

**Actual:** LD4 turned OFF during the BSRR blink experiment.

**Status:** PASS

## GPIO-04: ODR Assignment HIGH

**Date:** 30 December 2026

**Environment:** Wokwi simulation — project `484451834423881729`, local sketch `experiments/01-odr/sketch.ino`

**Expected:** LD4 turns ON using ODR assignment.

**Actual:** At simulation time 00:02.626, LD4 was ON during the `GPIOA->ODR = (1U << 5);` phase.

**Status:** PASS — Simulation

**Evidence:** [GPIO-04 LD4 ON — Wokwi 00:02.626](evidence/odr-full-register-pa5-on.png)

![GPIO-04 evidence: LD4 ON at Wokwi 00:02.626](evidence/odr-full-register-pa5-on.png)

## GPIO-05: ODR Assignment LOW

**Date:** 30 December 2026

**Environment:** Wokwi simulation — project `484451834423881729`, local sketch `experiments/01-odr/sketch.ino`

**Expected:** LD4 turns OFF using ODR assignment.

**Actual:** At simulation time 00:01.359, LD4 was OFF during the `GPIOA->ODR = 0;` phase.

**Status:** PASS — Simulation

**Evidence:** [GPIO-05 LD4 OFF — Wokwi 00:01.359](evidence/odr-full-register-pa5-off.png)

![GPIO-05 evidence: LD4 OFF at Wokwi 00:01.359](evidence/odr-full-register-pa5-off.png)

## RCC-01: GPIOA Clock Enable

**Expected:** Investigate whether Wokwi enforces GPIOA clock enable.

**Actual:** Not independently verified.

**Status:** NOT TESTED

## Validation Limitations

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

**Evidence note:** This screenshot shows the masked ODR code and external-LED wiring, but the simulation is stopped (play button visible, no timer) and the external LED is not visibly lit. It is retained as a code/wiring reference only and is not used as active-behavior evidence. See the running-simulation re-verification screenshots below.

![GPIO-06 code and wiring reference (simulation not running)](evidence/odr-pa5-pa6-pass.png)

### Re-verification — 30 December 2026

- **Environment:** Wokwi simulation — project `484576016844558337`, local sketch `experiments/04-odr-external-led/sketch.ino`
- **Status:** PASS — Simulation

Re-ran the external-LED Wokwi project, which matches the local masked ODR sketch. LD4 (PA5) toggled OFF and ON while PA6 stayed HIGH and the external LED remained ON.

![GPIO-06 re-verification: PA5 OFF, PA6 ON](evidence/odr-masked-pa5-off-pa6-on.png)

![GPIO-06 re-verification: PA5 ON, PA6 ON](evidence/odr-masked-pa5-on-pa6-on.png)

## GPIO-07: External LED on PA6

**Date:** 30 December 2026

**Environment:** Wokwi simulation — project `484576016844558337`, local sketch `experiments/04-odr-external-led/sketch.ino`

**Expected:** External LED on PA6 remains ON while PA5 toggles.

**Actual:** At simulation time 00:23.612, LD4 (PA5) was OFF while the external LED on PA6 / D12 remained ON. At simulation time 00:24.878, LD4 (PA5) was ON while the external LED on PA6 / D12 remained ON.

**Status:** PASS — Simulation

**Evidence:** [PA5 OFF, PA6 ON](evidence/odr-masked-pa5-off-pa6-on.png) · [PA5 ON, PA6 ON](evidence/odr-masked-pa5-on-pa6-on.png)

![GPIO-07 evidence: PA5 OFF, PA6 ON](evidence/odr-masked-pa5-off-pa6-on.png)

![GPIO-07 evidence: PA5 ON, PA6 ON](evidence/odr-masked-pa5-on-pa6-on.png)

**Limitation:** Verified in Wokwi simulation only. Physical hardware validation remains pending.
