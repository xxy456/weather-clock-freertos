#include "rtc.h"
#include "string.h"

void rtc_init(void)
{
    bsp_rtc_init();
}

void rtc_set_time(const rtc_date_time_t *date_time)
{
    rtc_date_time_t rtime;
    do {
        bsp_rtc_set_time_once(date_time);
        bsp_rtc_get_time_once(&rtime);
    } while (date_time->second != rtime.second);
}

void rtc_get_time(rtc_date_time_t *date_time)
{
    rtc_date_time_t time1, time2;
    do {
        bsp_rtc_get_time_once(&time1);
        bsp_rtc_get_time_once(&time2);
    } while (memcmp(&time1, &time2, sizeof(rtc_date_time_t)) != 0);
    
    memcpy(date_time, &time1, sizeof(rtc_date_time_t));
}

