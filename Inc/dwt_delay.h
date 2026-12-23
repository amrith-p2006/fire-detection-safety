#ifndef DWT_DELAY_H
#define DWT_DELAY_H

#include "main.h"

extern TIM_HandleTypeDef htim2;

static inline uint16_t timer_now_us(void)
{
    return (uint16_t)__HAL_TIM_GET_COUNTER(&htim2);
}

static inline void delay_us(uint16_t us)
{
    uint16_t start = timer_now_us();
    while ((uint16_t)(timer_now_us() - start) < us);
}

#endif /* DWT_DELAY_H */
