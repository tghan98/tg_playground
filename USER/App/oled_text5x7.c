#include "oled_text5x7.h"
#include "oled_framebuf.h"
#include <stddef.h>

static const uint8_t *font5x7_get(char ch);
static void draw_char_5x7(uint8_t x, uint8_t y, char ch);

void Oled_Text5x7_DrawString(uint8_t x, uint8_t y, const char *text)
{
  if (text == NULL)
  {
    return;
  }

  uint8_t cursor_x = x;
  for (size_t index = 0; text[index] != '\0'; index++)
  {
    draw_char_5x7(cursor_x, y, text[index]);

    if ((uint16_t)cursor_x + 6u >= 255u)
    {
      break;
    }
    cursor_x = (uint8_t)(cursor_x + 6u);
  }
}

static void draw_char_5x7(uint8_t x, uint8_t y, char ch)
{
  const uint8_t *glyph = font5x7_get(ch);
  if (glyph == NULL)
  {
    return;
  }

  for (uint8_t col = 0; col < 5u; col++)
  {
    uint8_t bits = glyph[col];
    for (uint8_t row = 0; row < 7u; row++)
    {
      if ((bits & (uint8_t)(1u << row)) != 0u)
      {
        Oled_Framebuf_SetPixel((uint8_t)(x + col), (uint8_t)(y + row));
      }
    }
  }
}

static const uint8_t *font5x7_get(char ch)
{
  // Minimal font set for bring-up demos and simple UI strings.
  static const uint8_t space[5] = {0x00u, 0x00u, 0x00u, 0x00u, 0x00u};
  static const uint8_t qmark[5] = {0x02u, 0x01u, 0x59u, 0x06u, 0x00u};
  static const uint8_t colon[5] = {0x00u, 0x36u, 0x36u, 0x00u, 0x00u};

  static const uint8_t zero_[5]  = {0x3Eu, 0x51u, 0x49u, 0x45u, 0x3Eu};
  static const uint8_t one_[5]   = {0x00u, 0x42u, 0x7Fu, 0x40u, 0x00u};
  static const uint8_t two_[5]   = {0x42u, 0x61u, 0x51u, 0x49u, 0x46u};
  static const uint8_t three_[5] = {0x21u, 0x41u, 0x45u, 0x4Bu, 0x31u};
  static const uint8_t four_[5]  = {0x18u, 0x14u, 0x12u, 0x7Fu, 0x10u};
  static const uint8_t five_[5]  = {0x27u, 0x45u, 0x45u, 0x45u, 0x39u};
  static const uint8_t six_[5]   = {0x3Cu, 0x4Au, 0x49u, 0x49u, 0x30u};
  static const uint8_t seven_[5] = {0x01u, 0x71u, 0x09u, 0x05u, 0x03u};
  static const uint8_t eight_[5] = {0x36u, 0x49u, 0x49u, 0x49u, 0x36u};
  static const uint8_t nine_[5]  = {0x06u, 0x49u, 0x49u, 0x29u, 0x1Eu};

  static const uint8_t S_[5] = {0x46u, 0x49u, 0x49u, 0x49u, 0x31u};
  static const uint8_t O_[5] = {0x3Eu, 0x41u, 0x41u, 0x41u, 0x3Eu};
  static const uint8_t L_[5] = {0x7Fu, 0x40u, 0x40u, 0x40u, 0x40u};
  static const uint8_t E_[5] = {0x7Fu, 0x49u, 0x49u, 0x49u, 0x41u};
  static const uint8_t D_[5] = {0x7Fu, 0x41u, 0x41u, 0x22u, 0x1Cu};
  static const uint8_t K_[5] = {0x7Fu, 0x08u, 0x14u, 0x22u, 0x41u};

  if (ch == ' ')
  {
    return space;
  }

  switch (ch)
  {
    case '?': return qmark;
    case ':': return colon;

    case '0': return zero_;
    case '1': return one_;
    case '2': return two_;
    case '3': return three_;
    case '4': return four_;
    case '5': return five_;
    case '6': return six_;
    case '7': return seven_;
    case '8': return eight_;
    case '9': return nine_;

    case 'S': return S_;
    case 'O': return O_;
    case 'L': return L_;
    case 'E': return E_;
    case 'D': return D_;
    case 'K': return K_;

    default: break;
  }

  return qmark;
}

