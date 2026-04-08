#ifndef __WIFI_H__
#define __WIFI_H__

#define WIFI_SSID   "zhangzeyuan"
#define WIFI_PASSWD "12345678"

#include "bsp_usart.h"

void wifi_init(const usart_desc_t *desc);
void wifi_wait_connect(void);


#endif /* __WIFI_H__ */

