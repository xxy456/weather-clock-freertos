#ifndef __LCD9341_H__
#define __LCD9341_H__ 

#include "font.h"
#include "image.h"
#include "bsp_lcd.h"

typedef struct
{
    uint16_t width;
    uint16_t height;
    uint8_t dir;     // 0:竖屏, 1:横屏
    bool inited;
} lcd9341_dev_t;
// RGB 888 到 RGB 565 的颜色转换宏定义
#define mkcolor(r, g, b) (((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3))

void lcd_init(void);
void lcd_display_on(void);
void lcd_display_off(void);
void lcd_fill_color(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color);
void lcd_write_string(uint16_t x, uint16_t y, const char *str, uint16_t color, uint16_t bg_color, const font_t *font);
void lcd_draw_image(uint16_t x, uint16_t y, const image_t *image);

/******************************* 定义常用颜色值 *****************************/
#define      WHITE               0xFFFF       // 白色
#define      BLACK               0x0000       // 黑色 
#define      GREY                0xF7DE       // 灰色 
#define      GRAY                0X8430       // 灰色
#define      RED                 0xF800       // 红 
#define      MAGENTA             0xF81F       // 洋红色 
#define      GRED                0xFFE0       // 深红色
#define      BROWN               0XBC40       // 棕色
#define      BRRED               0XFC07       // 棕红色
#define      GREEN               0x07E0       // 绿 
#define      CYAN                0x7FFF       // 青色 
#define      YELLOW              0xFFE0       // 黄色 
#define      LIGHTGREEN          0X841F       // 浅绿色 
#define      BLUE                0x001F       // 蓝 
#define      GBLUE               0x07FF       // 浅蓝 1
#define      LIGHTBLUE           0X7D7C       // 浅蓝 2
#define      BLUE2               0x051F       // 浅蓝 3
#define      GRAYBLUE            0X5458       // 灰蓝 
#define      DARKBLUE            0X01CF       // 深蓝
#define      LGRAY               0XC618       // 浅灰色,窗体背景色
#define      LGRAYBLUE           0XA651       // 浅灰蓝色(中间层颜色)
#define      LBBLUE              0X2B12       // 浅棕蓝色(选择条目的反色)

#endif /* __LCD9341_H__  */



