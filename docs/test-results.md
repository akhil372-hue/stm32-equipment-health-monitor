# STM32 Equipment Health Monitor
## GPIO Baseline Test

### Board
NUCLEO-C031C6

### Simulator
Wokwi

### Test 1: PA5 GPIO Output

- GPIOA clock enabled.
- PA5 configured as output.
- BSRR SET used to turn LED ON.
- BSRR RESET used to turn LED OFF.

### Expected Result
LD4 should blink continuously.

### Actual Result
LD4 blinked continuously.

### Status
PASS

### Validation Type
Simulation-tested. Not yet tested on physical hardware.