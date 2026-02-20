#ifndef OLED_SSD1309_H
#define OLED_SSD1309_H

#include "stm32l0xx_hal.h"
#include <stdint.h>
#include "User_HAL_Drv.h"

// SSD1309 error codes
typedef enum
{
  OLED_SSD1309_E_PROBE_FAIL  = 1u,  // info: Hw_I2cCause (from USER_HAL)
  OLED_SSD1309_E_CMD_TX_FAIL = 2u,  // info: (cmd << 8) | Hw_I2cCause
  OLED_SSD1309_E_DATA_TX_FAIL = 3u, // info: (offset_low8 << 8) | Hw_I2cCause
  OLED_SSD1309_E_INIT_CMD_FAIL = 4u,// info: (cmd << 8) | Hw_I2cCause
} Oled_Ssd1309_ErrCode;

Hw_Err Oled_Ssd1309_Probe7(uint8_t addr7, uint32_t timeout_ms);
Hw_Err Oled_Ssd1309_InitMin(uint8_t addr7);

Hw_Err Oled_Ssd1309_WriteCmd(uint8_t cmd);
Hw_Err Oled_Ssd1309_WriteData(const uint8_t *data, uint16_t data_len);

#endif
