#ifndef __BSP_RTC_H__
#define __BSP_RTC_H__

#include "stm32f4xx.h"

typedef struct
{
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
    uint8_t weekday;
} rtc_date_time_t;

void bsp_rtc_init(void);
void bsp_rtc_set_time_once(const rtc_date_time_t *date_time);
void bsp_rtc_get_time_once(rtc_date_time_t *date_time);

#endif /* __BSP_RTC_H__ */
