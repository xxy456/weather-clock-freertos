#ifndef __BSP_TIM_H__
#define __BSP_TIM_H__

#include <stdint.h>
#include "stm32f4xx.h"

typedef struct timer_desc
{
    TIM_TypeDef *timx;
    uint32_t period;
    uint16_t prescaler;

    uint8_t irq_hdl;
    uint8_t irq_priority;
    uint8_t irq_sub_priority;

} timer_desc_t;

void bsp_tim_init(const timer_desc_t *timer_desc);
uint32_t tim_get_count(const timer_desc_t *timer_desc);

#endif /* __BSP_TIM_H__ */
