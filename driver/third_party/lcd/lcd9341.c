#include "lcd9341.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

static SemaphoreHandle_t g_lcd_dma_sem;

static lcd9341_dev_t g_lcd = {
    .width = LCD_WIDTH,
    .height = LCD_HEIGHT,
    .dir = 0,
    .inited = false,
};

void lcd_write_cmd(uint16_t cmd)
{
    bsp_lcd_write_cmd(cmd);
}

void lcd_write_data(uint16_t data)
{
    bsp_lcd_write_data(data);
}

static void lcd_write_register(uint16_t reg, const uint8_t *data, uint16_t len)
{
    bsp_lcd_write_register(reg, data, len);
}

/*==================== 屏方向 / 区域 ====================*/

static void lcd_set_direction(uint8_t dir)
{
    uint8_t regval = 0;
    uint16_t temp;
    if (dir == 1) // 本来没有1这个参数，就是映射一下
        dir = 6;

    if (dir == 0 || dir == 3) // 竖屏
    {
        g_lcd.dir = 0;
        g_lcd.width = LCD_WIDTH;
        g_lcd.height = LCD_HEIGHT;
    }
    else // 横屏
    {
        g_lcd.dir = 1;
        g_lcd.width = LCD_HEIGHT;
        g_lcd.height = LCD_WIDTH;
    }

    if (dir == 0) regval = (0 << 7) | (0 << 6) | (0 << 5) | 0x08;
    if (dir == 3) regval = (1 << 7) | (1 << 6) | (0 << 5) | 0x08;
    if (dir == 5) regval = (0 << 7) | (1 << 6) | (1 << 5) | 0x08;
    if (dir == 6) regval = (1 << 7) | (0 << 6) | (1 << 5) | 0x08;

    lcd_write_register(0x36, &regval, 1);

    if (regval & 0X20)
    {
        if (g_lcd.width < g_lcd.height) // 交换X,Y
        {
            temp = g_lcd.width;
            g_lcd.width = g_lcd.height;
            g_lcd.height = temp;
        }
    }
    else
    {
        if (g_lcd.width > g_lcd.height) // 交换X,Y
        {
            temp = g_lcd.width;
            g_lcd.width = g_lcd.height;
            g_lcd.height = temp;
        }
    }
    uint8_t col_data[4] = {
        0x00, 0x00,
        (uint8_t)((g_lcd.width - 1) >> 8),
        (uint8_t)((g_lcd.width - 1) & 0xFF)
    };

    uint8_t row_data[4] = {
        0x00, 0x00,
        (uint8_t)((g_lcd.height - 1) >> 8),
        (uint8_t)((g_lcd.height - 1) & 0xFF)
    };
    lcd_write_register(0x2A, col_data, 4);
    lcd_write_register(0x2B, row_data, 4);
}

static bool in_screen_range(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    if (x1 >= g_lcd.width || y1 >= g_lcd.height)
        return false;
    if (x2 >= g_lcd.width || y2 >= g_lcd.height)
        return false;
    if (x1 > x2 || y1 > y2)
        return false;

    return true;
}

static void lcd_set_range_and_prepare_gram(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    uint8_t col_data[4] = {
        (uint8_t)(x1 >> 8), (uint8_t)(x1 & 0xFF),
        (uint8_t)(x2 >> 8), (uint8_t)(x2 & 0xFF)
    };

    uint8_t row_data[4] = {
        (uint8_t)(y1 >> 8), (uint8_t)(y1 & 0xFF),
        (uint8_t)(y2 >> 8), (uint8_t)(y2 & 0xFF)
    };

    lcd_write_register(0x2A, col_data, 4);   // Column Address Set
    lcd_write_register(0x2B, row_data, 4);   // Page Address Set
    lcd_write_cmd(0x2C);

}

static void lcd_set_backlight(bool on)
{
    bsp_set_backlight(on);
}

static void lcd_write_gram(uint8_t data[], uint32_t length, bool singlecolor)
{ 
    if (data == NULL || length == 0)
        return;

    while (length > 0)
    {
        uint32_t chunk_size = (length < 65535U) ? length : 65535U;
        bsp_lcd_write_gram((const uint16_t *)data, chunk_size, singlecolor);
        xSemaphoreTake(g_lcd_dma_sem, portMAX_DELAY);

        if (!singlecolor)
            data += chunk_size * 2;
        length -= chunk_size;
    }
}

void lcd_init(void)
{
    g_lcd_dma_sem = xSemaphoreCreateBinary();
    configASSERT(g_lcd_dma_sem);

    bsp_lcd_fsmc_dma_init();

    // 屏的参数配置
    lcd_write_register(0xCF, (uint8_t[]){0x00, 0xC1, 0x30}, 3);
    lcd_write_register(0xED, (uint8_t[]){0x64, 0x03, 0x12, 0x81}, 4);
    lcd_write_register(0xE8, (uint8_t[]){0x85, 0x10, 0x7A}, 3);
    lcd_write_register(0xCB, (uint8_t[]){0x39, 0x2C, 0x00, 0x34, 0x02}, 5);
    lcd_write_register(0xF7, (uint8_t[]){0x20}, 1);
    lcd_write_register(0xEA, (uint8_t[]){0x00, 0x00}, 2);
    
    lcd_write_register(0xC0, (uint8_t[]){0x1B}, 1);
    lcd_write_register(0xC1, (uint8_t[]){0x01}, 1);
    lcd_write_register(0xC5, (uint8_t[]){0x30, 0x30}, 2);
    lcd_write_register(0xC7, (uint8_t[]){0xB7}, 1);
    lcd_write_register(0x36, (uint8_t[]){0x48}, 1);
    lcd_write_register(0x3A, (uint8_t[]){0x55}, 1);
    lcd_write_register(0xB1, (uint8_t[]){0x00, 0x1A}, 2);
    lcd_write_register(0xB6, (uint8_t[]){0x0A, 0xA2}, 2);
    lcd_write_register(0xF2, (uint8_t[]){0x00}, 1);
    lcd_write_register(0x26, (uint8_t[]){0x01}, 1);

    lcd_write_register(0xE0, (uint8_t[]){
        0x0F, 0x2A, 0x28, 0x08, 0x0E,
        0x08, 0x54, 0xA9, 0x43, 0x0A,
        0x0F, 0x00, 0x00, 0x00, 0x00
    }, 15);

    lcd_write_register(0xE1, (uint8_t[]){
        0x00, 0x15, 0x17, 0x07, 0x11,
        0x06, 0x2B, 0x56, 0x3C, 0x05,
        0x10, 0x0F, 0x3F, 0x3F, 0x0F
    }, 15);

    lcd_write_register(0x2B, (uint8_t[]){0x00, 0x00, 0x01, 0x3F}, 4);
    lcd_write_register(0x2A, (uint8_t[]){0x00, 0x00, 0x00, 0xEF}, 4);

    lcd_write_cmd(0x11);     // Sleep Out
    vTaskDelay(pdMS_TO_TICKS(120));
    lcd_write_cmd(0x29);     // Display On

    lcd_set_direction(0);
    lcd_fill_color(0, 0, g_lcd.width - 1, g_lcd.height - 1, mkcolor(0,0,0));
	lcd_set_backlight(true);
    g_lcd.inited = true;
}

void lcd_display_on(void)
{
    lcd_write_cmd(0x29);
}

void lcd_display_off(void)
{
    lcd_write_cmd(0x28);
}

void lcd_fill_color(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    if (!in_screen_range(x1, y1, x2, y2))
        return;

    lcd_set_range_and_prepare_gram(x1, y1, x2, y2);

    uint32_t pixels = (uint32_t)(x2 - x1 + 1) * (uint32_t)(y2 - y1 + 1);
    lcd_write_gram((uint8_t *)&color, pixels, true);
}

static void lcd_draw_font(uint16_t x, uint16_t y,
                          uint16_t width, uint16_t height,
                          const uint8_t *model,
                          uint16_t color, uint16_t bg_color)
{
    uint16_t bytes_per_row = (width + 7) / 8; // 每行有bytes_per_row个字节
    static uint16_t gram_buf[76 * 76];
    uint16_t *pbuf = gram_buf;
    for (uint16_t row = 0; row < height; row++)
    {
        const uint8_t *row_data = model + row * bytes_per_row;
        for (uint16_t col = 0; col < width; col++)
        {
            uint8_t pixel = row_data[col / 8] & (1 << (7 - (col % 8)));
            *pbuf++ = pixel ? color : bg_color;
        }
    }
    lcd_set_range_and_prepare_gram(x, y, x + width - 1, y + height - 1);
    lcd_write_gram((uint8_t *)gram_buf, pbuf - gram_buf, false);
}

static const uint8_t *ascii_get_model(char ch, const font_t *font)
{
    uint16_t bytes_per_row = (font->size / 2 + 7) / 8;
    uint16_t bytes_per_char = font->size * bytes_per_row; // 每个字符占多少字节

    if (font->ascii_map)
    {
        const char *map = font->ascii_map;
        do
        {
            if (*map == ch)
            {
                return font->ascii_model + (map - font->ascii_map) * bytes_per_char;
            }
        } while (*(++map) != '\0');
    }
    else
    {
        return font->ascii_model + (ch - ' ') * bytes_per_char;
    }

    return NULL;
}

static void lcd_write_ascii(uint16_t x, uint16_t y, char ch,
                            uint16_t color, uint16_t bg_color,
                            const font_t *font)
{
    if (font == NULL)
        return;

    uint16_t fheight = font->size;
    uint16_t fwidth  = font->size / 2;

    if (!in_screen_range(x, y, x + fwidth - 1, y + fheight - 1))
        return;

    if (ch < 0x20 || ch > 0x7E) // 只允许可显示 ASCII 0x20是空格 0x7E是~
        return;

    const uint8_t *model = ascii_get_model(ch, font);
    if (model)
        lcd_draw_font(x, y, fwidth, fheight, model, color, bg_color);
}
static void lcd_write_chinese(uint16_t x, uint16_t y, const char *ch,
                              uint16_t color, uint16_t bg_color,
                              const font_t *font)
{
    if (ch == NULL || font == NULL)
        return;

    uint16_t fheight = font->size;
    uint16_t fwidth  = font->size;

    if (!in_screen_range(x, y, x + fwidth - 1, y + fheight - 1))
        return;

    const font_chinese_t *c = font->chinese;
    for (; c->name != NULL; c++)
    {
        if (strcmp(c->name, ch) == 0)
            break;
    }

    if (c->name == NULL)
        return;

    lcd_draw_font(x, y, fwidth, fheight, c->model, color, bg_color);
}
static bool is_gb2312(char ch)
{
    return ((unsigned char)ch >= 0xA1 && (unsigned char)ch <= 0xF7);
}
void lcd_write_string(uint16_t x, uint16_t y, const char *str,
                      uint16_t color, uint16_t bg_color, const font_t *font)
{
    if (str == NULL || font == NULL)
        return;

    while (*str)
    {
        int len = is_gb2312(*str) ? 2 : 1;

        if (len == 1)
        {
            lcd_write_ascii(x, y, *str, color, bg_color, font);
            str++;
            x += font->size / 2;
        }
        else
        {
            char ch[5] = {0};
            strncpy(ch, str, len);
            lcd_write_chinese(x, y, ch, color, bg_color, font);
            str += len;
            x += font->size;
        }
    }
}
void lcd_draw_image(uint16_t x, uint16_t y, const image_t *image)
{
    if (image == NULL)
        return;

    if (x >= g_lcd.width || y >= g_lcd.height ||
        x + image->width - 1 >= g_lcd.width ||
        y + image->height - 1 >= g_lcd.height)
        return;

    lcd_set_range_and_prepare_gram(x, y,
                                   x + image->width - 1,
                                   y + image->height - 1);

    lcd_write_gram((uint8_t *)image->data,
               (uint32_t)image->width * (uint32_t)image->height,
               false);
}

void DMA2_Stream3_IRQHandler(void)
{
    if (DMA_GetITStatus(DMA2_Stream3, DMA_IT_TCIF3) == SET)
    {
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;
        xSemaphoreGiveFromISR(g_lcd_dma_sem, &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
        DMA_ClearITPendingBit(DMA2_Stream3, DMA_IT_TCIF3);
    }
}




