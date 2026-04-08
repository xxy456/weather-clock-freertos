#include "board_cfg.h"


const led_desc_t led_1 = {
    .gpio_desc = {
        .port = GPIOB,
        .pin = GPIO_Pin_2,
        .mode = GPIO_Mode_OUT,
        .otype = GPIO_OType_PP,
        .pupd = GPIO_PuPd_NOPULL,
        .speed = GPIO_High_Speed
    },
    .off_led = Bit_SET, // 高电平灭灯
    .on_led = Bit_RESET // 低电平亮灯
};

const key_desc_t key3 = {
    .gpio_desc = {
        .port = GPIOA,
        .pin = GPIO_Pin_4,
        .mode = GPIO_Mode_IN,
        .otype = GPIO_OType_PP,
        .pupd = GPIO_PuPd_UP,
        .speed = GPIO_High_Speed
    },
    .press = Bit_RESET,
    .release = Bit_SET
};

const usart_desc_t usartx_1 = {
    .tx_port = GPIOA,
    .rx_port = GPIOA,
    .PinSource_TX = GPIO_PinSource9,  //TX
    .PinSource_RX = GPIO_PinSource10, //RX
    .Pin_AF = GPIO_AF_USART1,
    .pin_TX = GPIO_Pin_9,
    .pin_RX = GPIO_Pin_10,

    .nvic_irq_usart = USART1_IRQn,
    .piro_usart = 5,
    .subpiro_usart = 0,

    .usartx = USART1,
    .baudrate = 115200,
    .hfc = USART_HardwareFlowControl_None,

    .dma_stream = DMA2_Stream7,
    .dma_channel = DMA_Channel_4,

    .dma_peripheral_addr = (uint32_t)&(USART1->DR),
    .dma_dir = DMA_DIR_MemoryToPeripheral,
    .peripheral_inc = DMA_PeripheralInc_Disable,
    .mem_inc = DMA_MemoryInc_Enable,
    .peripheral_data_size = DMA_PeripheralDataSize_Byte,
    .mem_data_size = DMA_MemoryDataSize_Byte,

    .dma_mode = DMA_Mode_Normal,
    .dma_priority = DMA_Priority_Medium,

    .dma_fifo_mode = DMA_FIFOMode_Enable,
    .dma_fifo_threshold = DMA_FIFOThreshold_Full,
    .mem_burst = DMA_MemoryBurst_INC8,
    .peripheral_burst = DMA_PeripheralBurst_Single,

    .nvic_irq_dma = DMA2_Stream7_IRQn,
    .piro_dma = 5,
    .subpiro_dma = 0,

    .dma_tc_flag = DMA_FLAG_TCIF7
};

const usart_desc_t usartx_2 = {
    .tx_port = GPIOA,
    .rx_port = GPIOA,
    .PinSource_TX = GPIO_PinSource2,  //TX
    .PinSource_RX = GPIO_PinSource3, //RX
    .Pin_AF = GPIO_AF_USART2,
    .pin_TX = GPIO_Pin_2,
    .pin_RX = GPIO_Pin_3,

    .nvic_irq_usart = USART2_IRQn,
    .piro_usart = 5,
    .subpiro_usart = 0,

    .usartx = USART2,
    .baudrate = 115200,
    .hfc = USART_HardwareFlowControl_None,

    .dma_stream = DMA1_Stream6,
    .dma_channel = DMA_Channel_4,

    .dma_peripheral_addr = (uint32_t)&(USART2->DR),
    .dma_dir = DMA_DIR_MemoryToPeripheral,
    .peripheral_inc = DMA_PeripheralInc_Disable,
    .mem_inc = DMA_MemoryInc_Enable,
    .peripheral_data_size = DMA_PeripheralDataSize_Byte,
    .mem_data_size = DMA_MemoryDataSize_Byte,

    .dma_mode = DMA_Mode_Normal,
    .dma_priority = DMA_Priority_Medium,

    .dma_fifo_mode = DMA_FIFOMode_Enable,
    .dma_fifo_threshold = DMA_FIFOThreshold_Full,
    .mem_burst = DMA_MemoryBurst_INC8,
    .peripheral_burst = DMA_PeripheralBurst_Single,

    .nvic_irq_dma = DMA1_Stream6_IRQn,
    .piro_dma = 5,
    .subpiro_dma = 0,

    .dma_tc_flag = DMA_FLAG_TCIF6,
};



const timer_desc_t timer6 = {
    .timx = TIM6,          
    .period = 999 - 1,         // 1ms 
    .prescaler = 84 - 1,       // 1us
    .irq_hdl = TIM6_DAC_IRQn,  // 中断通道
    .irq_priority = 5,         // 抢占优先级
    .irq_sub_priority = 0
};


const hd_i2c_t aht20_i2c2 ={
    .scl_gpio_desc = {
        .port = GPIOB,
        .pin = GPIO_Pin_10,
        .pin_source = GPIO_PinSource10,
        .alternate = GPIO_AF_I2C2,
        .mode = GPIO_Mode_AF,
        .otype = GPIO_OType_OD,
        .pupd = GPIO_PuPd_UP,
        .speed = GPIO_High_Speed
    },
    .sda_gpio_desc = {
        .port = GPIOB,
        .pin = GPIO_Pin_11,
        .pin_source = GPIO_PinSource11,
        .alternate = GPIO_AF_I2C2,
        .mode = GPIO_Mode_AF,
        .otype = GPIO_OType_OD,
        .pupd = GPIO_PuPd_UP,
        .speed = GPIO_High_Speed
    },

    .i2cx = I2C2,
    .hdi2cx_baud = 1000000u, // 100k
    .hdi2cx_own_addr = 0x00,
};
