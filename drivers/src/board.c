#include "board.h"
#include "gpio.h"

void board_led_init(void)
{
    const gpio_config_t led = {
        GPIO_MODE_OUTPUT, GPIO_PUSH_PULL, GPIO_SPEED_LOW, GPIO_NO_PULL, 0u
    };
    (void)gpio_init(BOARD_LED_PORT, BOARD_LED_PIN, &led);
    board_led_off();
}

void board_led_on(void)
{
    gpio_write(BOARD_LED_PORT, BOARD_LED_PIN, 0u);
}

void board_led_off(void)
{
    gpio_write(BOARD_LED_PORT, BOARD_LED_PIN, 1u);
}

void board_led_toggle(void)
{
    gpio_toggle(BOARD_LED_PORT, BOARD_LED_PIN);
}
