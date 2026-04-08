#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "console.h"
#include "shell.h"
#include "sheller.h"

static Shell shell;
static char shell_buffer[512];
static QueueHandle_t shell_rx_queue;

static void shell_rx_handler(uint8_t data)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    xQueueSendFromISR(shell_rx_queue, &data, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

static signed short _shell_write(char *buf, unsigned short len)
{
    console_write(buf, len);
    return len;
}

static void _shell_task(void *args)
{
    uint8_t rxdata;

    while (1)
    {
        if (xQueueReceive(shell_rx_queue, &rxdata, portMAX_DELAY))
        {
            shellHandler(&shell, rxdata);
        }
    }
}

void sheller_init(void)
{
    shell_rx_queue = xQueueCreate(128, sizeof(uint8_t));
    configASSERT(shell_rx_queue);

    shell.read = NULL;
    shell.write = _shell_write;
    shellInit(&shell, shell_buffer, sizeof(shell_buffer));

    console_received_register(shell_rx_handler);

    xTaskCreate(_shell_task, "shell", 256, NULL, tskIDLE_PRIORITY + 1, NULL);
}
