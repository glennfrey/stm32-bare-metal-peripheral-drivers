#include "timers.h"

static void delay_loop(void)
{
    volatile uint32_t count;
    for (count = 0u; count < 800000u; ++count) {
        __NOP();
    }
}

int main(void)
{
    if (tim3_pwm_init(1000u, 100u) != DRIVER_OK) {
        while (1) {
        }
    }

    while (1) {
        (void)tim3_pwm_set_duty(100u);
        delay_loop();
        (void)tim3_pwm_set_duty(500u);
        delay_loop();
        (void)tim3_pwm_set_duty(900u);
        delay_loop();
    }
}
