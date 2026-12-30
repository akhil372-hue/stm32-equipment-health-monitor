# Board and Simulator References

## Target Board

STM32 NUCLEO-C031C6

- MCU: STM32C031C6
- Core: ARM Cortex-M0+
- Maximum clock: 48 MHz
- Flash: 32 KB
- RAM: 12 KB

## GPIO Pin Mapping

| Function | Pin |
|---|---|
| Onboard user LED LD4 | PA5 |
| Onboard LED Arduino header pin | D13 |
| External LED experiment | PA6 / D12 |
| Basic PWM experiment | D5 |

LD4 turns ON when PA5 is driven HIGH.

In the external LED experiment, Arduino pin D12 is controlled through PA6. The basic PWM experiment uses Arduino pin D5 with `analogWrite()`.

## Registers Used

| Register | Purpose |
|---|---|
| RCC->IOPENR | GPIO peripheral clock enable |
| GPIOA->MODER | GPIO pin mode configuration |
| GPIOA->ODR | GPIO output state |
| GPIOA->BSRR | GPIO atomic set/reset |

The GPIO register experiments use these registers directly. The basic PWM experiment uses the Arduino `analogWrite()` function and does not configure TIM1 registers directly.

## References

1. Wokwi NUCLEO-C031C6 documentation:
   https://docs.wokwi.com/parts/board-st-nucleo-c031c6

2. STM32C0 Reference Manual RM0490:
   https://www.st.com/resource/en/reference_manual/rm0490-stm32c0x1-advanced-armbased-64bit-mcus-stmicroelectronics.pdf

3. Nucleo-64 Board Manual UM2953:
   https://www.st.com/resource/en/user_manual/um2953-stm32c0-nucleo64-board-mb1717-stmicroelectronics.pdf

## Simulation Limitations

Wokwi supports GPIO simulation. RCC support is partial.

All current results are simulation results, not physical hardware validation.