#ifndef __LED_H__
#define __LED_H__ 

#include "bsp_gpio.h"

typedef struct led_desc
{
    gpio_dest_t gpio_desc; 
    BitAction off_led;
    BitAction on_led;
} led_desc_t;

void led_init(const led_desc_t *led);
void led_on(const led_desc_t *led);
void led_off(const led_desc_t *led);
void led_toggle(const led_desc_t *led);

#endif /* __LED_H__ */
