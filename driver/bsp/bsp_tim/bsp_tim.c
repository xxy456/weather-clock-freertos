#include <string.h>
#include "bsp_tim.h"

void bsp_tim_init(const timer_desc_t *timer_desc)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_TimeBaseStructInit(&TIM_TimeBaseStructure);
    TIM_TimeBaseStructure.TIM_Prescaler = timer_desc->prescaler;
    TIM_TimeBaseStructure.TIM_Period = timer_desc->period;
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(timer_desc->timx, &TIM_TimeBaseStructure);
    TIM_ITConfig(timer_desc->timx, TIM_IT_Update, ENABLE);
    TIM_Cmd(timer_desc->timx, ENABLE);

    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = timer_desc->irq_hdl;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = timer_desc->irq_priority;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = timer_desc->irq_sub_priority;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

uint32_t tim_get_count(const timer_desc_t *timer_desc)
{ 
    return TIM_GetCounter(timer_desc->timx);
}

