#include "key.h"

void key_init(const key_desc_t *key_desc)
{
    bsp_gpio_init(&key_desc->gpio_desc);
}

uint8_t key_read(const key_desc_t *key_desc)
{
    return key_desc->press == bsp_gpio_read(&key_desc->gpio_desc);
}

void key_wait_release(const key_desc_t *key_desc)
{
    while (key_desc->release != bsp_gpio_read(&key_desc->gpio_desc));
}
    
