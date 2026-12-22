# Validation record

## Evidence boundary

This project distinguishes host checks, target compilation, and physical-board validation. A successful build does not prove that a peripheral works on hardware.

## Automated checks completed on 2026-12-23

| Check | Result |
|---|---|
| Portable arithmetic host checks | **9/9 passed** |
| STM32F411 target examples | **5/5 compiled and linked** |
| Compiler diagnostics | Built with `-Wall -Wextra -Werror`; no diagnostics remained |
| Physical-board execution | **Not run** |

Reproduce the checks with:

```sh
make host-test
make all
```

The host checks cover USART baud-register calculation, I2C standard-mode CCR calculation, PWM duty conversion, and receive-ring index wrapping. They execute only portable arithmetic; they do not emulate STM32 peripherals.

Build environment:

- Arm GNU Toolchain 12.3.1
- CMSIS Core 5.5.1
- STM32F4 CMSIS 2.6.11
- Target flags: Cortex-M4, Thumb, software floating point, GNU11, `-Os`

| Example | Flash text + data | BSS | Build status |
|---|---:|---:|---|
| GPIO / EXTI0 | 1,432 bytes | 76 bytes | Passed |
| SPI1 loopback | 1,432 bytes | 76 bytes | Passed |
| I2C1 / MPU6050 identity | 1,716 bytes | 76 bytes | Passed |
| USART2 interrupt-ring echo | 1,524 bytes | 76 bytes | Passed |
| TIM3 PWM | 1,208 bytes | 76 bytes | Passed |

These sizes are compiler- and option-specific. They demonstrate successful target builds only, not peripheral behavior on hardware.

## Hardware validation matrix

| Example | Target build | Physical-board test | Evidence |
|---|---|---|---|
| GPIO / EXTI0 | See automated build record | Not run | Pending physical test |
| SPI1 loopback | See automated build record | Not run | Pending PA6–PA7 loopback test |
| I2C1 / MPU6050 identity | See automated build record | Not run | Pending sensor test |
| USART2 interrupt-ring echo | See automated build record | Not run | Pending 3.3 V serial test |
| TIM3 PWM | See automated build record | Not run | Pending scope or logic-analyzer capture |

No physical GPIO, SPI, I2C, USART, timer, sensor, CAN, RTC, or low-power validation is claimed.

## Physical test procedure

For each example, record:

1. Exact board revision and connections.
2. Firmware hash and build command.
3. Expected behavior and observed behavior.
4. Test date and pass/fail result.
5. Serial logs, logic-analyzer captures, oscilloscope captures, or photographs without personal information.

Disconnect external modules when first testing a new image. Never power external motors or high-current loads from the Black Pill's 3.3 V rail.
