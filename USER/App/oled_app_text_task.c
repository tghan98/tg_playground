#include "oled_app_text_task.h"
#include "oled_app_core.h"
#include "oled_app_ui.h"
#include "oled_framebuf.h"
#include "User_HAL_Drv.h"
#include "oled_text5x7.h"
#include <string.h>

#define OLED_TEXT_UPDATE_PERIOD_MS   200u

// 초기화 완료 여부와 다음 업데이트 시간
static uint8_t s_inited = 0;
static uint32_t s_next_update_tick = 0;

void App_OledTextTask_Init(void)
{
  // OLED가 준비되지 않았으면 중단
  if (!App_Oled_IsReady())
  {
    return;
  }

  // 준비 완료 표시 및 첫 업데이트 시간 저장
  s_inited = 1u;
  s_next_update_tick = Hw_GetTickMs();
}

void App_OledTextTask_Step(void)
{
  // 초기화 안 됐으면 아무것도 하지 않음
  if (!s_inited)
  {
    return;
  }

  // 200ms 주기 확인
  uint32_t now = Hw_GetTickMs();
  if ((int32_t)(now - s_next_update_tick) < 0)
  {
    return;
  }
  s_next_update_tick = now + OLED_TEXT_UPDATE_PERIOD_MS;

  // 화면 지우고 문자열 그린 뒤 전송
  Oled_Framebuf_Clear(0x00);
  Oled_Text5x7_DrawString(0, 0, Oled_AppUi_GetLine0());
  (void)Oled_Framebuf_Flush();
}
