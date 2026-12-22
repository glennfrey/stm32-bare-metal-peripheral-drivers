#include "timers.h"
#include "driver_math.h"
#include "gpio.h"

#define TIM3_PWM_COUNTER_HZ 1000000u

driver_status_t tim3_pwm_init(uint32_t frequency_hz, uint32_t initial_duty_per_mille)
{
    const gpio_config_t pwm_pin = {
        GPIO_MODE_ALTERNATE, GPIO_PUSH_PULL, GPIO_SPEED_HIGH, GPIO_NO_PULL, 2u
    };
    uint32_t auto_reload;

    if ((frequency_hz == 0u) || (frequency_hz > TIM3_PWM_COUNTER_HZ) ||
        (initial_duty_per_mille > 1000u)) {
        return DRIVER_INVALID_ARGUMENT;
    }
    if (gpio_init(GPIOA, 6u, &pwm_pin) != DRIVER_OK) {
        return DRIVER_INVALID_ARGUMENT;
    }

    auto_reload = (TIM3_PWM_COUNTER_HZ / frequency_hz) - 1u;
    if (auto_reload > 0xFFFFu) {
        return DRIVER_INVALID_ARGUMENT;
    }

    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
    (void)RCC->APB1ENR;

    TIM3->CR1 = 0u;
    TIM3->PSC = (DRIVER_PCLK1_HZ / TIM3_PWM_COUNTER_HZ) - 1u;
    TIM3->ARR = auto_reload;
    TIM3->CCR1 = driver_pwm_compare(auto_reload, initial_duty_per_mille);
    TIM3->CCMR1 = (6u << TIM_CCMR1_OC1M_Pos) | TIM_CCMR1_OC1PE;
    TIM3->CCER = TIM_CCER_CC1E;
    TIM3->EGR = TIM_EGR_UG;
    TIM3->CR1 = TIM_CR1_ARPE | TIM_CR1_CEN;
    return DRIVER_OK;
}

driver_status_t tim3_pwm_set_duty(uint32_t duty_per_mille)
{
    if (duty_per_mille > 1000u) {
        return DRIVER_INVALID_ARGUMENT;
    }
    TIM3->CCR1 = driver_pwm_compare(TIM3->ARR, duty_per_mille);
    return DRIVER_OK;
}
