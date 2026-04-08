#ifndef __BOARD_CFG_H__
#define __BOARD_CFG_H__


#include "console.h"
#include "tim_delay.h"
#include "led.h"
#include "key.h"
#include "bsp_iic.h"

extern const led_desc_t led_1;

extern const key_desc_t key3;

extern const usart_desc_t usartx_1;

extern const usart_desc_t usartx_2;

extern const timer_desc_t timer6;

extern const hd_i2c_t aht20_i2c2;

#endif /* __BOARD_CFG_H__ */

