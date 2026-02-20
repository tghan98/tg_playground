/**
 * @file button_drv.h
 * @brief GPIO 버튼 드라이버 - Short/Long Press 감지
 *        State Machine 기반 디바운싱 및 이벤트 처리
 */

#ifndef BUTTON_DRV_H
#define BUTTON_DRV_H

#include "main.h"

//=============================================================================
//setting values
//=============================================================================
#define BUTTON_DEBOUNCE_TIME_MS    30u    // 디바운싱 시간 (ms)
#define BUTTON_LONG_PRESS_TIME_MS  1000u  // 롱 프레스 판정 시간 (ms)

//=============================================================================
// button event types
//=============================================================================
typedef enum
{
  BUTTON_EVENT_NONE,         // 이벤트 없음
  BUTTON_EVENT_SHORT_PRESS,  // 짧게 누름 감지
  BUTTON_EVENT_LONG_PRESS,   // 길게 누름 감지
  BUTTON_EVENT_RELEASE,      // 롱 프레스 후 떼기
} ButtonEvent_t;

//=============================================================================
// State Machine
//=============================================================================
typedef enum
{
  BUTTON_STATE_IDLE,                // 대기 상태
  BUTTON_STATE_DEBOUNCING,          // 디바운싱 중
  BUTTON_STATE_PRESSED,             // 눌림 상태 (롱 프레스 대기 중)
  BUTTON_STATE_LONG_PRESS_DETECTED, // 롱 프레스 감지됨
} ButtonState_t;

//=============================================================================
// button object structure
//=============================================================================
typedef struct
{
  GPIO_TypeDef*   port;              // GPIO port (e.g., GPIOB)
  uint16_t        pin;               // GPIO pin (e.g., GPIO_PIN_0)
  
  ButtonState_t   state;             // 현재 상태
  
  uint32_t        press_start_time;  // 버튼 눌림 시작 시각 (ms)
  uint32_t        debounce_start_time; // 디바운싱 시작 시각 (ms)
  
  GPIO_PinState   active_state;      // 눌렸을 때 핀 상태 (GPIO_PIN_RESET=Active-Low)
} Button_t;

//=============================================================================
// 함수 선언
//=============================================================================

/**
 * @brief 버튼 객체 초기화
 * @param btn 초기화할 버튼 객체 포인터
 * @param port GPIO 포트 (예: GPIOB)
 * @param pin GPIO 핀 번호 (예: GPIO_PIN_0)
 * @param active_state 눌렸을 때 핀 상태 (GPIO_PIN_RESET=Active-Low, GPIO_PIN_SET=Active-High)
 */
void Button_Init(Button_t* btn, GPIO_TypeDef* port, uint16_t pin, GPIO_PinState active_state);

/**
 * @brief 버튼 상태 업데이트 및 이벤트 반환
 * @param btn 업데이트할 버튼 객체 포인터
 * @return 발생한 이벤트 (ButtonEvent_t)
 * @note 주기적으로 호출해야 함 (예: 20ms마다)
 */
ButtonEvent_t Button_Update(Button_t* btn);

#endif // BUTTON_DRV_H
