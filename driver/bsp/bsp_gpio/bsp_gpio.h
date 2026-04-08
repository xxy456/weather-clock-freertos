#ifndef __BSP_LED_H__
#define __BSP_LED_H__

#include "stm32f4xx.h"

typedef struct gpio_desc
{
    GPIO_TypeDef *port; // GPIO port
    uint32_t pin;       // GPIO pin
    GPIOMode_TypeDef mode; // GPIO mode
    GPIOOType_TypeDef otype; // GPIO output type
    GPIOPuPd_TypeDef pupd; // GPIO pull-up/pull-down
    GPIOSpeed_TypeDef speed;

    uint16_t pin_source;   
    uint8_t alternate;    
} gpio_dest_t;

void bsp_gpio_init(const gpio_dest_t *desc);
uint8_t bsp_gpio_read(const gpio_dest_t *desc);
void bsp_gpio_write(const gpio_dest_t *desc, BitAction action);
void bsp_gpio_toggle(const gpio_dest_t *desc);

#endif /* __BSP_LED_H__ */


