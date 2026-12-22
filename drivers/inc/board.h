#ifndef BOARD_H
#define BOARD_H

#include "driver_types.h"
#include "stm32f411_target.h"

#define BOARD_LED_PORT GPIOC
#define BOARD_LED_PIN  13u

/* PC13 is the active-low LED on the WeAct Black Pill. */
#define BOARD_LED_ACTIVE_LOW 1

void board_led_init(void);
void board_led_on(void);
void board_led_off(void);
void board_led_toggle(void);

#endif
