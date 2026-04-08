#include "bsp_gpio.h"

void bsp_gpio_init(const gpio_dest_t *desc)
{\
    if(desc->mode == GPIO_Mode_AF)
    {
        GPIO_PinAFConfig(desc->port, desc->pin_source, desc->alternate);
    }
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_StructInit(&GPIO_InitStruct);            
    GPIO_InitStruct.GPIO_Pin = desc->pin;         
    GPIO_InitStruct.GPIO_Mode = desc->mode;    
    GPIO_InitStruct.GPIO_OType = desc->otype;   
    GPIO_InitStruct.GPIO_PuPd = desc->pupd; 
    GPIO_InitStruct.GPIO_Speed = desc->speed; 
    GPIO_Init(desc->port, &GPIO_InitStruct);
    
}

uint8_t bsp_gpio_read(const gpio_dest_t *desc)
{
    return GPIO_ReadInputDataBit(desc->port, desc->pin);
}

void bsp_gpio_write(const gpio_dest_t *desc, BitAction action)
{
    GPIO_WriteBit(desc->port, desc->pin, action);
}

void bsp_gpio_toggle(const gpio_dest_t *desc)
{
    GPIO_ToggleBits(desc->port, desc->pin);
}
