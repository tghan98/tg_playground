#include "oled_text5x7.h"

#include "oled_framebuf.h"

#include <stddef.h>

static const uint8_t *font5x7_get(char ch);
static void draw_char_5x7(uint8_t x, uint8_t y, char ch);

void Oled_Text5x7_DrawString(uint8_t x, uint8_t y, const char *text)
{
  uint8_t cursor_x = x;

  if (text == NULL)
  {
    return;
  }

  for (size_t i = 0u; text[i] != '\0'; i++)
  {
    draw_char_5x7(cursor_x, y, text[i]);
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

  for (uint8_t col = 0u; col < 5u; col++)
  {
    uint8_t bits = glyph[col];
    for (uint8_t row = 0u; row < 7u; row++)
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
  static const uint8_t glyph_space[5] = {0x00u, 0x00u, 0x00u, 0x00u, 0x00u};
  static const uint8_t glyph_excl[5]  = {0x00u, 0x00u, 0x5Fu, 0x00u, 0x00u};
  static const uint8_t glyph_plus[5]  = {0x08u, 0x08u, 0x3Eu, 0x08u, 0x08u};
  static const uint8_t glyph_minus[5] = {0x08u, 0x08u, 0x08u, 0x08u, 0x08u};
  static const uint8_t glyph_colon[5] = {0x00u, 0x36u, 0x36u, 0x00u, 0x00u};
  static const uint8_t glyph_slash[5] = {0x20u, 0x10u, 0x08u, 0x04u, 0x02u};
  static const uint8_t glyph_qmark[5] = {0x02u, 0x01u, 0x51u, 0x09u, 0x06u};

  static const uint8_t glyph_0[5] = {0x3Eu, 0x51u, 0x49u, 0x45u, 0x3Eu};
  static const uint8_t glyph_1[5] = {0x00u, 0x42u, 0x7Fu, 0x40u, 0x00u};
  static const uint8_t glyph_2[5] = {0x42u, 0x61u, 0x51u, 0x49u, 0x46u};
  static const uint8_t glyph_3[5] = {0x21u, 0x41u, 0x45u, 0x4Bu, 0x31u};
  static const uint8_t glyph_4[5] = {0x18u, 0x14u, 0x12u, 0x7Fu, 0x10u};
  static const uint8_t glyph_5[5] = {0x27u, 0x45u, 0x45u, 0x45u, 0x39u};
  static const uint8_t glyph_6[5] = {0x3Cu, 0x4Au, 0x49u, 0x49u, 0x30u};
  static const uint8_t glyph_7[5] = {0x01u, 0x71u, 0x09u, 0x05u, 0x03u};
  static const uint8_t glyph_8[5] = {0x36u, 0x49u, 0x49u, 0x49u, 0x36u};
  static const uint8_t glyph_9[5] = {0x06u, 0x49u, 0x49u, 0x29u, 0x1Eu};

  static const uint8_t glyph_A[5] = {0x7Eu, 0x11u, 0x11u, 0x11u, 0x7Eu};
  static const uint8_t glyph_B[5] = {0x7Fu, 0x49u, 0x49u, 0x49u, 0x36u};
  static const uint8_t glyph_C[5] = {0x3Eu, 0x41u, 0x41u, 0x41u, 0x22u};
  static const uint8_t glyph_D[5] = {0x7Fu, 0x41u, 0x41u, 0x22u, 0x1Cu};
  static const uint8_t glyph_E[5] = {0x7Fu, 0x49u, 0x49u, 0x49u, 0x41u};
  static const uint8_t glyph_F[5] = {0x7Fu, 0x09u, 0x09u, 0x09u, 0x01u};
  static const uint8_t glyph_G[5] = {0x3Eu, 0x41u, 0x49u, 0x49u, 0x7Au};
  static const uint8_t glyph_H[5] = {0x7Fu, 0x08u, 0x08u, 0x08u, 0x7Fu};
  static const uint8_t glyph_I[5] = {0x00u, 0x41u, 0x7Fu, 0x41u, 0x00u};
  static const uint8_t glyph_J[5] = {0x20u, 0x40u, 0x41u, 0x3Fu, 0x01u};
  static const uint8_t glyph_K[5] = {0x7Fu, 0x08u, 0x14u, 0x22u, 0x41u};
  static const uint8_t glyph_L[5] = {0x7Fu, 0x40u, 0x40u, 0x40u, 0x40u};
  static const uint8_t glyph_M[5] = {0x7Fu, 0x02u, 0x0Cu, 0x02u, 0x7Fu};
  static const uint8_t glyph_N[5] = {0x7Fu, 0x04u, 0x08u, 0x10u, 0x7Fu};
  static const uint8_t glyph_O[5] = {0x3Eu, 0x41u, 0x41u, 0x41u, 0x3Eu};
  static const uint8_t glyph_P[5] = {0x7Fu, 0x09u, 0x09u, 0x09u, 0x06u};
  static const uint8_t glyph_Q[5] = {0x3Eu, 0x41u, 0x51u, 0x21u, 0x5Eu};
  static const uint8_t glyph_R[5] = {0x7Fu, 0x09u, 0x19u, 0x29u, 0x46u};
  static const uint8_t glyph_S[5] = {0x46u, 0x49u, 0x49u, 0x49u, 0x31u};
  static const uint8_t glyph_T[5] = {0x01u, 0x01u, 0x7Fu, 0x01u, 0x01u};
  static const uint8_t glyph_U[5] = {0x3Fu, 0x40u, 0x40u, 0x40u, 0x3Fu};
  static const uint8_t glyph_V[5] = {0x1Fu, 0x20u, 0x40u, 0x20u, 0x1Fu};
  static const uint8_t glyph_W[5] = {0x3Fu, 0x40u, 0x38u, 0x40u, 0x3Fu};
  static const uint8_t glyph_X[5] = {0x63u, 0x14u, 0x08u, 0x14u, 0x63u};
  static const uint8_t glyph_Y[5] = {0x03u, 0x04u, 0x78u, 0x04u, 0x03u};
  static const uint8_t glyph_Z[5] = {0x61u, 0x51u, 0x49u, 0x45u, 0x43u};

  if ((ch >= 'a') && (ch <= 'z'))
  {
    ch = (char)(ch - ('a' - 'A'));
  }

  switch (ch)
  {
    case ' ': return glyph_space;
    case '!': return glyph_excl;
    case '+': return glyph_plus;
    case '-': return glyph_minus;
    case ':': return glyph_colon;
    case '/': return glyph_slash;
    case '?': return glyph_qmark;

    case '0': return glyph_0;
    case '1': return glyph_1;
    case '2': return glyph_2;
    case '3': return glyph_3;
    case '4': return glyph_4;
    case '5': return glyph_5;
    case '6': return glyph_6;
    case '7': return glyph_7;
    case '8': return glyph_8;
    case '9': return glyph_9;

    case 'A': return glyph_A;
    case 'B': return glyph_B;
    case 'C': return glyph_C;
    case 'D': return glyph_D;
    case 'E': return glyph_E;
    case 'F': return glyph_F;
    case 'G': return glyph_G;
    case 'H': return glyph_H;
    case 'I': return glyph_I;
    case 'J': return glyph_J;
    case 'K': return glyph_K;
    case 'L': return glyph_L;
    case 'M': return glyph_M;
    case 'N': return glyph_N;
    case 'O': return glyph_O;
    case 'P': return glyph_P;
    case 'Q': return glyph_Q;
    case 'R': return glyph_R;
    case 'S': return glyph_S;
    case 'T': return glyph_T;
    case 'U': return glyph_U;
    case 'V': return glyph_V;
    case 'W': return glyph_W;
    case 'X': return glyph_X;
    case 'Y': return glyph_Y;
    case 'Z': return glyph_Z;

    default:
      return glyph_qmark;
  }
}