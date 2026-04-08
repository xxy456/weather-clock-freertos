#include "aht20.h"
#include "FreeRTOS.h"
#include "task.h"

static const hd_i2c_t *aht20;

static bool aht20_write(uint8_t data[], uint32_t length)
{
    return bsp_iic_master_transmit(aht20, AHT20_ADDR, data, length);
}

static bool aht20_read(uint8_t data[], uint32_t length)
{
    return bsp_iic_master_receive(aht20, AHT20_ADDR, data, length);
}

static bool aht20_read_status(uint8_t *status)
{
    uint8_t cmd = AHT20_CMD_STATUS;
    if (!aht20_write(&cmd, 1))
        return false;
    if (!aht20_read(status, 1))
        return false;
    
    return true;
}

static bool aht20_is_busy(void)
{
    uint8_t status;
    if (!aht20_read_status(&status))
        return false;
    return (status & AHT20_STATUS_BUSY) != 0;
}

static bool aht20_is_ready(void)
{
    uint8_t status;
    if (!aht20_read_status(&status))
        return false;
    return (status & AHT20_STATUS_READY) != 0;
}

bool aht20_init(const hd_i2c_t *hd_i2c)
{
    aht20 = hd_i2c;
    bsp_iic_init(hd_i2c);
    vTaskDelay(pdMS_TO_TICKS(40));
    if (aht20_is_ready())
        return true;
    
    if (!aht20_write((uint8_t[]){0xBE, 0x08, 0x00}, 3))
        return false;
    
    for (uint32_t t = 0; t < 20; t ++)
    {
        vTaskDelay(pdMS_TO_TICKS(5));
        if (aht20_is_ready())
            return true;
    }
    
    return false;
}

bool aht20_start_measurement(void)
{
    return aht20_write((uint8_t[]){0xAC, 0x33, 0x00}, 3);
}

bool aht20_wait_for_measurement(void)
{
    for (uint32_t t = 0; t < 20; t++)
    {
        vTaskDelay(pdMS_TO_TICKS(10));
        if (!aht20_is_busy())
        {
            return true;
        }
    }
    return false;
}

bool aht20_read_measurement(float *temperature, float *humidity)
{
    uint8_t data[6];
    if (!aht20_read(data, 6))
        return false;
    
    uint32_t raw_humidity = ((uint32_t)data[1] << 12) | 
                            ((uint32_t)data[2] << 4) | 
                            ((uint32_t)(data[3] &0xF0) >> 4);
    uint32_t raw_temperature = ((uint32_t)(data[3] & 0x0F) << 16) | 
                               ((uint32_t)data[4] << 8) | 
                               ((uint32_t)data[5]);
    
    *humidity = (float)raw_humidity * 100.0f / (float)0x100000;
    *temperature = (float)raw_temperature * 200.0f / (float)0x100000 - 50.0f;
    
    return true;
}
