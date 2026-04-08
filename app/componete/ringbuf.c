#include "ringbuf.h"

#define BUFFER_SIZE 128
static rb_t myrb;
static uint8_t myrb_buffer[BUFFER_SIZE];

void myrb_init()
{
    myrb = rb_new(myrb_buffer, BUFFER_SIZE);
}

void myrb_put(const uint8_t *data, uint32_t length)
{
    rb_puts(myrb, data, length);
}

bool myrb_empty(void)
{
    return rb_empty(myrb);
}

bool myrb_get(uint8_t *data)
{
    return rb_get(myrb, data);
}



