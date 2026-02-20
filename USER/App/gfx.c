#include "gfx.h"

#include "oled_framebuf.h"
#include "oled_text5x7.h"

void Gfx_Clear(void)
{
  Oled_Framebuf_Clear(0x00u);
}

void Gfx_DrawPixel(uint8_t x, uint8_t y)
{
  Oled_Framebuf_SetPixel(x, y);
}

void Gfx_DrawHLine(uint8_t x, uint8_t y, uint8_t w)
{
  for (uint8_t i = 0u; i < w; i++)
  {
    Oled_Framebuf_SetPixel((uint8_t)(x + i), y);
  }
}

void Gfx_DrawVLine(uint8_t x, uint8_t y, uint8_t h)
{
  for (uint8_t i = 0u; i < h; i++)
  {
    Oled_Framebuf_SetPixel(x, (uint8_t)(y + i));
  }
}

void Gfx_DrawRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h)
{
  if ((w == 0u) || (h == 0u))
  {
    return;
  }

  Gfx_DrawHLine(x, y, w);
  Gfx_DrawHLine(x, (uint8_t)(y + h - 1u), w);
  Gfx_DrawVLine(x, y, h);
  Gfx_DrawVLine((uint8_t)(x + w - 1u), y, h);
}

void Gfx_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h)
{
  for (uint8_t row = 0u; row < h; row++)
  {
    Gfx_DrawHLine(x, (uint8_t)(y + row), w);
  }
}

void Gfx_DrawText(uint8_t x, uint8_t y, const char *text)
{
  Oled_Text5x7_DrawString(x, y, text);
}
