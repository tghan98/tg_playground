#include "oled_app_bringup.h"

#include <stdio.h>
#include <string.h>

#include "oled_app_core.h"
#include "oled_framebuf.h"
#include "User_HAL_Drv.h"

static void uart_print(const char *s);

void App_OledBringup_Run(void)
{
    char msg[48];

    // 시작 로그 출력
    uart_print("\r\n[OLED] bring-up start\r\n");

    // OLED 준비 상태 확인
    if (!App_Oled_IsReady())
    {
        uart_print("[OLED] not ready (init failed?)\r\n");
        return;
    }

    snprintf(msg, sizeof(msg), "[OLED] addr: 0x%02X\r\n", (unsigned)APP_OLED_ADDR7);
    uart_print(msg);

    // Demo A: 화면 지우기 → 전체 점등 → 체커보드
    Oled_Framebuf_Clear(0x00);
    Hw_Err err = Oled_Framebuf_Flush();
    if (HW_IS_ERR(err))
    {
        (void)snprintf(msg, sizeof(msg), "[OLED] flush failed: 0x%08lX\r\n", (unsigned long)HW_ERR_RAW(err));
        uart_print(msg);
        return;
    }
    Hw_DelayMs(800);

    Oled_Framebuf_Clear(0xFF);
    err = Oled_Framebuf_Flush();
    if (HW_IS_ERR(err))
    {
        (void)snprintf(msg, sizeof(msg), "[OLED] flush failed: 0x%08lX\r\n", (unsigned long)HW_ERR_RAW(err));
        uart_print(msg);
        return;
    }
    Hw_DelayMs(800);

    // 체커보드 패턴 (0xAA/0x55 교차)
    for (uint8_t page = 0; page < 8; page++)
    {
        for (uint8_t col = 0; col < 128; col++)
        {
            uint8_t sum = (uint8_t)(page + col);
            if ((sum % 2u) == 1u)
            {
                Oled_Framebuf_SetByte(page, col, 0xAAu);
            }
            else
            {
                Oled_Framebuf_SetByte(page, col, 0x55u);
            }
        }
    }

    err = Oled_Framebuf_Flush();
    if (HW_IS_ERR(err))
    {
        (void)snprintf(msg, sizeof(msg), "[OLED] flush failed: 0x%08lX\r\n", (unsigned long)HW_ERR_RAW(err));
        uart_print(msg);
        return;
    }
}

static void uart_print(const char *s)
{
    // UART 로그 출력
    Hw_Log(s);
}
