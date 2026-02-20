#ifndef OLED_FRAMEBUF_H
#define OLED_FRAMEBUF_H

#include "stm32l0xx_hal.h"
#include <stdint.h>
#include "User_HAL_Drv.h"

#define OLED_FRAMEBUF_WIDTH   128u
#define OLED_FRAMEBUF_HEIGHT  64u
#define OLED_FRAMEBUF_PAGES   (OLED_FRAMEBUF_HEIGHT / 8u)

typedef enum
{
  OLED_FRAMEBUF_E_PROBE_FAIL     = 1u,  // info: (sub_mod << 8) | i2c_cause
  OLED_FRAMEBUF_E_INIT_FAIL      = 2u,  // info: (sub_mod << 8) | i2c_cause
  OLED_FRAMEBUF_E_FLUSH_PAGE_CMD = 3u,  // info: (page << 8) | i2c_cause
  OLED_FRAMEBUF_E_FLUSH_COL_LO   = 4u,  // info: (page << 8) | i2c_cause
  OLED_FRAMEBUF_E_FLUSH_COL_HI   = 5u,  // info: (page << 8) | i2c_cause
  OLED_FRAMEBUF_E_FLUSH_DATA     = 6u,  // info: (page << 8) | i2c_cause
} Oled_Framebuf_ErrCode;

Hw_Err Oled_Framebuf_Probe7(uint8_t addr7, uint32_t timeout_ms);
Hw_Err Oled_Framebuf_InitMin(uint8_t addr7);

void Oled_Framebuf_Clear(uint8_t value);
void Oled_Framebuf_SetPixel(uint8_t x, uint8_t y);
void Oled_Framebuf_SetByte(uint8_t page, uint8_t col, uint8_t value);
Hw_Err Oled_Framebuf_Flush(void);

#endif
