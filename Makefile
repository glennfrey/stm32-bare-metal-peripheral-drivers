PROJECT := stm32f411-bare-metal-drivers
BUILD_DIR := build
EXAMPLES := gpio_interrupt spi_loopback i2c_sensor usart_echo timers_pwm

HOST_CC ?= cc
CC := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
SIZE := arm-none-eabi-size

PIO_PACKAGES ?= $(HOME)/.platformio/packages
CMSIS_DEVICE_INCLUDE ?= $(PIO_PACKAGES)/framework-cmsis-stm32f4/Include
CMSIS_CORE_INCLUDE ?= $(PIO_PACKAGES)/framework-cmsis/CMSIS/Core/Include

COMMON_SRCS := $(wildcard drivers/src/*.c) platform/startup.c platform/system.c
HEADERS := $(wildcard drivers/inc/*.h)

CPPFLAGS := -DSTM32F411xE -Idrivers/inc -I$(CMSIS_DEVICE_INCLUDE) -I$(CMSIS_CORE_INCLUDE)
CFLAGS := -mcpu=cortex-m4 -mthumb -mfloat-abi=soft -std=gnu11 -Os -g3 \
          -ffreestanding -fno-builtin -fno-common -ffunction-sections -fdata-sections \
          -fno-unwind-tables -fno-asynchronous-unwind-tables \
          -Wall -Wextra -Werror -Wshadow -Wundef
LDFLAGS := -mcpu=cortex-m4 -mthumb -mfloat-abi=soft -nostdlib \
           -Tplatform/stm32f411ceux.ld -Wl,--gc-sections

.PHONY: all host-test clean list check-arm $(EXAMPLES)

all: check-arm $(EXAMPLES)

list:
	@printf '%s\n' $(EXAMPLES)

host-test: $(BUILD_DIR)/host/test_driver_math
	./$(BUILD_DIR)/host/test_driver_math

$(BUILD_DIR)/host/test_driver_math: tests/test_driver_math.c drivers/src/driver_math.c drivers/inc/driver_math.h
	@mkdir -p $(@D)
	$(HOST_CC) -std=c11 -O2 -Wall -Wextra -Werror -Idrivers/inc \
		tests/test_driver_math.c drivers/src/driver_math.c -o $@

check-arm:
	@command -v $(CC) >/dev/null || { echo "Missing $(CC). Install Arm GNU Toolchain or expose PlatformIO's toolchain on PATH." >&2; exit 1; }
	@test -f "$(CMSIS_DEVICE_INCLUDE)/stm32f4xx.h" || { echo "Missing STM32F4 CMSIS device headers. Set CMSIS_DEVICE_INCLUDE." >&2; exit 1; }
	@test -f "$(CMSIS_CORE_INCLUDE)/core_cm4.h" || { echo "Missing CMSIS Core headers. Set CMSIS_CORE_INCLUDE." >&2; exit 1; }

$(EXAMPLES): %: $(BUILD_DIR)/%/firmware.bin
	@$(SIZE) $(BUILD_DIR)/$*/firmware.elf

$(foreach example,$(EXAMPLES),$(eval $(BUILD_DIR)/$(example)/firmware.elf: $(COMMON_SRCS) $(HEADERS) examples/$(example)/main.c platform/stm32f411ceux.ld))

define BUILD_EXAMPLE
$(BUILD_DIR)/$(1)/firmware.elf:
	@mkdir -p $$(@D)
	$$(CC) $$(CPPFLAGS) $$(CFLAGS) $$(COMMON_SRCS) examples/$(1)/main.c \
		$$(LDFLAGS) -Wl,-Map=$$(@:.elf=.map) -o $$@ -lgcc

$(BUILD_DIR)/$(1)/firmware.bin: $(BUILD_DIR)/$(1)/firmware.elf
	$$(OBJCOPY) -O binary $$< $$@
endef

$(foreach example,$(EXAMPLES),$(eval $(call BUILD_EXAMPLE,$(example))))

clean:
	rm -rf $(BUILD_DIR)
