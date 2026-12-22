#ifndef GPIO_H
#define GPIO_H

#include "driver_types.h"
#include "stm32f411_target.h"

typedef enum {
    GPIO_MODE_INPUT = 0,
    GPIO_MODE_OUTPUT = 1,
    GPIO_MODE_ALTERNATE = 2,
    GPIO_MODE_ANALOG = 3
} gpio_mode_t;

typedef enum {
    GPIO_PUSH_PULL = 0,
    GPIO_OPEN_DRAIN = 1
} gpio_output_type_t;

typedef enum {
    GPIO_SPEED_LOW = 0,
    GPIO_SPEED_MEDIUM = 1,
    GPIO_SPEED_HIGH = 2,
    GPIO_SPEED_VERY_HIGH = 3
} gpio_speed_t;

typedef enum {
    GPIO_NO_PULL = 0,
    GPIO_PULL_UP = 1,
    GPIO_PULL_DOWN = 2
} gpio_pull_t;

typedef struct {
    gpio_mode_t mode;
    gpio_output_type_t output_type;
    gpio_speed_t speed;
    gpio_pull_t pull;
    uint8_t alternate_function;
} gpio_config_t;

driver_status_t gpio_init(GPIO_TypeDef *port, uint8_t pin, const gpio_config_t *config);
void gpio_write(GPIO_TypeDef *port, uint8_t pin, uint8_t high);
void gpio_toggle(GPIO_TypeDef *port, uint8_t pin);
uint8_t gpio_read(const GPIO_TypeDef *port, uint8_t pin);

driver_status_t gpio_exti_init(GPIO_TypeDef *port, uint8_t pin,
                               uint8_t rising_edge, uint8_t falling_edge);
void gpio_exti_clear_pending(uint8_t pin);
uint8_t gpio_exti_is_pending(uint8_t pin);

#endif
