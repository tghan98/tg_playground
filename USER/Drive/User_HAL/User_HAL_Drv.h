#ifndef USER_HAL_DRV_H
#define USER_HAL_DRV_H

#include "stm32l0xx_hal.h"  // STM32 HAL 라이브러리
#include <stdint.h>         // uint8_t, uint32_t 등

//==============================================================================
// 에러 코드: 32비트로 3가지 정보 저장
//   [31:24] mod  - 어디서? (모듈 ID)
//   [23:16] code - 뭘?    (에러 종류)
//   [15:0]  info - 왜?    (상세 원인)
// 예: HW_ERR(2, 2, 2) → OLED팀이 / I2C송신 중 / 타임아웃
//==============================================================================

// 32비트를 3개 필드로 나눔 (비트필드)
typedef struct
{
  uint32_t info : 16;   // 상세 원인
  uint32_t code : 8;    // 에러 종류
  uint32_t mod : 8;     // 모듈 ID
} Hw_Err_Fields;

// 같은 데이터를 2가지 방식으로 접근 (union)
typedef union
{
  uint32_t raw;        // 32비트 전체 값 (0 = 성공)
  Hw_Err_Fields bits;  // 32비트를 3개 필드로 분할
} Hw_Err;

// 정적 초기화용 (컴파일 시점)
#define HW_EOK_INIT {0u}

// 32비트 숫자 → Hw_Err 변환
static inline Hw_Err Hw_Err_FromRaw(uint32_t raw)
{
  Hw_Err err = HW_EOK_INIT;
  err.raw = raw;
  return err;
}

// 성공 상태 (에러 없음)
#define HW_EOK (Hw_Err_FromRaw(0u))

// Hw_Err → 32비트 숫자 추출
static inline uint32_t HW_ERR_RAW(Hw_Err err)
{
  return err.raw;
}

// 에러 생성: 3개 값 → 1개 에러
static inline Hw_Err HW_ERR(uint8_t mod, uint8_t code, uint16_t info16)
{
  Hw_Err err = HW_EOK_INIT;
  err.bits.mod = mod;      // 어디서
  err.bits.code = code;    // 뭘실패
  err.bits.info = info16;  // 왜
  return err;
}

// 에러 분석 함수들
static inline uint8_t HW_ERR_MOD(Hw_Err err)   // 모듈 ID 추출
{
  return err.bits.mod;
}

static inline uint8_t HW_ERR_CODE(Hw_Err err)  // 에러 종류 추출
{
  return err.bits.code;
}

static inline uint16_t HW_ERR_INFO(Hw_Err err) // 상세 원인 추출
{
  return err.bits.info;
}

static inline uint8_t HW_IS_OK(Hw_Err err)     // 성공 확인 (0?)
{
  return (uint8_t)(err.raw == 0u);
}

static inline uint8_t HW_IS_ERR(Hw_Err err)    // 에러 확인 (!0?)
{
  return (uint8_t)(err.raw != 0u);
}

// 모듈 ID (어디서?)
typedef enum
{
  HW_MOD_USER_HAL      = 1u,  // 기본 하드웨어
  HW_MOD_OLED_SSD1309  = 2u,  // OLED 드라이버
  HW_MOD_OLED_FRAMEBUF = 3u,  // OLED 프레임버퍼
  HW_MOD_OLED_APP      = 4u,  // OLED 앱
} Hw_ModId;

// USER_HAL 에러 코드 (뭘?)
typedef enum
{
  HW_USER_HAL_E_I2C_IS_READY = 1u,  // I2C 장치 준비 확인 실패
  HW_USER_HAL_E_I2C_TX       = 2u,  // I2C 송신 실패
} Hw_UserHal_ErrCode;

// I2C 상세 원인 (왜?)
typedef enum
{
  HW_I2C_CAUSE_UNKNOWN = 0u,  // 알 수 없음
  HW_I2C_CAUSE_BUSY    = 1u,  // 버스 사용 중
  HW_I2C_CAUSE_TIMEOUT = 2u,  // 응답 없음
  HW_I2C_CAUSE_NACK    = 3u,  // 상대방 거부
  HW_I2C_CAUSE_BERR    = 4u,  // 버스 에러
  HW_I2C_CAUSE_ARLO    = 5u,  // 신호 충돌
  HW_I2C_CAUSE_OVR     = 6u,  // 오버플로우
  HW_I2C_CAUSE_DMA     = 7u,  // DMA 에러
} Hw_I2cCause;

// I2C 통신 (구현: User_HAL_Drv.c)
Hw_Err Hw_I2C_IsDeviceReady(uint8_t addr7, uint32_t timeout_ms);   // 장치 준비 확인
Hw_Err Hw_I2C_Master_Transmit(uint8_t addr7, const uint8_t *data, uint16_t len, uint32_t timeout_ms);  // 데이터 송신

// 시간 함수
void Hw_DelayMs(uint32_t ms);      // ms만큼 대기
uint32_t Hw_GetTickMs(void);       // 시스템 경과 시간(ms)

// GPIO 함수
GPIO_PinState Hw_Gpio_ReadPin(GPIO_TypeDef *port, uint16_t pin);  // 핀 상태 읽기

// 디버깅
void Hw_Log(const char *s);        // 로그 출력

#endif
