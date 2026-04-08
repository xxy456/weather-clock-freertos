#include "led.h"

void led_init(const led_desc_t *led)
{
    bsp_gpio_init(&led->gpio_desc);
    led_off(led);
}

void led_on(const led_desc_t *led)
{
    bsp_gpio_write(&led->gpio_desc, led->on_led);
}

void led_off(const led_desc_t *led)
{
    bsp_gpio_write(&led->gpio_desc, led->off_led);
}

void led_toggle(const led_desc_t *led)
{
    bsp_gpio_toggle(&led->gpio_desc);
}

