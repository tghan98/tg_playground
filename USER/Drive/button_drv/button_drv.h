#ifndef BUTTON_DRV_H
#define BUTTON_DRV_H

#include "main.h"

#define BUTTON_DEBOUNCE_TIME_MS      30u
#define BUTTON_SHORT_MAX_MS          500u
#define BUTTON_LONG_MIN_MS           800u
#define BUTTON_AMBIGUOUS_AS_SHORT    1u

typedef enum
{
  BUTTON_EVENT_NONE = 0,
  BUTTON_EVENT_SHORT_PRESS,
  BUTTON_EVENT_LONG_PRESS,
  BUTTON_EVENT_RELEASE,
} ButtonEvent_t;

typedef enum
{
  BUTTON_STATE_IDLE = 0,
  BUTTON_STATE_DEBOUNCING,
  BUTTON_STATE_PRESSED,
  BUTTON_STATE_LONG_PRESS_DETECTED,
} ButtonState_t;

typedef struct
{
  GPIO_TypeDef *port;
  uint16_t pin;
  ButtonState_t state;
  uint32_t press_start_time;
  uint32_t debounce_start_time;
  GPIO_PinState active_state;
} Button_t;

void Button_Init(Button_t *btn, GPIO_TypeDef *port, uint16_t pin, GPIO_PinState active_state);
ButtonEvent_t Button_Update(Button_t *btn);

#endif