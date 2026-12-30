# GPIO Register Test Plan

- **Board:** STM32 NUCLEO-C031C6
- **Simulator:** Wokwi
- **LED:** LD4 — PA5
- **Validation:** Simulation only

## Acceptance Criteria

1. PA5 must be configured as a GPIO output.
2. BSRR SET must turn PA5 HIGH.
3. BSRR RESET must turn PA5 LOW.
4. ODR assignment must turn PA5 HIGH and LOW.
5. Masked ODR operations must preserve unrelated output bits.
6. Results must be reproducible in Wokwi.
7. RCC clock-enable behavior must be independently investigated.

## Experiment Mapping

- `experiments/01-odr/` — full-register ODR assignment (Wokwi project `484451834423881729`).
- `experiments/04-odr-external-led/` — masked ODR preservation with external LED on PA6 (Wokwi project `484576016844558337`).

## Test Cases

| ID | Test | Expected | Actual | Status | Evidence |
|---|---|---|---|---|---|
| GPIO-01 | Configure PA5 output | PA5 configured as output | PA5 output configuration used in BSRR experiment | PASS | BSRR experiment |
| GPIO-02 | BSRR SET bit 5 | LD4 ON | LD4 turned ON in BSRR blink experiment | PASS | BSRR experiment |
| GPIO-03 | BSRR RESET bit 21 | LD4 OFF | LD4 turned OFF in BSRR blink experiment | PASS | BSRR experiment |
| GPIO-04 | ODR assign bit 5 | LD4 ON | LD4 was ON during the `GPIOA->ODR = (1U << 5);` phase (Wokwi 00:02.626) | PASS (Simulation) | `docs/evidence/odr-full-register-pa5-on.png` |
| GPIO-05 | ODR assign zero | LD4 OFF | LD4 was OFF during the `GPIOA->ODR = 0;` phase (Wokwi 00:01.359) | PASS (Simulation) | `docs/evidence/odr-full-register-pa5-off.png` |
| GPIO-06 | Masked ODR operations | Unrelated output bits preserved | PA5 toggled while PA6 remained HIGH | PASS (Simulation) | `docs/evidence/odr-masked-pa5-off-pa6-on.png`, `docs/evidence/odr-masked-pa5-on-pa6-on.png` (code/wiring reference: `docs/evidence/odr-pa5-pa6-pass.png`) |
| GPIO-07 | External LED on PA6 | External LED remains ON while PA5 toggles | External LED stayed ON while PA5 toggled (Wokwi 00:23.612 PA5 OFF and 00:24.878 PA5 ON) | PASS (Simulation) | `docs/evidence/odr-masked-pa5-off-pa6-on.png`, `docs/evidence/odr-masked-pa5-on-pa6-on.png` |
| RCC-01 | Test without GPIOA clock enable | Determine whether Wokwi enforces clock enable | Not independently verified | NOT TESTED | Pending |

## GPIO-06 — Masked ODR Preservation

- **Date:** 27 December 2026
- **Environment:** Wokwi simulation

### Configuration
- PA5 configured as output.
- PA6 configured as output.
- PA6 initialized HIGH.
- PA5 toggled using masked ODR operations.

### Test Operations

```c
GPIOA->ODR |= (1U << 5);
GPIOA->ODR &= ~(1U << 5);
```

### Observed Behaviour
- PA5 alternated between HIGH and LOW.
- PA6 remained HIGH during PA5 toggling.
- External LED on PA6 remained ON.

**Conclusion:** Masked ODR operations on PA5 preserved the state of PA6 in simulation.

**Evidence note:** This screenshot shows the masked ODR code and external-LED wiring, but the simulation is stopped (play button visible, no timer) and the external LED is not visibly lit. It is retained as a code/wiring reference only and is not used as active-behavior evidence. See the running-simulation re-verification screenshots below.

![GPIO-06 code and wiring reference (simulation not running)](evidence/odr-pa5-pa6-pass.png)

### Re-verification — 30 December 2026

- **Environment:** Wokwi simulation
- **Wokwi project:** `https://wokwi.com/projects/484576016844558337`
- **Local sketch:** `experiments/04-odr-external-led/sketch.ino`

Re-ran the external-LED Wokwi project, which matches the local masked ODR sketch. LD4 (PA5) toggled OFF and ON while PA6 stayed HIGH and the external LED remained ON.

![GPIO-06 re-verification: PA5 OFF, PA6 ON](evidence/odr-masked-pa5-off-pa6-on.png)

![GPIO-06 re-verification: PA5 ON, PA6 ON](evidence/odr-masked-pa5-on-pa6-on.png)

## GPIO-04 and GPIO-05 — Full-Register ODR Assignment

- **Date:** 30 December 2026
- **Environment:** Wokwi simulation
- **Wokwi project:** `https://wokwi.com/projects/484451834423881729`
- **Local sketch:** `experiments/01-odr/sketch.ino`

### Test Operations

```c
GPIOA->ODR = (1U << 5);
delay(1000);
GPIOA->ODR = 0;
delay(1000);
```

### Observed Behaviour
- At simulation time 00:02.626, LD4 was ON during the `GPIOA->ODR = (1U << 5);` phase (GPIO-04).
- At simulation time 00:01.359, LD4 was OFF during the `GPIOA->ODR = 0;` phase (GPIO-05).

**Conclusion:** Full-register ODR assignment turned PA5 HIGH and LOW as expected in simulation.

![GPIO-04 LD4 ON evidence (Wokwi 00:02.626)](evidence/odr-full-register-pa5-on.png)

![GPIO-05 LD4 OFF evidence (Wokwi 00:01.359)](evidence/odr-full-register-pa5-off.png)

## GPIO-07 — External LED on PA6

- **Date:** 30 December 2026
- **Environment:** Wokwi simulation
- **Wokwi project:** `https://wokwi.com/projects/484576016844558337`
- **Local sketch:** `experiments/04-odr-external-led/sketch.ino`

### Configuration
- PA5 and PA6 configured as outputs.
- PA6 initialized HIGH to keep the external LED on.
- PA5 toggled using masked ODR operations.

### Test Operations

```c
GPIOA->ODR |= (1U << 5);
GPIOA->ODR &= ~(1U << 5);
```

### Observed Behaviour
- At simulation time 00:23.612, LD4 (PA5) was OFF while the external LED on PA6 / D12 remained ON.
- At simulation time 00:24.878, LD4 (PA5) was ON while the external LED on PA6 / D12 remained ON.

**Conclusion:** The external LED on PA6 remained ON while PA5 toggled in simulation.

![GPIO-07 evidence: PA5 OFF, PA6 ON](evidence/odr-masked-pa5-off-pa6-on.png)

![GPIO-07 evidence: PA5 ON, PA6 ON](evidence/odr-masked-pa5-on-pa6-on.png)

## Test Environment

- Board: STM32 NUCLEO-C031C6
- Simulator: Wokwi
- Validation: Simulation only
- Physical hardware: Not tested

## Limitations

- Wokwi may not fully reproduce peripheral clock behaviour.
- Simulation results do not establish physical hardware behaviour.
- Physical STM32 hardware validation has not been performed.
