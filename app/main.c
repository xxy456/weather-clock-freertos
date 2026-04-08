#define LOG_TAG "main"
#define LOG_LVL ELOG_LVL_DEBUG

#include "board.h"
#include "componete.h"
#include "page.h"
#include "wifi.h"
#include "mloop.h"
#include "ui.h"
#include "app.h"
#include "FreeRTOS.h"
#include "task.h"
#include "workqueue.h"

static void main_init(void *param)
{
    board_init();
    component_init();
    ui_init();

    welcome_page_display();

    wifi_init(&usartx_2);
    wifi_page_display();
    wifi_wait_connect();

    main_page_display();
    app_init();

    vTaskDelete(NULL);

}

int main(void)
{
    board_lowlevel_init();
    workqueue_init();

    xTaskCreate(main_init, "init", 1024, NULL, 9, NULL);

    vTaskStartScheduler();

    while (1)
    {

    }
}
