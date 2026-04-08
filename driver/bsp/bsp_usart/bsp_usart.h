#ifndef __BSP_USART_H__
#define __BSP_USART_H__

#include <stdint.h>
#include <stdbool.h>
#include "stm32f4xx.h"

typedef struct usart_desc
{
    GPIO_TypeDef *tx_port;
    GPIO_TypeDef *rx_port;
    uint16_t PinSource_TX;
    uint16_t PinSource_RX;
    uint8_t Pin_AF;
    uint32_t pin_TX;
    uint32_t pin_RX;

    USART_TypeDef *usartx;
    uint32_t baudrate;
    uint16_t hfc;

    IRQn_Type nvic_irq_usart;
    uint8_t piro_usart;
    uint8_t subpiro_usart;

    DMA_Stream_TypeDef *dma_stream;
    uint32_t dma_channel;
    uint32_t dma_peripheral_addr;
    uint32_t dma_dir;
    uint32_t peripheral_inc;
    uint32_t peripheral_data_size;
    uint32_t mem_inc;
    uint32_t mem_data_size;
    uint32_t dma_mode;
    uint32_t dma_priority;
    uint32_t dma_fifo_mode;
    uint32_t dma_fifo_threshold;
    uint32_t mem_burst;
    uint32_t peripheral_burst;

    IRQn_Type nvic_irq_dma;
    uint8_t piro_dma;
    uint8_t subpiro_dma;

    uint32_t dma_tc_flag;

} usart_desc_t;

void bsp_usart_init(const usart_desc_t *desc);
void bsp_usart_write(const usart_desc_t *desc, const char *str, uint32_t size);
bool bsp_usart_wait_tc(const usart_desc_t *desc);

#endif /* __BSP_USART_H__ */
