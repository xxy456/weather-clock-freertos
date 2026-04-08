#ifndef __BSP_IIC_H_
#define __BSP_IIC_H_

#include "stm32f4xx.h"
#include "stdbool.h"
#include "bsp_gpio.h"

typedef struct
{
    gpio_dest_t scl_gpio_desc;
    gpio_dest_t sda_gpio_desc;

    I2C_TypeDef *i2cx;
    uint32_t hdi2cx_baud;
    uint16_t hdi2cx_own_addr;
} hd_i2c_t;

void bsp_iic_init(const hd_i2c_t *hd_i2c);
bool bsp_iic_master_transmit(const hd_i2c_t *hd_i2c,
                             uint8_t slave_addr,
                             const uint8_t *data,
                             uint32_t length);
bool bsp_iic_master_receive(const hd_i2c_t *hd_i2c,
                            uint8_t slave_addr,
                            uint8_t *data,
                            uint32_t length);

#endif /* __BSP_IIC_H_ */

