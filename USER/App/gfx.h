#ifndef GFX_H
#define GFX_H

#include <stdint.h>

void Gfx_Clear(void);
void Gfx_DrawPixel(uint8_t x, uint8_t y);
void Gfx_DrawHLine(uint8_t x, uint8_t y, uint8_t w);
void Gfx_DrawVLine(uint8_t x, uint8_t y, uint8_t h);
void Gfx_DrawRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h);
void Gfx_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h);
void Gfx_DrawText(uint8_t x, uint8_t y, const char *text);

#endif
