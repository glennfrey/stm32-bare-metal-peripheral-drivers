# STM32 Bare-Metal Peripheral Drivers

Personalized STM32F411 bare-metal driver development in Embedded C, created as course-guided practice through FastBit Embedded Brain Academy's Mastering Microcontroller material.

**Maintainer:** Glenn Frey Olamit

This is an independently written implementation for the **WeAct Black Pill V2.0 (STM32F411CEU6)**. It is not a copy or rename of the FastBit instructor repositories. See [course attribution](docs/COURSE_ATTRIBUTION.md).

## Current validation status

- **9/9 portable host checks passed** for UART BRR, I2C CCR, PWM compare, and RX-ring calculations.
- **5/5 example applications cross-compiled and linked** with `-Wall -Wextra -Werror`.
- **Physical STM32F411 and external-module validation remains pending.**
- CAN, RTC, and low-power operation were covered in the course material but are **not implemented in this repository**.

See [the validation record](docs/VALIDATION.md) for build sizes and the hardware-test matrix.

## Personal design choices

The implementation adds a consistent, reusable structure around the course exercises:

- Common status returns for invalid arguments, timeouts, and peripheral errors.
- Bounded waits in SPI, I2C, and USART operations instead of unconditional infinite loops.
- A 64-byte USART2 receive ring driven by the RXNE interrupt, including an overflow flag.
- Portable register-calculation helpers with host-side checks.
- A fixed, documented board pin map and separate example applications.
- Original startup, clock setup, linker script, and Makefile-based reproducible builds.

These are firmware design and compilation results; they are not claims of hardware verification.

## Target and clock configuration

| Item | Configuration |
|---|---|
| MCU | STM32F411CEU6, Cortex-M4, 512 KB flash, 128 KB RAM |
| Board | WeAct Black Pill V2.0 |
| Clock source | Internal HSI, 16 MHz |
| AHB / APB1 / APB2 | 16 MHz / 16 MHz / 16 MHz |
| C dialect | GNU11, freestanding |
| Build system | GNU Make |
| Verified compiler | Arm GNU Toolchain 12.3.1 |
| Verified CMSIS | CMSIS Core 5.5.1 and STM32F4 CMSIS 2.6.11 |

The build intentionally starts from HSI rather than assuming an external crystal or a previously configured PLL.

## Pin assignments

| Function | Pin | Configuration |
|---|---|---|
| Onboard LED | PC13 | Output, active low |
| EXTI example input | PA0 | Input pull-up, falling-edge EXTI0; external button to GND |
| SPI1 software chip select | PA4 | GPIO output, idle high |
| SPI1 SCK | PA5 | AF5 |
| SPI1 MISO | PA6 | AF5 |
| SPI1 MOSI | PA7 | AF5 |
| I2C1 SCL | PB8 | AF4, open-drain |
| I2C1 SDA | PB9 | AF4, open-drain |
| USART2 TX | PA2 | AF7 |
| USART2 RX | PA3 | AF7 |
| TIM3 CH1 PWM | PA6 | AF2; separate example from SPI1 MISO |

PA6 is reused by two independent examples. Do not run the SPI loopback and TIM3 PWM functions simultaneously without changing the pin map.

## Driver modules

| Module | Files | Implemented behavior |
|---|---|---|
| GPIO / EXTI | `gpio.h`, `gpio.c` | Modes, pulls, speed, output type, alternate functions, atomic BSRR writes, EXTI routing and NVIC enable |
| SPI1 | `spi.h`, `spi.c` | Mode-0 master, software CS, selectable clock divider, bounded full-duplex transfers |
| I2C1 | `i2c.h`, `i2c.c` | 100 kHz standard mode, bounded write/read, NACK/error handling, register-read helper |
| USART2 | `usart.h`, `usart.c` | Configurable baud, bounded TX, interrupt-driven RX ring, overflow reporting |
| TIM3 | `timers.h`, `timers.c` | PA6 PWM with configurable frequency and per-mille duty |
| Board support | `board.h`, `board.c` | Active-low PC13 LED helpers |

## Examples and required connections

### `gpio_interrupt`

Connect a momentary button between **PA0 and GND**. A falling edge toggles PC13. This minimal example has no software debounce.

### `spi_loopback`

Place a jumper between **PA6 (MISO) and PA7 (MOSI)**. The example transmits four known bytes and illuminates PC13 only if all looped-back bytes match. No external SPI device or chip select is required.

### `i2c_sensor`

Connect an MPU6050 module at 3.3 V logic:

```text
MPU6050 VCC -> 3.3 V (only if the exact module supports it)
MPU6050 GND -> GND
MPU6050 SCL -> PB8
MPU6050 SDA -> PB9
MPU6050 AD0 -> GND (7-bit address 0x68)
```

Use suitable external I2C pull-ups, typically 4.7 kΩ to 3.3 V, unless the module already provides them. The example reads register `0x75` and lights PC13 when the returned identity is `0x68`.

### `usart_echo`

Use a **3.3 V USB-to-UART adapter**, cross TX/RX, and connect ground:

```text
Adapter RX <- PA2
Adapter TX -> PA3
Adapter GND <-> GND
```

Open the serial port at **115200 baud, 8 data bits, no parity, 1 stop bit**. Received bytes are echoed from the interrupt-backed ring buffer. Do not connect RS-232 voltage levels directly.

### `timers_pwm`

Observe **PA6** with a logic analyzer or oscilloscope. The example requests 1 kHz PWM and cycles through 10%, 50%, and 90% duty. Do not connect a motor directly to PA6.

## Build

### Dependencies

- GNU Make
- A host C compiler for portable checks
- Arm GNU Toolchain (`arm-none-eabi-gcc`, `objcopy`, and `size`)
- CMSIS Core and STM32F4 CMSIS device headers

The Makefile can use packages installed by PlatformIO. On macOS/Linux, the default package root is `~/.platformio/packages`.

To install the external packages through an existing PlatformIO environment:

```sh
python -m platformio pkg install --global --tool platformio/toolchain-gccarmnoneeabi
python -m platformio pkg install --global --tool platformio/framework-cmsis
python -m platformio pkg install --global --tool platformio/framework-cmsis-stm32f4
```

Expose the compiler and build everything:

```sh
export PATH="$HOME/.platformio/packages/toolchain-gccarmnoneeabi/bin:$PATH"
make host-test
make all
```

For a different CMSIS installation, override the include paths:

```sh
make all \
  CMSIS_DEVICE_INCLUDE=/path/to/stm32f4/cmsis/include \
  CMSIS_CORE_INCLUDE=/path/to/cmsis/core/include
```

Build outputs are written under `build/<example>/firmware.elf` and `.bin`. They are ignored by Git; attach binaries through releases only if needed.

## Repository layout

```text
drivers/inc/          Public driver APIs
drivers/src/          Independently written implementations
examples/             Five target applications
platform/             Startup, HSI clock setup, and STM32F411 linker script
tests/                Portable host checks
docs/                 Attribution and validation evidence
Makefile              Host and ARM build entry points
```

## Next development steps

1. Flash and validate one example at a time on the Black Pill.
2. Retain logs or instrument captures in a local evidence folder and update `docs/VALIDATION.md` only with observed results.
3. Add parameter-validation and fault-injection host tests around additional portable logic.
4. Add CAN, RTC, or low-power modules only when their implementations and validation records are available.

No repository-wide open-source license is selected automatically. Choose one only after confirming that all included content can be licensed that way.
