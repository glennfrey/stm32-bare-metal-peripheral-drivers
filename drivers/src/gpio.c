#include "gpio.h"

static driver_status_t gpio_enable_clock(const GPIO_TypeDef *port)
{
    if (port == GPIOA) {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    } else if (port == GPIOB) {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
    } else if (port == GPIOC) {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    } else if (port == GPIOD) {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
    } else if (port == GPIOE) {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOEEN;
    } else if (port == GPIOH) {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOHEN;
    } else {
        return DRIVER_INVALID_ARGUMENT;
    }
    (void)RCC->AHB1ENR;
    return DRIVER_OK;
}

static driver_status_t gpio_port_index(const GPIO_TypeDef *port, uint32_t *index)
{
    if (port == GPIOA) {
        *index = 0u;
    } else if (port == GPIOB) {
        *index = 1u;
    } else if (port == GPIOC) {
        *index = 2u;
    } else if (port == GPIOD) {
        *index = 3u;
    } else if (port == GPIOE) {
        *index = 4u;
    } else if (port == GPIOH) {
        *index = 7u;
    } else {
        return DRIVER_INVALID_ARGUMENT;
    }
    return DRIVER_OK;
}

driver_status_t gpio_init(GPIO_TypeDef *port, uint8_t pin, const gpio_config_t *config)
{
    uint32_t shift;
    uint32_t af_shift;

    if ((port == NULL) || (config == NULL) || (pin >= 16u) ||
        (config->mode > GPIO_MODE_ANALOG) ||
        (config->alternate_function > 15u)) {
        return DRIVER_INVALID_ARGUMENT;
    }
    if (gpio_enable_clock(port) != DRIVER_OK) {
        return DRIVER_INVALID_ARGUMENT;
    }

    shift = (uint32_t)pin * 2u;
    port->MODER = (port->MODER & ~(0x3u << shift)) |
                  ((uint32_t)config->mode << shift);
    port->OSPEEDR = (port->OSPEEDR & ~(0x3u << shift)) |
                    ((uint32_t)config->speed << shift);
    port->PUPDR = (port->PUPDR & ~(0x3u << shift)) |
                  ((uint32_t)config->pull << shift);

    if ((uint32_t)config->output_type != 0u) {
        port->OTYPER |= (1u << pin);
    } else {
        port->OTYPER &= ~(1u << pin);
    }

    af_shift = (uint32_t)(pin & 0x7u) * 4u;
    port->AFR[pin >> 3] = (port->AFR[pin >> 3] & ~(0xFu << af_shift)) |
                          ((uint32_t)config->alternate_function << af_shift);
    return DRIVER_OK;
}

void gpio_write(GPIO_TypeDef *port, uint8_t pin, uint8_t high)
{
    if ((port == NULL) || (pin >= 16u)) {
        return;
    }
    port->BSRR = (high != 0u) ? (1u << pin) : (1u << (pin + 16u));
}

void gpio_toggle(GPIO_TypeDef *port, uint8_t pin)
{
    if ((port == NULL) || (pin >= 16u)) {
        return;
    }
    port->ODR ^= (1u << pin);
}

uint8_t gpio_read(const GPIO_TypeDef *port, uint8_t pin)
{
    if ((port == NULL) || (pin >= 16u)) {
        return 0u;
    }
    return ((port->IDR & (1u << pin)) != 0u) ? 1u : 0u;
}

driver_status_t gpio_exti_init(GPIO_TypeDef *port, uint8_t pin,
                               uint8_t rising_edge, uint8_t falling_edge)
{
    uint32_t port_index;
    uint32_t register_index = pin / 4u;
    uint32_t shift = (uint32_t)(pin % 4u) * 4u;
    IRQn_Type irq;

    if ((pin >= 16u) || ((rising_edge == 0u) && (falling_edge == 0u)) ||
        (gpio_port_index(port, &port_index) != DRIVER_OK)) {
        return DRIVER_INVALID_ARGUMENT;
    }

    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
    (void)RCC->APB2ENR;

    SYSCFG->EXTICR[register_index] =
        (SYSCFG->EXTICR[register_index] & ~(0xFu << shift)) |
        (port_index << shift);

    EXTI->IMR |= (1u << pin);
    if (rising_edge != 0u) {
        EXTI->RTSR |= (1u << pin);
    } else {
        EXTI->RTSR &= ~(1u << pin);
    }
    if (falling_edge != 0u) {
        EXTI->FTSR |= (1u << pin);
    } else {
        EXTI->FTSR &= ~(1u << pin);
    }
    EXTI->PR = (1u << pin);

    if (pin == 0u) {
        irq = EXTI0_IRQn;
    } else if (pin == 1u) {
        irq = EXTI1_IRQn;
    } else if (pin == 2u) {
        irq = EXTI2_IRQn;
    } else if (pin == 3u) {
        irq = EXTI3_IRQn;
    } else if (pin == 4u) {
        irq = EXTI4_IRQn;
    } else if (pin <= 9u) {
        irq = EXTI9_5_IRQn;
    } else {
        irq = EXTI15_10_IRQn;
    }
    NVIC_EnableIRQ(irq);
    return DRIVER_OK;
}

void gpio_exti_clear_pending(uint8_t pin)
{
    if (pin < 16u) {
        EXTI->PR = (1u << pin);
    }
}

uint8_t gpio_exti_is_pending(uint8_t pin)
{
    if (pin >= 16u) {
        return 0u;
    }
    return ((EXTI->PR & (1u << pin)) != 0u) ? 1u : 0u;
}
