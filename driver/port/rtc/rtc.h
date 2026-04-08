#ifndef __RTC_H__
#define __RTC_H__ 

#include "bsp_rtc.h"

void rtc_init(void);
void rtc_set_time(const rtc_date_time_t *date_time);
void rtc_get_time(rtc_date_time_t *date_time);

#endif /* __RTC_H__ */

