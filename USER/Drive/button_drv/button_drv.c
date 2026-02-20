/**
 * @file button_drv.c
 * @brief GPIO 버튼 드라이버 구현
 */

#include "button_drv.h"
#include "User_HAL_Drv.h"

//=============================================================================
// 초기화 함수
//=============================================================================

/**
 * @brief 버튼 객체를 초기 상태로 설정
 * @param btn 초기화할 버튼 객체 포인터
 * @param port GPIO 포트 (GPIOB)
 * @param pin GPIO 핀 번호 (GPIO_PIN_0)
 * @param active_state 눌렸을 때 핀 상태 (GPIO_PIN_RESET = Active-Low)
 */
void Button_Init(Button_t* btn, GPIO_TypeDef* port, uint16_t pin, GPIO_PinState active_state)
{
  // GPIO 정보 저장
  btn->port = port;
  btn->pin = pin;
  btn->active_state = active_state;
  
  // 상태 초기화
  btn->state = BUTTON_STATE_IDLE;
  
  // 시간 정보 초기화
  btn->press_start_time = 0u;
  btn->debounce_start_time = 0u;
}

//=============================================================================
// 업데이트 함수 - State Machine 구현
//=============================================================================

/**
 * @brief 버튼 상태를 업데이트하고 발생한 이벤트 반환
 * @param btn 버튼 객체 포인터
 * @return 발생한 이벤트 (NONE, SHORT_PRESS, LONG_PRESS, RELEASE)
 * @note 주기적으로 호출해야 함 (예: 20ms마다)
 */
ButtonEvent_t Button_Update(Button_t* btn)
{
  ButtonEvent_t event = BUTTON_EVENT_NONE;
  
  // 1. 현재 버튼 핀의 물리적 상태 읽기 (HIGH or LOW)
  GPIO_PinState current_pin_state = Hw_Gpio_ReadPin(btn->port, btn->pin);
  
  // 2. State Machine - 현재 상태에 따라 동작 분기
  switch (btn->state)
  {
    //-------------------------------------------------------------------------
    case BUTTON_STATE_IDLE:  // 대기 상태
      // 버튼이 눌렸는지 확인 (핀 상태가 active_state와 같으면 눌린 것)
      if (current_pin_state == btn->active_state)
      {
        // 눌렸다! → 디바운싱 시작
        btn->state = BUTTON_STATE_DEBOUNCING;
        btn->debounce_start_time = Hw_GetTickMs();  // 현재 시각 저장
      }
      break;
    
    //-------------------------------------------------------------------------
    case BUTTON_STATE_DEBOUNCING:  // 디바운싱 중 (채터링 확인)
      // 100ms 경과했는지 확인
      if ((Hw_GetTickMs() - btn->debounce_start_time) >= BUTTON_DEBOUNCE_TIME_MS)
      {
        // 100ms 후에도 여전히 눌려있으면 → 진짜 눌림으로 판정
        if (current_pin_state == btn->active_state)
        {
          btn->state = BUTTON_STATE_PRESSED;
          btn->press_start_time = Hw_GetTickMs();  // 눌림 시작 시각 기록
        }
        else  // 100ms 후 떼져있으면 → 오작동(채터링)이었음
        {
          btn->state = BUTTON_STATE_IDLE;  // 다시 대기로
        }
      }
      break;
    
    //-------------------------------------------------------------------------
    case BUTTON_STATE_PRESSED:  // 눌림 상태 (숏/롱 프레스 판정 대기)
      // 버튼을 뗐는지 확인
      if (current_pin_state != btn->active_state)
      {
        // 1초 미만으로 눌렀다가 뗐다 → SHORT PRESS!
        btn->state = BUTTON_STATE_IDLE;
        event = BUTTON_EVENT_SHORT_PRESS;  // 짧게 누름 이벤트 발생
      }
      // 1초 이상 눌렀는지 확인
      else if ((Hw_GetTickMs() - btn->press_start_time) >= BUTTON_LONG_PRESS_TIME_MS)
      {
        // 1초 이상 누름 → LONG PRESS!
        btn->state = BUTTON_STATE_LONG_PRESS_DETECTED;
        event = BUTTON_EVENT_LONG_PRESS;  // 길게 누름 이벤트 발생
      }
      break;
    
    //-------------------------------------------------------------------------
    case BUTTON_STATE_LONG_PRESS_DETECTED:  // 롱 프레스 감지됨 (떼기 대기)
      // 버튼을 뗐는지 확인
      if (current_pin_state != btn->active_state)
      {
        // 롱 프레스 후 뗐다 → RELEASE!
        btn->state = BUTTON_STATE_IDLE;
        event = BUTTON_EVENT_RELEASE;  // 릴리즈 이벤트 발생
      }
      break;
    
    //-------------------------------------------------------------------------
    default:  // 비정상 상태 (안전장치)
      btn->state = BUTTON_STATE_IDLE;  // 강제로 IDLE로 복귀
      break;
  }
  
  return event;
}
