#include "bsp_iic.h"
#include "string.h"

void bsp_iic_init(const hd_i2c_t *hd_i2c)
{
    I2C_InitTypeDef I2C_InitStuctrue;
    I2C_DeInit(hd_i2c->i2cx);
    I2C_StructInit(&I2C_InitStuctrue);
    I2C_InitStuctrue.I2C_Ack = I2C_Ack_Enable;                               // 响应ACK
    I2C_InitStuctrue.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit; // 采用七位地址格式
    I2C_InitStuctrue.I2C_ClockSpeed = hd_i2c->hdi2cx_baud;                     // 400K 硬件iic通信速率 400k以下即可
    I2C_InitStuctrue.I2C_DutyCycle = I2C_DutyCycle_2;                        // 一个周期内 低电平：高电平占空比为2:1
    I2C_InitStuctrue.I2C_Mode = I2C_Mode_I2C;                                // I2C模式
    I2C_InitStuctrue.I2C_OwnAddress1 = hd_i2c->hdi2cx_own_addr;                // 自身地址
    I2C_Init(hd_i2c->i2cx, &I2C_InitStuctrue);
    I2C_Cmd(hd_i2c->i2cx, ENABLE);
    I2C_AcknowledgeConfig(hd_i2c->i2cx, ENABLE); // ACK使能

    bsp_gpio_init(&hd_i2c->scl_gpio_desc);
    bsp_gpio_init(&hd_i2c->sda_gpio_desc);
}

bool bsp_iic_master_transmit(const hd_i2c_t *hd_i2c,
                             uint8_t slave_addr,
                             const uint8_t *data,
                             uint32_t length)
{
    uint32_t i;

    if (hd_i2c == NULL || data == NULL || length == 0)
    {
        return false;
    }

    while (I2C_GetFlagStatus(hd_i2c->i2cx, I2C_FLAG_BUSY) == SET);

    I2C_AcknowledgeConfig(hd_i2c->i2cx, ENABLE);

    I2C_GenerateSTART(hd_i2c->i2cx, ENABLE);
    while (I2C_CheckEvent(hd_i2c->i2cx, I2C_EVENT_MASTER_MODE_SELECT) != SUCCESS);

    I2C_Send7bitAddress(hd_i2c->i2cx, slave_addr, I2C_Direction_Transmitter);
    while (I2C_CheckEvent(hd_i2c->i2cx, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED) != SUCCESS);

    for (i = 0; i < length; i++)
    {
        I2C_SendData(hd_i2c->i2cx, data[i]);
        while (I2C_CheckEvent(hd_i2c->i2cx, I2C_EVENT_MASTER_BYTE_TRANSMITTING) != SUCCESS);
    }

    I2C_GenerateSTOP(hd_i2c->i2cx, ENABLE);

    return true;
}

bool bsp_iic_master_receive(const hd_i2c_t *hd_i2c,
                            uint8_t slave_addr,
                            uint8_t *data,
                            uint32_t length)
{
    uint32_t i;

    if (hd_i2c == NULL || data == NULL || length == 0)
    {
        return false;
    }

    while (I2C_GetFlagStatus(hd_i2c->i2cx, I2C_FLAG_BUSY) == SET);

    I2C_AcknowledgeConfig(hd_i2c->i2cx, ENABLE);

    I2C_GenerateSTART(hd_i2c->i2cx, ENABLE);
    while (I2C_CheckEvent(hd_i2c->i2cx, I2C_EVENT_MASTER_MODE_SELECT) != SUCCESS);

    I2C_Send7bitAddress(hd_i2c->i2cx, slave_addr, I2C_Direction_Receiver);
    while (I2C_CheckEvent(hd_i2c->i2cx, I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED) != SUCCESS);

    for (i = 0; i < length; i++)
    {
        if (i == length - 1)
        {
            I2C_AcknowledgeConfig(hd_i2c->i2cx, DISABLE);
        }

        while (I2C_CheckEvent(hd_i2c->i2cx, I2C_EVENT_MASTER_BYTE_RECEIVED) != SUCCESS);
        data[i] = I2C_ReceiveData(hd_i2c->i2cx);
    }

    I2C_GenerateSTOP(hd_i2c->i2cx, ENABLE);
    I2C_AcknowledgeConfig(hd_i2c->i2cx, ENABLE);

    return true;
}





