#include "driver_math.h"

uint32_t driver_uart_brr(uint32_t peripheral_clock_hz, uint32_t baud_rate)
{
    if ((peripheral_clock_hz == 0u) || (baud_rate == 0u)) {
        return 0u;
    }
    return (peripheral_clock_hz + (baud_rate / 2u)) / baud_rate;
}

uint32_t driver_i2c_standard_ccr(uint32_t peripheral_clock_hz, uint32_t bus_rate_hz)
{
    if ((peripheral_clock_hz == 0u) || (bus_rate_hz == 0u)) {
        return 0u;
    }
    return peripheral_clock_hz / (2u * bus_rate_hz);
}

uint32_t driver_pwm_compare(uint32_t auto_reload, uint32_t duty_per_mille)
{
    if (duty_per_mille > 1000u) {
        return 0u;
    }
    return ((auto_reload + 1u) * duty_per_mille) / 1000u;
}

uint32_t driver_ring_next(uint32_t index, uint32_t size)
{
    if (size == 0u) {
        return 0u;
    }
    return (index + 1u) % size;
}
