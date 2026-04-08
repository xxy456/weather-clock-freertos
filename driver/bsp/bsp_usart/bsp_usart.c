#include "bsp_usart.h"

static void bsp_usart_io_init(const usart_desc_t *desc)
{
    GPIO_PinAFConfig(desc->tx_port, desc->PinSource_TX, desc->Pin_AF);
    GPIO_PinAFConfig(desc->rx_port, desc->PinSource_RX, desc->Pin_AF);

    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_StructInit(&GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_High_Speed;

    GPIO_InitStructure.GPIO_Pin = desc->pin_TX;
    GPIO_Init(desc->tx_port, &GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin = desc->pin_RX;
    GPIO_Init(desc->rx_port, &GPIO_InitStructure);
}

static void bsp_usart_peripheral_init(const usart_desc_t *desc)
{
    USART_InitTypeDef USART_InitStructure;
    USART_StructInit(&USART_InitStructure);

    USART_InitStructure.USART_BaudRate = desc->baudrate;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_HardwareFlowControl = desc->hfc;
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;

    USART_Init(desc->usartx, &USART_InitStructure);
    USART_ITConfig(desc->usartx, USART_IT_RXNE, ENABLE);
    USART_DMACmd(desc->usartx, USART_DMAReq_Tx, ENABLE);
    USART_Cmd(desc->usartx, ENABLE);
}

static void bsp_usart_dma_init(const usart_desc_t *desc)
{
    DMA_InitTypeDef DMA_InitStruct;
    DMA_StructInit(&DMA_InitStruct);
    DMA_InitStruct.DMA_Channel = desc->dma_channel;
    DMA_InitStruct.DMA_PeripheralBaseAddr = desc->dma_peripheral_addr;
    DMA_InitStruct.DMA_DIR = desc->dma_dir;
    DMA_InitStruct.DMA_PeripheralInc = desc->peripheral_inc;
    DMA_InitStruct.DMA_PeripheralDataSize = desc->peripheral_data_size;
    DMA_InitStruct.DMA_MemoryInc = desc->mem_inc;
    DMA_InitStruct.DMA_MemoryDataSize = desc->mem_data_size;
    DMA_InitStruct.DMA_Mode = desc->dma_mode;
    DMA_InitStruct.DMA_Priority = desc->dma_priority;
    DMA_InitStruct.DMA_FIFOMode = desc->dma_fifo_mode;
    DMA_InitStruct.DMA_FIFOThreshold = desc->dma_fifo_threshold;
    DMA_InitStruct.DMA_MemoryBurst = desc->mem_burst;
    DMA_InitStruct.DMA_PeripheralBurst = desc->peripheral_burst;

    DMA_Init(desc->dma_stream, &DMA_InitStruct);
    DMA_ITConfig(desc->dma_stream, DMA_IT_TC, ENABLE);

}

static void bsp_usart_nvic_init(const usart_desc_t *desc)
{
    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = desc->nvic_irq_usart;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = desc->piro_usart;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = desc->subpiro_usart;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel = desc->nvic_irq_dma;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = desc->piro_dma;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = desc->subpiro_dma;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

void bsp_usart_init(const usart_desc_t *desc)
{
    bsp_usart_peripheral_init(desc);
    bsp_usart_dma_init(desc);
    bsp_usart_nvic_init(desc);
    bsp_usart_io_init(desc);
}

void bsp_usart_write(const usart_desc_t *desc, const char *str, uint32_t size)
{
    DMA_Cmd(desc->dma_stream, DISABLE);
    while (DMA_GetCmdStatus(desc->dma_stream) != DISABLE);
    DMA_ClearFlag(desc->dma_stream, desc->dma_tc_flag);
    desc->dma_stream->M0AR = (uint32_t)str;
    desc->dma_stream->NDTR = size;
    DMA_Cmd(desc->dma_stream, ENABLE);
}

bool bsp_usart_wait_tc(const usart_desc_t *desc)
{
    while (USART_GetFlagStatus(desc->usartx, USART_FLAG_TC) == RESET);
    USART_ClearFlag(desc->usartx, USART_FLAG_TC);
    return true;
}
