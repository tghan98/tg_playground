#ifndef APP_OLED_H
#define APP_OLED_H

#include <stdint.h>
#include "User_HAL_Drv.h"

#define APP_OLED_ADDR7  0x3Cu

Hw_Err App_Oled_Init(void);
uint8_t App_Oled_IsReady(void);

#endif
