#include "FreeRTOS.h"
#include "task.h"
#include "esp_at.h"
#include "page.h"
#include "wifi.h"

#define LOG_TAG "wifi"
#define LOG_LVL ELOG_LVL_DEBUG
#include "elog.h"

void wifi_init(const usart_desc_t *desc)
{
    if (!esp_at_init(desc))  
    {
        log_e("[AT] init failed\n");
        goto err;
    }
    log_i("[AT] inited\n");
    
    if (!esp_at_wifi_init())
    {
        log_e("[WIFI] init failed\n");
        goto err;
    }
    log_i("[WIFI] inited\n");
    
    if (!esp_at_sntp_init())
    {
        log_e("[SNTP] init failed\n");
        goto err;
    }
    log_i("[SNTP] inited\n");
    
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
    log_i("[WIFI] connecting\n");
    
    esp_at_connect_wifi(WIFI_SSID, WIFI_PASSWD, NULL);
    
    for (uint32_t t = 0; t < 10 * 1000; t += 100) 
    {
        vTaskDelay(pdMS_TO_TICKS(100));
        esp_wifi_info_t wifi = { 0 };
        if (esp_at_get_wifi_info(&wifi) && wifi.connected)
        {
            log_i("[WIFI] Connected\n");
            log_i("[WIFI] SSID: %s, BSSID: %s, Channel: %d, RSSI: %d\n",
                wifi.ssid, wifi.bssid, wifi.channel, wifi.rssi);
            return;
        }
    }
    
    log_w("[WIFI] Connection Timeout\n");
    error_page_display("wireless connect failed");
    while (1)
    {
        ;
    }
}
