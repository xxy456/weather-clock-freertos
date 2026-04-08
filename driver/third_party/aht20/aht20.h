#ifndef __AHT20_H__
#define __AHT20_H__

#define AHT20_ADDR         0x70
#define AHT20_CMD_STATUS   0x71
#define AHT20_STATUS_BUSY  0x80
#define AHT20_STATUS_READY 0x08

#include "bsp_iic.h"

bool aht20_init(const hd_i2c_t *hd_i2c);
bool aht20_start_measurement(void);
bool aht20_wait_for_measurement(void);
bool aht20_read_measurement(float *temperature, float *humidity);

#endif /* __AHT20_H__ */

