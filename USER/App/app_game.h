#ifndef APP_GAME_H
#define APP_GAME_H

#include <stdint.h>
#include "button_drv.h"

typedef enum
{
  GAME_STATE_MENU = 0,
  GAME_STATE_PLAY,
  GAME_STATE_RESULT,
} GameState_t;

void App_Game_Init(void);
void App_Game_HandleButtonEvent(ButtonEvent_t event);
void App_Game_Update(uint32_t dt_ms, uint32_t now_ms);
void App_Game_Render(uint32_t now_ms);

#endif
