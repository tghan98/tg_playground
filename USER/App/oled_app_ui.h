#ifndef OLED_APP_UI_H
#define OLED_APP_UI_H

#include <stddef.h>

// Set the single status line to be rendered by `oled_app_text_task`.
void Oled_AppUi_SetLine0(const char *text);

// Returns current status line (never NULL).
const char *Oled_AppUi_GetLine0(void);

#endif

