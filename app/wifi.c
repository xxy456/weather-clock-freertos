#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"
#include "esp_at.h"
#include "page.h"
#include "wifi.h"

#define LOG_TAG "wifi"
#define LOG_LVL ELOG_LVL_INFO
#include "elog.h"

void wifi_init(void)
{
    if (!esp_at_init())
    {
        log_e("at init failed");
        goto err;
    }
    log_i("at inited");

    if (!esp_at_wifi_init())
    {
        log_e("wifi init failed");
        goto err;
    }
    log_i("wifi inited");
    
    if (!esp_at_sntp_init())
    {
        log_e("sntp init failed");
        goto err;
    }
    log_i("sntp inited");

    return;
    
err:
    error_page_display("wireless init failed");
    while (1)
    {
        ;
    }
}

void wifi_wait_connect(void)
{
    log_i("wifi connecting");
    
    esp_at_connect_wifi(WIFI_SSID, WIFI_PASSWD, NULL);
    
    for (uint32_t t = 0; t < 10 * 1000; t += 100)
    {
        vTaskDelay(pdMS_TO_TICKS(100));
        esp_wifi_info_t wifi = { 0 };
        if (esp_at_get_wifi_info(&wifi) && wifi.connected)
        {
            log_i("wifi Connected");
            log_i("wifi SSID: %s, BSSID: %s, Channel: %d, RSSI: %d",
                wifi.ssid, wifi.bssid, wifi.channel, wifi.rssi);
            return;
        }
    }

    log_w("wifi Connection Timeout");
    error_page_display("wireless connect failed");
    while (1)
    {
        ;
    }
}
