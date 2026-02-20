#include "oled_app_core.h"
#include "oled_framebuf.h"

static uint8_t s_inited = 0u;
static Hw_Err s_status = HW_EOK_INIT;

// OLED 초기화: 장치 확인 → 최소 초기화 → 결과 저장
Hw_Err App_Oled_Init(void)
{
  // 이미 초기화(성공)되었으면 OK
  if ((s_inited != 0u) && HW_IS_OK(s_status))
  {
    return HW_EOK;
  }

  s_status = HW_EOK;

  // OLED 장치 존재 확인
  Hw_Err err = Oled_Framebuf_Probe7(APP_OLED_ADDR7, 500);
  if (HW_IS_ERR(err))
  {
    s_status = err;
    s_inited = 0u;
    return s_status;
  }

  // OLED 초기화
  err = Oled_Framebuf_InitMin(APP_OLED_ADDR7);
  if (HW_IS_ERR(err))
  {
    s_status = err;
    s_inited = 0u;
    return s_status;
  }

  s_status = HW_EOK;
  s_inited = 1u;
  return HW_EOK;
}

// OLED 사용 가능 여부 확인 (초기화 성공 여부)
uint8_t App_Oled_IsReady(void)
{
  return (s_inited != 0u) && HW_IS_OK(s_status);
}
