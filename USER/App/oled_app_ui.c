#include "oled_app_ui.h"

#include <string.h>

static char s_line0[32] = "OLED OK";

void Oled_AppUi_SetLine0(const char *text)
{
  if (text == NULL)
  {
    return;
  }

  (void)strncpy(s_line0, text, sizeof(s_line0) - 1u);
  s_line0[sizeof(s_line0) - 1u] = '\0';
}

const char *Oled_AppUi_GetLine0(void)
{
  return s_line0;
}
