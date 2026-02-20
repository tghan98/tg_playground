#include "button_app_task.h"

#include "User_HAL_Drv.h"

static Button_t s_button;
static uint8_t s_inited = 0u;
static uint32_t s_next_poll_ms = 0u;
static ButtonEvent_t s_pending_event = BUTTON_EVENT_NONE;

void ButtonAppTask_Init(void)
{
  Button_Init(&s_button, GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
  s_inited = 1u;
  s_next_poll_ms = Hw_GetTickMs();
  s_pending_event = BUTTON_EVENT_NONE;
}

void ButtonAppTask_Step(void)
{
  ButtonEvent_t event;
  uint32_t now;

  if (s_inited == 0u)
  {
    return;
  }

  now = Hw_GetTickMs();
  if ((int32_t)(now - s_next_poll_ms) < 0)
  {
    return;
  }
  s_next_poll_ms = now + BUTTON_APP_POLL_MS;

  event = Button_Update(&s_button);
  if ((event == BUTTON_EVENT_SHORT_PRESS) || (event == BUTTON_EVENT_LONG_PRESS))
  {
    s_pending_event = event;
  }
}

ButtonEvent_t ButtonAppTask_PopEvent(void)
{
  ButtonEvent_t out = s_pending_event;
  s_pending_event = BUTTON_EVENT_NONE;
  return out;
}