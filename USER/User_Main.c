#include "User_Main.h"

#include "main.h"

#include "oled_app_bringup.h"
#include "oled_app_core.h"
#include "button_app_task.h"
#include "app_game.h"
#include "oled_framebuf.h"
#include "User_HAL_Drv.h"

#include <stdio.h>

int32_t User_Main_Init(void)
{
  HAL_Delay(100);

  Hw_Err err = HW_EOK;
  for (uint8_t attempt = 0; attempt < 3u; attempt++)
  {
    err = App_Oled_Init();
    if (HW_IS_OK(err))
    {
      break;
    }

    char msg[96];
    (void)snprintf(msg, sizeof(msg),
                   "\r\n[OLED][ERR] init attempt %u: 0x%08lX (mod=%u code=%u info=0x%04X)\r\n",
                   (unsigned)(attempt + 1u),
                   (unsigned long)HW_ERR_RAW(err),
                   (unsigned)HW_ERR_MOD(err),
                   (unsigned)HW_ERR_CODE(err),
                   (unsigned)HW_ERR_INFO(err));
    Hw_Log(msg);

    Hw_DelayMs(50);
  }

  if (HW_IS_ERR(err))
  {
    Hw_Log("[OLED] disabled (init failed)\r\n");
    return -1;
  }

  App_OledBringup_Run();
  ButtonAppTask_Init();
  App_Game_Init();

  return 0;
}

int32_t User_Main_Run(void)
{
  static uint32_t s_next_frame_tick = 0u;
  uint32_t now = Hw_GetTickMs();

  ButtonAppTask_Step();
  App_Game_HandleButtonEvent(ButtonAppTask_PopEvent());

  if ((int32_t)(now - s_next_frame_tick) >= 0)
  {
    s_next_frame_tick = now + 33u;
    App_Game_Update(33u, now);
    App_Game_Render(now);
    (void)Oled_Framebuf_Flush();
  }

  return 0;
}
