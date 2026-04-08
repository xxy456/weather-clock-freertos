#ifndef __BSP_FSMC_H__
#define __BSP_FSMC_H__ 

#include "stm32f4xx.h"
#include "stdbool.h"
#include "string.h"

#define LCD_WIDTH     240
#define LCD_HEIGHT    320
// BL PA15
#define LCD_BL_PORT     GPIOA
#define LCD_BL_PIN      GPIO_Pin_15

typedef struct
{
    volatile uint16_t LCD_REG;
    volatile uint16_t LCD_RAM;
} LCD_TypeDef;
#define LCD ((LCD_TypeDef *)0x6001FFFE) // (0x60000000 | 0x0001FFFE) LCD为结构体指针 指向0x6001FFFE


void bsp_lcd_fsmc_dma_init(void);

void bsp_lcd_write_cmd(uint16_t cmd);
void bsp_lcd_write_data(uint16_t data);
void bsp_lcd_write_register(uint16_t reg, const uint8_t *data, uint16_t len);

void bsp_set_backlight(bool on);
void bsp_lcd_write_gram(const uint16_t *data, uint32_t size, bool singlecolor);

#endif /* __BSP_FSMC_H__  */

