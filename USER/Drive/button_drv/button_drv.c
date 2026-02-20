#include "button_drv.h"

#include "User_HAL_Drv.h"

void Button_Init(Button_t *btn, GPIO_TypeDef *port, uint16_t pin, GPIO_PinState active_state)
{
  btn->port = port;
  btn->pin = pin;
  btn->active_state = active_state;
  btn->state = BUTTON_STATE_IDLE;
  btn->press_start_time = 0u;
  btn->debounce_start_time = 0u;
}

ButtonEvent_t Button_Update(Button_t *btn)
{
  ButtonEvent_t event = BUTTON_EVENT_NONE;
  GPIO_PinState pin_state = Hw_Gpio_ReadPin(btn->port, btn->pin);
  uint32_t now = Hw_GetTickMs();

  switch (btn->state)
  {
    case BUTTON_STATE_IDLE:
      if (pin_state == btn->active_state)
      {
        btn->state = BUTTON_STATE_DEBOUNCING;
        btn->debounce_start_time = now;
      }
      break;

    case BUTTON_STATE_DEBOUNCING:
      if ((now - btn->debounce_start_time) >= BUTTON_DEBOUNCE_TIME_MS)
      {
        if (pin_state == btn->active_state)
        {
          btn->state = BUTTON_STATE_PRESSED;
          btn->press_start_time = now;
        }
        else
        {
          btn->state = BUTTON_STATE_IDLE;
        }
      }
      break;

    case BUTTON_STATE_PRESSED:
      if (pin_state != btn->active_state)
      {
        uint32_t press_ms = now - btn->press_start_time;
        btn->state = BUTTON_STATE_IDLE;

        if (press_ms <= BUTTON_SHORT_MAX_MS)
        {
          event = BUTTON_EVENT_SHORT_PRESS;
        }
        else if (press_ms < BUTTON_LONG_MIN_MS)
        {
#if (BUTTON_AMBIGUOUS_AS_SHORT == 1u)
          event = BUTTON_EVENT_SHORT_PRESS;
#else
          event = BUTTON_EVENT_NONE;
#endif
        }
        else
        {
          event = BUTTON_EVENT_LONG_PRESS;
        }
      }
      else if ((now - btn->press_start_time) >= BUTTON_LONG_MIN_MS)
      {
        btn->state = BUTTON_STATE_LONG_PRESS_DETECTED;
        event = BUTTON_EVENT_LONG_PRESS;
      }
      break;

    case BUTTON_STATE_LONG_PRESS_DETECTED:
      if (pin_state != btn->active_state)
      {
        btn->state = BUTTON_STATE_IDLE;
        event = BUTTON_EVENT_RELEASE;
      }
      break;

    default:
      btn->state = BUTTON_STATE_IDLE;
      break;
  }

  return event;
}