#include "board.h"
#include "gpio.h"

int main(void)
{
    const gpio_config_t button = {
        GPIO_MODE_INPUT, GPIO_PUSH_PULL, GPIO_SPEED_LOW, GPIO_PULL_UP, 0u
    };

    board_led_init();
    if ((gpio_init(GPIOA, 0u, &button) != DRIVER_OK) ||
        (gpio_exti_init(GPIOA, 0u, 0u, 1u) != DRIVER_OK)) {
        while (1) {
        }
    }

    while (1) {
        __WFI();
    }
}

void EXTI0_IRQHandler(void)
{
    if (gpio_exti_is_pending(0u) != 0u) {
        gpio_exti_clear_pending(0u);
        board_led_toggle();
    }
}
