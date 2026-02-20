#include "User_HAL_Drv.h"
#include <string.h>

// HAL 핸들은 CubeMX가 생성한 코드에서 만들어진다.
extern I2C_HandleTypeDef hi2c1;
extern UART_HandleTypeDef huart2;

static Hw_I2cCause hw_i2c_cause_from_hal(HAL_StatusTypeDef status, uint32_t i2c_err);

Hw_Err Hw_I2C_IsDeviceReady(uint8_t addr7, uint32_t timeout_ms)
{
  // HAL은 8비트 주소를 기대하므로 7비트 주소를 1비트 왼쪽으로 민다.
  uint16_t devAddr8 = (uint16_t)(addr7 << 1);
  HAL_StatusTypeDef hal_status = HAL_I2C_IsDeviceReady(&hi2c1, devAddr8, 2, timeout_ms);
  if (hal_status == HAL_OK)
  {
    return HW_EOK;
  }

  // HAL 에러 정보를 프로젝트 에러 코드로 변환한다.
  uint32_t i2c_err = HAL_I2C_GetError(&hi2c1);
  Hw_I2cCause cause = hw_i2c_cause_from_hal(hal_status, i2c_err);
  return HW_ERR(HW_MOD_USER_HAL, HW_USER_HAL_E_I2C_IS_READY, (uint16_t)cause);
}

Hw_Err Hw_I2C_Master_Transmit(uint8_t addr7, const uint8_t *data, uint16_t len, uint32_t timeout_ms)
{
  // HAL로 블로킹 전송을 수행하며 데이터 버퍼는 변경하지 않는다.
  HAL_StatusTypeDef hal_status =
    HAL_I2C_Master_Transmit(&hi2c1, (uint16_t)(addr7 << 1), (uint8_t *)data, len, timeout_ms);
  if (hal_status == HAL_OK)
  {
    return HW_EOK;
  }

  // HAL 상태/플래그를 프로젝트의 에러 원인으로 매핑한다.
  uint32_t i2c_err = HAL_I2C_GetError(&hi2c1);
  Hw_I2cCause cause = hw_i2c_cause_from_hal(hal_status, i2c_err);
  return HW_ERR(HW_MOD_USER_HAL, HW_USER_HAL_E_I2C_TX, (uint16_t)cause);
}

void Hw_DelayMs(uint32_t ms)
{
  // HAL 틱을 기준으로 ms 지연을 준다.
  HAL_Delay(ms);
}

uint32_t Hw_GetTickMs(void)
{
  // 현재 시스템 틱(ms)을 반환한다.
  return HAL_GetTick();
}

GPIO_PinState Hw_Gpio_ReadPin(GPIO_TypeDef *port, uint16_t pin)
{
  // HAL을 통해 GPIO 핀 상태를 읽는다.
  return HAL_GPIO_ReadPin(port, pin);
}

void Hw_Log(const char *s)
{
  if (s == NULL)
  {
    return;
  }
  // 널 종료 문자열을 UART로 블로킹 전송한다.
  HAL_UART_Transmit(&huart2, (uint8_t*)s, (uint16_t)strlen(s), 200);
}

static Hw_I2cCause hw_i2c_cause_from_hal(HAL_StatusTypeDef status, uint32_t i2c_err)
{
  // 먼저 HAL의 일반 상태를 처리한다.
  if (status == HAL_TIMEOUT)
  {
    return HW_I2C_CAUSE_TIMEOUT;
  }

  if (status == HAL_BUSY)
  {
    return HW_I2C_CAUSE_BUSY;
  }

  // HAL_ERROR일 때 I2C 주변장치 에러 플래그를 매핑한다.
  if ((i2c_err & HAL_I2C_ERROR_AF) != 0u)
  {
    return HW_I2C_CAUSE_NACK;
  }
  if ((i2c_err & HAL_I2C_ERROR_BERR) != 0u)
  {
    return HW_I2C_CAUSE_BERR;
  }
  if ((i2c_err & HAL_I2C_ERROR_ARLO) != 0u)
  {
    return HW_I2C_CAUSE_ARLO;
  }
  if ((i2c_err & HAL_I2C_ERROR_OVR) != 0u)
  {
    return HW_I2C_CAUSE_OVR;
  }
  if ((i2c_err & HAL_I2C_ERROR_DMA) != 0u)
  {
    return HW_I2C_CAUSE_DMA;
  }
  if ((i2c_err & HAL_I2C_ERROR_TIMEOUT) != 0u)
  {
    return HW_I2C_CAUSE_TIMEOUT;
  }

  // 해당하는 플래그가 없으면 UNKNOWN으로 처리한다.
  return HW_I2C_CAUSE_UNKNOWN;
}
