#ifndef __RING_H__
#define __RING_H__

#include "ringbuffer.h"

void myrb_init(void);
void myrb_put(const uint8_t *data, uint32_t length);
bool myrb_empty(void);
bool myrb_get(uint8_t *data);

#endif /* __RING_H__ */

