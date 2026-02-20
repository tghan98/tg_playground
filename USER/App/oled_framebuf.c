#include "oled_framebuf.h"
#include "oled_ssd1309.h"

//==============================================================================
// Error info packing helpers (bitfield style)
//==============================================================================

// NOTE: This relies on IAR's bitfield layout where the first-declared field
// occupies the least-significant bits within the underlying integer type.
typedef union
{
  uint16_t raw;
  struct
  {
    uint16_t cause : 8;  // Hw_I2cCause (LSB)
    uint16_t context_byte : 8;    // (MSB): page or sub-module id
  } bits;
} Oled_Framebuf_Info_ContextCause;

static uint8_t i2c_cause_from_err(Hw_Err err)
{
  // USER_HAL은 info에 cause가 직접 들어있다.
  if (HW_ERR_MOD(err) == HW_MOD_USER_HAL)
  {
    return (uint8_t)HW_ERR_INFO(err);
  }

  // SSD1309은 info 하위 8비트에 cause를 넣는다.
  if (HW_ERR_MOD(err) == HW_MOD_OLED_SSD1309)
  {
    return (uint8_t)(HW_ERR_INFO(err) & 0xFFu);
  }

  return (uint8_t)HW_I2C_CAUSE_UNKNOWN;
}

static uint16_t submod_and_cause_info(Hw_Err err)
{
  Oled_Framebuf_Info_ContextCause info;
  info.raw = 0u;
  info.bits.context_byte = (uint8_t)HW_ERR_MOD(err);
  info.bits.cause = i2c_cause_from_err(err);
  return info.raw;
}

static uint16_t page_and_cause_info(uint8_t page, uint8_t cause)
{
  Oled_Framebuf_Info_ContextCause info;
  info.raw = 0u;
  info.bits.context_byte = page;
  info.bits.cause = cause;
  return info.raw;
}

/*
 * 프레임버퍼: 메모리 상의 화면 복사본
 * - 크기: 8 페이지 × 128 컬럼 = 1024 바이트
 * - static: 이 파일 내부에서만 접근 가능 (캡슐화)
 */
static uint8_t s_framebuffer[OLED_FRAMEBUF_PAGES][OLED_FRAMEBUF_WIDTH];

/*
 * OLED 디바이스 감지 (I2C 통신 테스트)
 * - addr7: 7비트 I2C 주소 (0x3C)
 * - timeout_ms: 응답 대기 시간 (ms)
 * - 반환: HW_OK = 연결 성공, HW_ERROR = 연결 실패
 */
Hw_Err Oled_Framebuf_Probe7(uint8_t addr7, uint32_t timeout_ms)
{
  Hw_Err err = Oled_Ssd1309_Probe7(addr7, timeout_ms);
  if (HW_IS_OK(err))
  {
    return HW_EOK;
  }
  return HW_ERR(HW_MOD_OLED_FRAMEBUF, OLED_FRAMEBUF_E_PROBE_FAIL, submod_and_cause_info(err));
}

/*
 * OLED 초기화 (최소 설정으로 화면 켜기)
 * - 27개 초기화 명령어를 OLED 칩에 전송
 * - 디스플레이 ON, 밝기 최대, 주소 모드 설정 등
 */
Hw_Err Oled_Framebuf_InitMin(uint8_t addr7)
{
  Hw_Err err = Oled_Ssd1309_InitMin(addr7);
  if (HW_IS_OK(err))
  {
    return HW_EOK;
  }
  return HW_ERR(HW_MOD_OLED_FRAMEBUF, OLED_FRAMEBUF_E_INIT_FAIL, submod_and_cause_info(err));
}

/*
 * 프레임버퍼 전체를 특정 값으로 채우기
 * - 주의: Flush()를 호출해야 실제 화면에 반영됨
 */
void Oled_Framebuf_Clear(uint8_t value)
{
  for (uint8_t page = 0; page < OLED_FRAMEBUF_PAGES; page++)  // 8개 페이지 순회
  {
    for (uint8_t col = 0; col < OLED_FRAMEBUF_WIDTH; col++)  // 128개 컬럼 순회
    {
      s_framebuffer[page][col] = value;  // 각 바이트를 value로 설정
    }
  }
}

/* 특정 좌표(x, y)의 픽셀 1개 켜기 */
void Oled_Framebuf_SetPixel(uint8_t x, uint8_t y)
{
  // 범위 검사: 화면 밖 좌표는 무시
  if ((x >= OLED_FRAMEBUF_WIDTH) || (y >= OLED_FRAMEBUF_HEIGHT))
  {
    return;
  }
  uint8_t page = (uint8_t)(y / 8u);           // 페이지 번호 계산 (예: y=9 → page=1)
  uint8_t bit_pos = (uint8_t)(y % 8u);        // 페이지 내 비트 위치 (예: y=9 → bit_pos=1)
  uint8_t bit_mask = (uint8_t)(1u << bit_pos); // bit_pos만큼 밀기 (예: bit_pos=1, 00000001 → 00000010)
  s_framebuffer[page][x] = (uint8_t)(s_framebuffer[page][x] | bit_mask);  // OR로 기존 픽셀 보존하며 새 픽셀 추가
}

/*
 * 특정 위치에 1바이트(수직 8픽셀) 직접 쓰기
 * - SetPixel과 차이: 1픽셀씩이 아닌 8픽셀 한번에 처리
 */
void Oled_Framebuf_SetByte(uint8_t page, uint8_t col, uint8_t value)
{
  // 범위 검사: 잘못된 페이지/컬럼 번호는 무시
  if ((page >= OLED_FRAMEBUF_PAGES) || (col >= OLED_FRAMEBUF_WIDTH))
  {
    return;
  }

  s_framebuffer[page][col] = value;  // 배열에 직접 대입
}

/*
 * 프레임버퍼 내용을 실제 OLED 하드웨어로 전송
 * - 메모리에 그린 내용을 화면에 표시하는 함수
 */
Hw_Err Oled_Framebuf_Flush(void)
{
  for (uint8_t page = 0; page < OLED_FRAMEBUF_PAGES; page++)  // 페이지 0~7 순회
  {
    // 1. 페이지로 이동 (0xB0=페이지0, 0xB1=페이지1, ...)
    Hw_Err err = Oled_Ssd1309_WriteCmd((uint8_t)(0xB0u | page));
    if (HW_IS_ERR(err))
    {
      return HW_ERR(HW_MOD_OLED_FRAMEBUF, OLED_FRAMEBUF_E_FLUSH_PAGE_CMD,
                    page_and_cause_info(page, i2c_cause_from_err(err)));
    }
    // 2. 하위 4비트 시작 주소 
    err = Oled_Ssd1309_WriteCmd(0x00u);
    if (HW_IS_ERR(err))
    {
      return HW_ERR(HW_MOD_OLED_FRAMEBUF, OLED_FRAMEBUF_E_FLUSH_COL_LO,
                    page_and_cause_info(page, i2c_cause_from_err(err)));
    }
    // 3. 상위 4비트 시작 주소
    err = Oled_Ssd1309_WriteCmd(0x10u);
    if (HW_IS_ERR(err))
    {
      return HW_ERR(HW_MOD_OLED_FRAMEBUF, OLED_FRAMEBUF_E_FLUSH_COL_HI,
                    page_and_cause_info(page, i2c_cause_from_err(err)));
    }

    // 4. 현재 페이지의 128바이트 데이터 전송
    err = Oled_Ssd1309_WriteData(s_framebuffer[page], OLED_FRAMEBUF_WIDTH);
    if (HW_IS_ERR(err))
    {
      return HW_ERR(HW_MOD_OLED_FRAMEBUF, OLED_FRAMEBUF_E_FLUSH_DATA,
                    page_and_cause_info(page, i2c_cause_from_err(err)));
    }
  }

  return HW_EOK;  // 모든 페이지 전송 성공
}
