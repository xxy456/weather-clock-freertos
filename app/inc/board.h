#ifndef __BOARD_H__
#define __BOARD_H__

#include "board_cfg.h"
#include "aht20.h"
#include "lcd9341.h"
#include "esp_at.h"
#include "rtc.h"

void board_lowlevel_init(void);
void board_init(void);

#endif
