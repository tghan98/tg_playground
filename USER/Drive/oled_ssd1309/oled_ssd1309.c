#include "oled_ssd1309.h"
#include "User_HAL_Drv.h"
#include <string.h>


static uint8_t s_oled_addr7 = 0x3Cu;        // 현재 OLED의 7-bit I2C 주소(기본 0x3C)

// SSD1309 프로토콜에서 쓰는 제어 바이트
#define OLED_CMD_CONTROL_BYTE     0x00u     // 0x00: 다음 바이트는 "명령"
#define OLED_DATA_CONTROL_BYTE    0x40u     // 0x40: 다음 바이트들은 "픽셀 데이터"
#define OLED_MAX_CHUNK_SIZE       16u      // 한 번에 전송할 최대 데이터 크기

// 내부용: 픽셀 데이터 chunk 전송
static Hw_Err oled_send_chunk(const uint8_t *data_chunk, uint16_t chunk_size, uint16_t offset_low8);

Hw_Err Oled_Ssd1309_Probe7(uint8_t addr7, uint32_t timeout_ms)
{
  // "장치 있나요?" 하고 물어보기
  Hw_Err err = Hw_I2C_IsDeviceReady(addr7, timeout_ms);
  if (HW_IS_OK(err))
  {
    return HW_EOK;
  }
  return HW_ERR(HW_MOD_OLED_SSD1309, OLED_SSD1309_E_PROBE_FAIL, (uint16_t)HW_ERR_INFO(err));
}

Hw_Err Oled_Ssd1309_WriteCmd(uint8_t cmd)
{
  uint8_t cmd_packet[2] = {OLED_CMD_CONTROL_BYTE, cmd};     // 0x00 = 명령 모드, 1바이트 명령 전송

  // I2C로 2바이트(제어+명령) 전송
  Hw_Err err = Hw_I2C_Master_Transmit(s_oled_addr7, cmd_packet, 2, 50);
  if (HW_IS_OK(err))
  {
    return HW_EOK;
  }

  uint16_t info = (uint16_t)(((uint16_t)cmd << 8) | (uint16_t)(HW_ERR_INFO(err) & 0xFFu));
  return HW_ERR(HW_MOD_OLED_SSD1309, OLED_SSD1309_E_CMD_TX_FAIL, info);
}

Hw_Err Oled_Ssd1309_WriteData(const uint8_t *data, uint16_t data_len)
{
  uint16_t offset = 0;                         // 현재 전송 위치

  while (offset < data_len)
  {
    // 남은 데이터 크기 계산
    uint16_t chunk_size = (uint16_t)(data_len - offset);    
    if (chunk_size > OLED_MAX_CHUNK_SIZE)
    {
      chunk_size = OLED_MAX_CHUNK_SIZE;       // 16개보다 많으면 16개만 전송
    }
    // 현재 위치부터 chunk_size 만큼 전송
    Hw_Err err = oled_send_chunk(&data[offset], chunk_size, (uint16_t)(offset & 0xFFu));
    if (HW_IS_ERR(err))
    {
      return err;
    }
    offset = (uint16_t)(offset + chunk_size);     // 다음 청크 위치로 이동
  }

  return HW_EOK;
}

Hw_Err Oled_Ssd1309_InitMin(uint8_t addr7)
{
  // 사용할 OLED 7-bit 주소 저장
  s_oled_addr7 = addr7;

  // SSD1309 기본 초기화 시퀀스(128x64, DC-DC 사용)
  // 실패하면 즉시 HW_ERROR 반환
  const uint8_t init_cmds[] =
  {
    0xAE, // Display OFF
    0xD5, // Set display clock
    0x80,
    0xA8, // Multiplex ratio
    0x3F, // 1/64 (128x64)
    0xD3, // Display offset
    0x00,
    0x40, // Start line = 0
    0xAD, // DC-DC control (SSD1309)
    0x8B, // DC-DC enable
    0xA1, // Segment remap
    0xC8, // COM scan direction
    0xDA, // COM pins
    0x12,
    0x81, // Contrast
    0x8F,
    0xD9, // Pre-charge
    0xF1,
    0xDB, // VCOMH
    0x40,
    0xA4, // Resume display
    0xA6, // Normal display
    0xAF, // Display ON
  };

  for (uint16_t i = 0; i < (uint16_t)(sizeof(init_cmds) / sizeof(init_cmds[0])); i++)
  {
    uint8_t cmd = init_cmds[i];
    Hw_Err err = Oled_Ssd1309_WriteCmd(cmd);
    if (HW_IS_ERR(err))
    {
      uint16_t info = (uint16_t)(((uint16_t)cmd << 8) | (uint16_t)(HW_ERR_INFO(err) & 0xFFu));
      return HW_ERR(HW_MOD_OLED_SSD1309, OLED_SSD1309_E_INIT_CMD_FAIL, info);
    }
  }

  return HW_EOK;
}

static Hw_Err oled_send_chunk(const uint8_t *data_chunk, uint16_t chunk_size, uint16_t offset_low8)
{
  uint8_t data_packet[1u + OLED_MAX_CHUNK_SIZE];    // 0x40 = 데이터 모드, 이후 chunk_size 바이트를 픽셀 데이터로 전송
  data_packet[0] = OLED_DATA_CONTROL_BYTE;          // 첫 바이트는 "데이터 모드" 표시
  memcpy(&data_packet[1], data_chunk, chunk_size);  // 뒤에 실제 픽셀 데이터 복사

  // I2C로 전송(제어 1바이트 + 데이터 chunk_size 바이트)
  Hw_Err err = Hw_I2C_Master_Transmit(s_oled_addr7, data_packet, (uint16_t)(1u + chunk_size), 100);
  if (HW_IS_OK(err))
  {
    return HW_EOK;
  }

  uint16_t info = (uint16_t)(((offset_low8 & 0xFFu) << 8) | (uint16_t)(HW_ERR_INFO(err) & 0xFFu));
  return HW_ERR(HW_MOD_OLED_SSD1309, OLED_SSD1309_E_DATA_TX_FAIL, info);
}
