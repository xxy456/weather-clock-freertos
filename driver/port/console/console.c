#include <stdio.h>
#include <string.h>
#include "console.h"
#include "FreeRTOS.h"
#include "semphr.h"

static const usart_desc_t *s_console_desc = NULL;
static console_received_func_t received_func;

static SemaphoreHandle_t write_async_semaphore;
static SemaphoreHandle_t write_busy_locker;

void console_init(const usart_desc_t *desc)
{
    write_async_semaphore = xSemaphoreCreateBinary();
    configASSERT(write_async_semaphore);

    write_busy_locker = xSemaphoreCreateMutex();
    configASSERT(write_busy_locker);

    s_console_desc = desc;
    bsp_usart_init(desc);
}

void console_write(const char *str, uint32_t size)
{
    xSemaphoreTake(write_busy_locker, portMAX_DELAY);
    uint32_t len = size;
    do
    {
        uint32_t chunk_size = len < 65535 ? len : 65535;
        bsp_usart_write(s_console_desc, str, chunk_size);

        xSemaphoreTake(write_async_semaphore, portMAX_DELAY);
        str += chunk_size;
        len -= chunk_size;
    } while (len > 0);

    bsp_usart_wait_tc(s_console_desc);

    xSemaphoreGive(write_busy_locker);
}

void console_received_register(console_received_func_t func)
{
    received_func = func;
}

void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        if (received_func != NULL)
        {
            uint8_t data = (uint8_t)USART_ReceiveData(USART1);
            received_func(data);
        }

        USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    }
}

void DMA2_Stream7_IRQHandler(void)
{
    if (DMA_GetITStatus(DMA2_Stream7, DMA_IT_TCIF7) == SET)
    {
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;
        xSemaphoreGiveFromISR(write_async_semaphore, &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
        DMA_ClearITPendingBit(DMA2_Stream7, DMA_IT_TCIF7);
    }
}

int fputc(int ch, FILE *f)
{
    USART_SendData(USART1, (uint8_t)ch);
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    return ch;
}
