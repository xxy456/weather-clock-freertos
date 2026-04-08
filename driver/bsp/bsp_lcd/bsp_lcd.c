#include "bsp_lcd.h"

void bsp_lcd_write_cmd(uint16_t cmd)
{
    LCD->LCD_REG = cmd;
}

void bsp_lcd_write_data(uint16_t data)
{
    LCD->LCD_RAM = data;
}

void bsp_lcd_write_register(uint16_t reg, const uint8_t *data, uint16_t len)
{
    bsp_lcd_write_cmd(reg);
    for (uint16_t i = 0; i < len; i++)
    {
        bsp_lcd_write_data(data[i]);
    }
}

static void bsp_fsmc_gpio_init(void)
{
    // 配置引脚的功能
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource0, GPIO_AF_FSMC);  // D2
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource1, GPIO_AF_FSMC);  // D3
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource4, GPIO_AF_FSMC);  // NOE_RD
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource5, GPIO_AF_FSMC);  // NWE_WE
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource8, GPIO_AF_FSMC);  // D13
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource9, GPIO_AF_FSMC);  // D14
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource10, GPIO_AF_FSMC); // D15
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource14, GPIO_AF_FSMC); // D0
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource15, GPIO_AF_FSMC); // D1
    // 配置引脚的功能
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource7, GPIO_AF_FSMC);  //
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource8, GPIO_AF_FSMC);  //
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource9, GPIO_AF_FSMC);  //
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource10, GPIO_AF_FSMC); //
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource11, GPIO_AF_FSMC); //
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource12, GPIO_AF_FSMC); //
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource13, GPIO_AF_FSMC); //
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource14, GPIO_AF_FSMC); //
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource15, GPIO_AF_FSMC); //
    // 配置引脚的功能
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource11, GPIO_AF_FSMC); // RS
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource7, GPIO_AF_FSMC);  // CS
    // 背光引脚
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.GPIO_Pin = LCD_BL_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(LCD_BL_PORT, &GPIO_InitStruct);

    // 初始化引脚-GPIOD部分 D4 读使能RD, D5 WR写使能,  剩下都是数据线
    GPIO_InitStruct.GPIO_Pin = (3 << 0) | (3 << 4) | (7 << 8) | (3 << 14); // PD0,1,4,5,8,9,10,14,15 AF OUT
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;                              // 复用输出
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;                            // 推挽输出
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_100MHz;                        // 100MHz
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;                              // 上拉
    GPIO_Init(GPIOD, &GPIO_InitStruct);                                    // 初始化
    // 初始化引脚-GPIOE部分
    GPIO_InitStruct.GPIO_Pin = (0X1FF << 7);        // PE7~15,AF OUT 数据线4-12
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;       // 复用输出
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;     // 推挽输出
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_100MHz; // 100MHz
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;       // 上拉
    GPIO_Init(GPIOE, &GPIO_InitStruct);             // 初始化
    // 初始化引脚-RS_PD11
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11;         // RS 数据命令选择
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;       // 复用输出
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;     // 推挽输出
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_100MHz; // 100MHz
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;       // 上拉
    GPIO_Init(GPIOD, &GPIO_InitStruct);             // 初始化
    // 初始化引脚-NE1_PD7
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_7;          // PD7, FSMC_NE1 片选
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;       // 复用输出
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;     // 推挽输出
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_100MHz; // 100MHz
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;       // 上拉
    GPIO_Init(GPIOD, &GPIO_InitStruct);             // 初始化
}

static void bsp_lcd_dma_init(void)
{
    DMA_InitTypeDef dma_init;
    DMA_DeInit(DMA2_Stream3);
    while (DMA_GetCmdStatus(DMA2_Stream3) != DISABLE);

    DMA_StructInit(&dma_init);
    dma_init.DMA_Channel = DMA_Channel_0;
    dma_init.DMA_PeripheralBaseAddr = (uint32_t)0;
    dma_init.DMA_Memory0BaseAddr = (uint32_t)&LCD->LCD_RAM;
    dma_init.DMA_DIR = DMA_DIR_MemoryToMemory;
    dma_init.DMA_BufferSize = 0;
    dma_init.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    dma_init.DMA_MemoryInc = DMA_MemoryInc_Disable;
    dma_init.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
    dma_init.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;
    dma_init.DMA_Mode = DMA_Mode_Normal;
    dma_init.DMA_Priority = DMA_Priority_High;
    dma_init.DMA_FIFOMode = DMA_FIFOMode_Enable;
    dma_init.DMA_FIFOThreshold = DMA_FIFOThreshold_Full;
    dma_init.DMA_MemoryBurst = DMA_MemoryBurst_Single;
    dma_init.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;

    DMA_Init(DMA2_Stream3, &dma_init);
    DMA_ClearFlag(DMA2_Stream3, DMA_FLAG_TCIF3);
    DMA_ITConfig(DMA2_Stream3, DMA_IT_TC, ENABLE);

    NVIC_InitTypeDef nvic_init;
    nvic_init.NVIC_IRQChannel = DMA2_Stream3_IRQn;
    nvic_init.NVIC_IRQChannelPreemptionPriority = 5;
    nvic_init.NVIC_IRQChannelSubPriority = 0;
    nvic_init.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic_init);

}

static void bsp_fsmc_init(void)
{
    FSMC_NORSRAMInitTypeDef        fsmc_init;
    FSMC_NORSRAMTimingInitTypeDef  read_timing;
    FSMC_NORSRAMTimingInitTypeDef  write_timing;
    FSMC_NORSRAMDeInit(FSMC_Bank1_NORSRAM1);
    FSMC_NORSRAMStructInit(&fsmc_init);
    /* 读时序 */
    read_timing.FSMC_AddressSetupTime      = 0x0F; // 地址建立时间(ADDSET)为15个HCLK 1/168M=6ns*15=90ns
    read_timing.FSMC_AddressHoldTime       = 0x00; // 地址保持时间(ADDHLD)modea 没用
    read_timing.FSMC_DataSetupTime         = 0x3C; // 数据建立时间(DATASET)为60个HCLK 1/168M=6ns*60=360ns
    read_timing.FSMC_BusTurnAroundDuration = 0x00;
    read_timing.FSMC_CLKDivision           = 0x00;
    read_timing.FSMC_DataLatency           = 0x00;
    read_timing.FSMC_AccessMode            = FSMC_AccessMode_A;

    /* 写时序 */
    write_timing.FSMC_AddressSetupTime      = 0x03;
    write_timing.FSMC_AddressHoldTime       = 0x00;
    write_timing.FSMC_DataSetupTime         = 0x02;
    write_timing.FSMC_BusTurnAroundDuration = 0x00;
    write_timing.FSMC_CLKDivision           = 0x00;
    write_timing.FSMC_DataLatency           = 0x00;
    write_timing.FSMC_AccessMode            = FSMC_AccessMode_A;

    fsmc_init.FSMC_Bank               = FSMC_Bank1_NORSRAM1;
    fsmc_init.FSMC_DataAddressMux     = FSMC_DataAddressMux_Disable;
    fsmc_init.FSMC_MemoryType         = FSMC_MemoryType_SRAM;
    fsmc_init.FSMC_MemoryDataWidth    = FSMC_MemoryDataWidth_16b;
    fsmc_init.FSMC_BurstAccessMode    = FSMC_BurstAccessMode_Disable;
    fsmc_init.FSMC_AsynchronousWait   = FSMC_AsynchronousWait_Disable;
    fsmc_init.FSMC_WaitSignalPolarity = FSMC_WaitSignalPolarity_Low;
    fsmc_init.FSMC_WrapMode           = FSMC_WrapMode_Disable;
    fsmc_init.FSMC_WaitSignalActive   = FSMC_WaitSignalActive_BeforeWaitState;
    fsmc_init.FSMC_WriteOperation     = FSMC_WriteOperation_Enable;
    fsmc_init.FSMC_WaitSignal         = FSMC_WaitSignal_Disable;
    fsmc_init.FSMC_ExtendedMode       = FSMC_ExtendedMode_Enable;
    fsmc_init.FSMC_WriteBurst         = FSMC_WriteBurst_Disable;
    fsmc_init.FSMC_ReadWriteTimingStruct = &read_timing;
    fsmc_init.FSMC_WriteTimingStruct     = &write_timing;

    FSMC_NORSRAMInit(&fsmc_init);
    FSMC_NORSRAMCmd(FSMC_Bank1_NORSRAM1, ENABLE);
}

void bsp_lcd_fsmc_dma_init(void)
{
    bsp_fsmc_gpio_init();
    bsp_fsmc_init();
    bsp_lcd_dma_init();
}

void bsp_set_backlight(bool on)
{
    GPIO_WriteBit(LCD_BL_PORT, LCD_BL_PIN, on ? Bit_SET : Bit_RESET);
}

void bsp_lcd_write_gram(const uint16_t *data, uint32_t size, bool singlecolor)
{
    DMA_Cmd(DMA2_Stream3, DISABLE);
    while (DMA_GetCmdStatus(DMA2_Stream3) != DISABLE);

    DMA_ClearFlag(DMA2_Stream3, DMA_FLAG_TCIF3);

    if (singlecolor) DMA2_Stream3->CR &= ~DMA_SxCR_PINC;
    else             DMA2_Stream3->CR |= DMA_SxCR_PINC;

    DMA2_Stream3->PAR = (uint32_t)data;
    DMA2_Stream3->M0AR = (uint32_t)&LCD->LCD_RAM;
    DMA2_Stream3->NDTR = size;
    DMA_Cmd(DMA2_Stream3, ENABLE);
}







