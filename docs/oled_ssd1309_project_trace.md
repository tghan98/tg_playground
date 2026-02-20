# oled_ssd1309 / (IDDD_FW_FUNC_non_OS) 탐색 결과

## 0) 탐색 범위 / 결론

- `oled_ssd1309` 트리 전체를 스캔했습니다(디렉터리 포함 약 1200개 파일).
- 요청하신 `IDDD_FW_FUNC_non_OS`는 현재 워크스페이스(`oled_ssd1309`) 및 상위 폴더(`..\`) 재귀 탐색(Depth 4)에서 **발견되지 않았습니다**.
  - 경로를 별도로 주시면(예: `C:\...\IDDD_FW_FUNC_non_OS`) 동일한 방식으로 이어서 추적 문서를 확장하겠습니다.

---

## 1) 파일맵 (역할 1줄)

### 루트

- `oled_ssd1309.ioc` : STM32CubeMX 설정(칩/핀/클록/주변장치). I2C1/USART2/PB0 설정 근거.  
  - MCU: `STM32L073RZT3`, I2C1 Timing, 핀: PA9(SCL)/PA10(SDA), USART2: PA2/PA3, 버튼: PB0 (pull-up) (`oled_ssd1309.ioc:9`, `oled_ssd1309.ioc:45`, `oled_ssd1309.ioc:60`, `oled_ssd1309.ioc:65`, `oled_ssd1309.ioc:71` ~ `oled_ssd1309.ioc:75`)
- `Core/` : CubeMX 생성 코드(시스템 초기화, HAL 핸들, `main()`).
- `Drivers/` : ST CMSIS/HAL 드라이버(플랫폼 레이어).
- `EWARM/` : IAR Embedded Workbench 프로젝트 및 링크스크립트/스타트업.
- `USER/` : 사용자 애플리케이션/드라이버/하드웨어 추상화(HAL wrapper).

### EWARM (IAR 프로젝트)

- `EWARM/Project.eww` : 워크스페이스 엔트리(열면 `oled_ssd1309.ewp` 로딩).
- `EWARM/oled_ssd1309.ewp` : IAR 프로젝트(소스 포함/옵션).  
- `EWARM/startup_stm32l073xx.s` : 스타트업/벡터 테이블.
- `EWARM/stm32l073xx_flash.icf` / `EWARM/stm32l073xx_sram.icf` : 링커 설정(IAR ICF).
- `EWARM/oled_ssd1309/Obj|Exe|List|BrowseInfo` : 빌드 산출물/분석 파일(소스 아님, 생성물).

### Core (엔트리 포인트)

- `Core/Src/main.c` : HAL 초기화 및 `User_Main_Init()/User_Main_Run()` 호출(무한 루프) (`Core/Src/main.c:97`, `Core/Src/main.c:107`)

### USER (앱/드라이버)

**USER 엔트리**

- `USER/User_Main.c` : 앱 초기화/주기 실행(Bringup + Text task + Button task) (`USER/User_Main.c:14`, `USER/User_Main.c:19` ~ `USER/User_Main.c:21`, `USER/User_Main.c:28` ~ `USER/User_Main.c:29`)
- `USER/User_Main.h` : 위 함수 선언.

**USER/App (상위 로직)**

- `USER/App/oled_app_core.c` : OLED “초기화 성공 여부” 상태 머신(Probe → InitMin) (`USER/App/oled_app_core.c:19`, `USER/App/oled_app_core.c:26`)
- `USER/App/oled_app_bringup.c` : OLED bring-up 데모(전체 clear/패턴 작성 후 flush, UART 로그) (`USER/App/oled_app_bringup.c:30` ~ `USER/App/oled_app_bringup.c:36`, `USER/App/oled_app_bringup.c:47` ~ `USER/App/oled_app_bringup.c:68`)
- `USER/App/oled_app_text_task.c` : 200ms 주기로 문자열을 framebuffer에 렌더링 후 flush (`USER/App/oled_app_text_task.c:9`, `USER/App/oled_app_text_task.c:36` ~ `USER/App/oled_app_text_task.c:47`)
- `USER/App/oled_app_ui.c` : 표시할 1줄 텍스트 상태 저장(Get/Set).
- `USER/App/button_app_task.c` : 버튼 이벤트를 카운트하고 UI 텍스트(`S:x L:y`) 갱신 (`USER/App/button_app_task.c:41` ~ `USER/App/button_app_task.c:48`, `USER/App/button_app_task.c:58` ~ `USER/App/button_app_task.c:74`)
- `USER/App/oled_framebuf.c` : 128x64(8 pages) framebuffer + Flush(페이지 단위 전송) (`USER/App/oled_framebuf.c:80` ~ `USER/App/oled_framebuf.c:102`)
- `USER/App/oled_text5x7.c` : 5x7 폰트 렌더링(문자→픽셀) (`USER/App/oled_text5x7.c:8` ~ `USER/App/oled_text5x7.c:25`, `USER/App/oled_text5x7.c:41` ~ `USER/App/oled_text5x7.c:44`)

**USER/Drive (하위 드라이버/하드웨어)**

- `USER/Drive/oled_ssd1309/oled_ssd1309.c` : SSD1309 I2C 프로토콜(명령/데이터 control byte, init sequence, 데이터 chunk 전송) (`USER/Drive/oled_ssd1309/oled_ssd1309.c:22`, `USER/Drive/oled_ssd1309/oled_ssd1309.c:30`, `USER/Drive/oled_ssd1309/oled_ssd1309.c:54`)
- `USER/Drive/User_HAL/User_HAL_Drv.c` : HAL 의존 최소화 wrapper(`Hw_I2C_*`, `Hw_Log`, tick/delay) (`USER/Drive/User_HAL/User_HAL_Drv.c:9`, `USER/Drive/User_HAL/User_HAL_Drv.c:15`, `USER/Drive/User_HAL/User_HAL_Drv.c:35`)
- `USER/Drive/button_drv/button_drv.c` : 버튼 디바운스/롱프레스 상태머신(시간/핀 읽기 HAL wrapper 사용) (`USER/Drive/button_drv/button_drv.c:50`, `USER/Drive/button_drv/button_drv.c:69`, `USER/Drive/button_drv/button_drv.c:94`)

---

## 2) 모듈 의존성(레이어링)

아래는 “의존 방향(상위 → 하위)” 기준입니다.

1) **플랫폼 / 생성 코드**
- `Drivers/*` (CMSIS/HAL)  
- `Core/*` (CubeMX 생성, `hi2c1`, `huart2`, `main()`)

2) **HAL Wrapper (User HAL)**
- `USER/Drive/User_HAL/*`  
  - HAL 핸들 의존: `extern I2C_HandleTypeDef hi2c1; extern UART_HandleTypeDef huart2;` (`USER/Drive/User_HAL/User_HAL_Drv.c:4` ~ `USER/Drive/User_HAL/User_HAL_Drv.c:5`)

3) **디바이스/보드 드라이버**
- `USER/Drive/oled_ssd1309/*` → `User_HAL_Drv` (I2C 전송/ready 체크) (`USER/Drive/oled_ssd1309/oled_ssd1309.c:18`, `USER/Drive/oled_ssd1309/oled_ssd1309.c:26`, `USER/Drive/oled_ssd1309/oled_ssd1309.c:93`)
- `USER/Drive/button_drv/*` → `User_HAL_Drv` (GPIO read + tick) (`USER/Drive/button_drv/button_drv.c:50`, `USER/Drive/button_drv/button_drv.c:69`)

4) **미들웨어(버퍼/렌더링)**
- `USER/App/oled_framebuf.*` → `oled_ssd1309` (Probe/Init/WriteCmd/WriteData) (`USER/App/oled_framebuf.c:17`, `USER/App/oled_framebuf.c:27`, `USER/App/oled_framebuf.c:85`, `USER/App/oled_framebuf.c:101`)
- `USER/App/oled_text5x7.*` → `oled_framebuf` (픽셀 set) (`USER/App/oled_text5x7.c:43`)

5) **애플리케이션(유스케이스)**
- `USER/App/oled_app_core.*` → `oled_framebuf` (Probe/InitMin) (`USER/App/oled_app_core.c:19`, `USER/App/oled_app_core.c:26`)
- `USER/App/oled_app_text_task.*` → `oled_text5x7` + `oled_framebuf` + `oled_app_ui` (`USER/App/oled_app_text_task.c:44` ~ `USER/App/oled_app_text_task.c:47`)
- `USER/App/button_app_task.*` → `button_drv` + `oled_app_ui` (`USER/App/button_app_task.c:41` ~ `USER/App/button_app_task.c:48`, `USER/App/button_app_task.c:59`)
- `USER/App/oled_app_bringup.*` → `oled_framebuf` + `User_HAL_Drv` (UART log/delay) (`USER/App/oled_app_bringup.c:31`, `USER/App/oled_app_bringup.c:36`, `USER/App/oled_app_bringup.c:73`)

6) **앱 엔트리**
- `USER/User_Main.*` → `oled_app_*` + `button_app_task` (`USER/User_Main.c:14`, `USER/User_Main.c:19` ~ `USER/User_Main.c:21`)
- `Core/Src/main.c` → `User_Main_*` (`Core/Src/main.c:97`, `Core/Src/main.c:107`)

---

## 3) OLED 초기화 ~ 전송 데이터흐름(실제 호출 기준)

### 3.1 부팅/초기화 시퀀스(콜체인)

1. `main()`이 HAL/클록/주변장치를 초기화한 뒤 사용자 진입을 호출
- `Core/Src/main.c:93` ~ `Core/Src/main.c:95` : `MX_GPIO_Init(); MX_I2C1_Init(); MX_USART2_UART_Init();`
- `Core/Src/main.c:97` : `User_Main_Init();`

2. 사용자 초기화에서 OLED init → bringup → 텍스트태스크/버튼태스크 시작
- `USER/User_Main.c:14` : `App_Oled_Init()`
- `USER/User_Main.c:19` : `App_OledBringup_Run()`
- `USER/User_Main.c:20` : `App_OledTextTask_Init()`
- `USER/User_Main.c:21` : `ButtonAppTask_Init()`

3. OLED init 내부(“Probe → InitMin”)
- Probe: `USER/App/oled_app_core.c:19` → `Oled_Framebuf_Probe7(APP_OLED_ADDR7, 500)`
  - `USER/App/oled_framebuf.c:17` → `Oled_Ssd1309_Probe7(addr7, timeout_ms)`
  - `USER/Drive/oled_ssd1309/oled_ssd1309.c:18` → `Hw_I2C_IsDeviceReady(addr7, timeout_ms)`
  - `USER/Drive/User_HAL/User_HAL_Drv.c:12` → `HAL_I2C_IsDeviceReady(&hi2c1, devAddr8, ...)`
- InitMin: `USER/App/oled_app_core.c:26` → `Oled_Framebuf_InitMin(APP_OLED_ADDR7)`
  - `USER/App/oled_framebuf.c:27` → `Oled_Ssd1309_InitMin(addr7)`
  - `USER/Drive/oled_ssd1309/oled_ssd1309.c:59` ~ `USER/Drive/oled_ssd1309/oled_ssd1309.c:83` : SSD1309 init command sequence (`Oled_Ssd1309_WriteCmd(...)`)
  - `USER/Drive/oled_ssd1309/oled_ssd1309.c:26` → `Hw_I2C_Master_Transmit(...)`
  - `USER/Drive/User_HAL/User_HAL_Drv.c:17` → `HAL_I2C_Master_Transmit(&hi2c1, ...)`

### 3.2 화면 갱신(프레임버퍼 → 페이지 flush → I2C chunk 전송)

1. “그리기”는 framebuffer(RAM)를 갱신
- 전체 채우기: `Oled_Framebuf_Clear()` (`USER/App/oled_framebuf.c:36`)
- 픽셀/바이트 변경:
  - `Oled_Framebuf_SetPixel()` (`USER/App/oled_framebuf.c:48`)
  - `Oled_Framebuf_SetByte()` (`USER/App/oled_framebuf.c:65`)
- 문자열 렌더링은 픽셀 set으로 귀결:
  - `USER/App/oled_text5x7.c:18` → `draw_char_5x7(...)`
  - `USER/App/oled_text5x7.c:43` → `Oled_Framebuf_SetPixel(...)`

2. “전송”은 `Oled_Framebuf_Flush()`에서 수행(8 pages 반복)
- 페이지 셋업(명령 3개) + 데이터 128바이트 전송 (`USER/App/oled_framebuf.c:80` ~ `USER/App/oled_framebuf.c:102`)
  - 페이지 선택: `USER/App/oled_framebuf.c:85` → `Oled_Ssd1309_WriteCmd(0xB0|page)`
  - 컬럼 하위/상위 니블: `USER/App/oled_framebuf.c:90`, `USER/App/oled_framebuf.c:95`
  - 데이터 전송: `USER/App/oled_framebuf.c:101` → `Oled_Ssd1309_WriteData(s_framebuffer[page], 128)`

3. SSD1309 데이터 전송은 “control byte + payload”를 16바이트 단위로 분할 전송
- chunking 루프: `USER/Drive/oled_ssd1309/oled_ssd1309.c:33` ~ `USER/Drive/oled_ssd1309/oled_ssd1309.c:49`
- chunk 전송: `USER/Drive/oled_ssd1309/oled_ssd1309.c:86` ~ `USER/Drive/oled_ssd1309/oled_ssd1309.c:94`
  - control byte `0x40` + 최대 16바이트 payload → `Hw_I2C_Master_Transmit(...)` (`USER/Drive/oled_ssd1309/oled_ssd1309.c:93`)

### 3.3 런타임 주기 흐름(UI 업데이트 → 렌더링 → flush)

1. 메인 루프에서 주기적으로 Step 호출
- `Core/Src/main.c:107` → `User_Main_Run()`
- `USER/User_Main.c:28` → `App_OledTextTask_Step()`
- `USER/User_Main.c:29` → `ButtonAppTask_Step()`

2. 버튼 → UI 텍스트 갱신(그림은 그리지 않음)
- 버튼 드라이버: `USER/App/button_app_task.c:59` → `Button_Update(&s_button)`
- UI 라인 변경: `USER/App/button_app_task.c:29` → `Oled_AppUi_SetLine0(...)`

3. 텍스트 태스크가 주기적으로 UI 라인을 framebuffer에 렌더링하고 flush
- 주기 체크: `USER/App/oled_app_text_task.c:36` ~ `USER/App/oled_app_text_task.c:42`
- 렌더 + 전송: `USER/App/oled_app_text_task.c:44` ~ `USER/App/oled_app_text_task.c:47`
  - `Oled_Text5x7_DrawString(0,0, Oled_AppUi_GetLine0())`
  - `Oled_Framebuf_Flush()`

---

## 4) 빌드/실행 재현 절차(행동트리)

### 전제(하드웨어/설정)

- MCU: `STM32L073RZT3` (`oled_ssd1309.ioc:9`)
- I2C1 핀: `PA9=SCL`, `PA10=SDA` (`oled_ssd1309.ioc:45`, `oled_ssd1309.ioc:71`)
- USART2 핀: `PA2=TX`, `PA3=RX` (`oled_ssd1309.ioc:60`, `oled_ssd1309.ioc:65`)
- USART2 Baudrate: `115200` (`Core/Src/main.c:226`)
- 버튼 핀: `PB0` input pull-up (`oled_ssd1309.ioc:29`, `oled_ssd1309.ioc:72` ~ `oled_ssd1309.ioc:75`)
- OLED 주소(7-bit): `0x3C` (`USER/App/oled_app_core.h:7`)

### A) “IAR로 바로 빌드/다운로드” 경로 (권장)

1. IAR Embedded Workbench(ARM) 실행
2. 워크스페이스 열기: `EWARM/Project.eww`
3. 빌드 구성 선택(프로젝트에 정의된 구성): `oled_ssd1309` (`EWARM/oled_ssd1309.ewp:5`)
4. Build
5. 디버거/다운로더(ST-LINK 등) 연결 후 Download & Debug
6. 관찰
   - UART 로그: bring-up에서 `[OLED] bring-up start` 출력 (`USER/App/oled_app_bringup.c:17`)
   - OLED: bring-up에서 전체 clear → 전체 fill → 체커보드 패턴 출력 (`USER/App/oled_app_bringup.c:30` ~ `USER/App/oled_app_bringup.c:68`)
   - 버튼: PB0 short/long press 시 화면 텍스트가 `S:x L:y`로 갱신 (`USER/App/button_app_task.c:27` ~ `USER/App/button_app_task.c:30`)

### B) “CubeMX로 재생성 후 빌드” 경로(설정 변경 시)

1. STM32CubeMX 실행
2. `oled_ssd1309.ioc` 열기
3. 핀/클록/I2C/UART 설정 수정
4. Generate Code (Toolchain: IAR EWARM)
5. 생성된 `EWARM/Project.eww`를 다시 열어 A 경로로 빌드/다운로드

---

## 부록) `IDDD_FW_FUNC_non_OS` 관련

- 현재 폴더(`oled_ssd1309`) 및 상위 폴더(`..\`) 재귀 탐색(Depth 4)에서 `IDDD_FW_FUNC_non_OS` 문자열/폴더가 확인되지 않았습니다.
- 해당 프로젝트가 다른 경로에 있다면, 그 **절대경로**(또는 이 워크스페이스 기준 상대경로)를 알려주시면:
  - (1) 파일맵, (2) 레이어링, (3) 데이터흐름, (4) 재현 절차를 동일한 형식으로 통합 문서화하겠습니다.
