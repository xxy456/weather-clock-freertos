#ifndef __KEY_H__
#define __KEY_H__ 

#include "bsp_gpio.h"

typedef struct key_desc
{
    gpio_dest_t gpio_desc;
    BitAction release;
    BitAction press;
} key_desc_t;

void key_init(const key_desc_t *key_desc);
uint8_t key_read(const key_desc_t *key_desc);
void key_wait_release(const key_desc_t *key_desc);

#endif /* __KEY_H__ */

