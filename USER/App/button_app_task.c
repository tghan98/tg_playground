/**
 * @file button_app_task.c
 * @brief 버튼 이벤트를 UI 텍스트로 변환하는 애플리케이션 태스크
 *
 * 참고
 * - 이 모듈은 OLED를 직접 그리거나 Flush 하지 않습니다.
 * - `oled_app_ui` 상태만 갱신하며, 실제 렌더링은 `oled_app_text_task`가 합니다.
 */

#include "button_app_task.h"
#include "button_drv.h"
#include "oled_app_core.h"
#include "oled_app_ui.h"
#include <stdio.h>

static Button_t s_button;  // 버튼 객체

static uint32_t s_short_press_count = 0u;  // 숏 프레스 횟수
static uint32_t s_long_press_count = 0u;   // 롱 프레스 횟수

static uint8_t s_inited = 0u;  // 초기화 완료 표시

static char s_line0[32];  // UI 한 줄 버퍼

static void button_update_ui(void)
{
  // 예: "S:3 L:1" 형태로 문자열 생성
  (void)snprintf(s_line0, sizeof(s_line0), "S:%u L:%u",
                 (unsigned)s_short_press_count, (unsigned)s_long_press_count);
  Oled_AppUi_SetLine0(s_line0);
}

void ButtonAppTask_Init(void)
{
  // OLED가 준비 안 됐으면 아무것도 하지 않음
  if (!App_Oled_IsReady())
  {
    return;
  }

  // 기본 설정: GPIOB PB0, Active-Low
  Button_Init(&s_button, GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);

  s_short_press_count = 0u;
  s_long_press_count = 0u;

  s_inited = 1u;
  button_update_ui();
}

void ButtonAppTask_Step(void)
{
  // 초기화 안 됐으면 건너뜀
  if (!s_inited)
  {
    return;
  }

  ButtonEvent_t event = Button_Update(&s_button);  // 버튼 상태 읽기

  switch (event)
  {
    case BUTTON_EVENT_SHORT_PRESS:
      s_short_press_count++;
      button_update_ui();
      break;

    case BUTTON_EVENT_LONG_PRESS:
      s_long_press_count++;
      button_update_ui();
      break;

    default:
      break;
  }
}

