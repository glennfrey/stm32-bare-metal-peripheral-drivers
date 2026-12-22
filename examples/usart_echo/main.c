#include "board.h"
#include "usart.h"

int main(void)
{
    static const char banner[] = "STM32F411 USART2 interrupt-ring echo\r\n";

    board_led_init();
    if (usart2_init(115200u) != DRIVER_OK) {
        while (1) {
        }
    }
    (void)usart2_write_string(banner, DRIVER_DEFAULT_TIMEOUT);

    while (1) {
        uint8_t data;
        if ((usart2_available() != 0u) &&
            (usart2_read_byte(&data, 1u) == DRIVER_OK)) {
            (void)usart2_write_byte(data, DRIVER_DEFAULT_TIMEOUT);
            board_led_toggle();
        }
    }
}
