#include <stdint.h>
#include <stdio.h>
#include "driver_math.h"

static unsigned int checks_passed;
static unsigned int checks_failed;

#define CHECK_EQ(name, actual, expected) do { \
    const uint32_t actual_value = (uint32_t)(actual); \
    const uint32_t expected_value = (uint32_t)(expected); \
    if (actual_value == expected_value) { \
        ++checks_passed; \
        printf("PASS: %s\n", name); \
    } else { \
        ++checks_failed; \
        printf("FAIL: %s (got %u, expected %u)\n", name, \
               actual_value, expected_value); \
    } \
} while (0)

int main(void)
{
    CHECK_EQ("USART2 BRR at 16 MHz / 115200", driver_uart_brr(16000000u, 115200u), 139u);
    CHECK_EQ("UART rejects zero baud", driver_uart_brr(16000000u, 0u), 0u);
    CHECK_EQ("I2C standard-mode CCR at 16 MHz / 100 kHz",
             driver_i2c_standard_ccr(16000000u, 100000u), 80u);
    CHECK_EQ("I2C rejects zero clock", driver_i2c_standard_ccr(0u, 100000u), 0u);
    CHECK_EQ("PWM 50 percent", driver_pwm_compare(999u, 500u), 500u);
    CHECK_EQ("PWM 100 percent", driver_pwm_compare(999u, 1000u), 1000u);
    CHECK_EQ("PWM rejects invalid duty", driver_pwm_compare(999u, 1001u), 0u);
    CHECK_EQ("RX ring wraps at 64 entries", driver_ring_next(63u, 64u), 0u);
    CHECK_EQ("RX ring rejects zero size", driver_ring_next(0u, 0u), 0u);

    if (checks_failed != 0u) {
        printf("%u checks passed; %u failed\n", checks_passed, checks_failed);
        return 1;
    }
    printf("%u host checks passed\n", checks_passed);
    return 0;
}
