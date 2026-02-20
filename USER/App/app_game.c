#include "app_game.h"

#include "gfx.h"
#include "User_HAL_Drv.h"

#include <stdio.h>

#define GAME_SCREEN_W              128u
#define GAME_SCREEN_H              64u
#define GAME_HUD_H                 10u

#define GAME_CROSSHAIR_X           64u
#define GAME_TARGET_Y              12u
#define GAME_TARGET_H              7u

#define GAME_BULLET_START_Y        58
#define GAME_BULLET_SPEED_PX_S     140

#define GAME_MAX_AMMO              6u
#define GAME_RELOAD_MS             1200u

#define GAME_HIT_SCORE             10u
#define GAME_HIT_TEXT_MS           300u
#define GAME_CLICK_FEEDBACK_MS     120u
#define GAME_HIT_FX_FRAMES         3u

/* 옵션 확장 포인트: 0으로 바꾸면 미스 GAME OVER 비활성 */
#define GAME_ENABLE_MISS_GAME_OVER 1u
#define GAME_MISS_LIMIT            3u

typedef enum
{
  GAME_DIFFICULTY_EASY = 0,
  GAME_DIFFICULTY_NORMAL,
  GAME_DIFFICULTY_HARD,
  GAME_DIFFICULTY_COUNT,
} GameDifficulty_t;

typedef struct
{
  uint8_t active;
  int16_t x;
  int16_t y;
} Bullet_t;

typedef struct
{
  GameState_t state;
  GameDifficulty_t difficulty;

  int16_t target_x;
  int16_t target_vx;
  uint8_t target_w;

  Bullet_t bullet;

  uint8_t ammo;
  uint8_t reloading;
  uint32_t reload_start_ms;

  uint16_t score;
  uint16_t best;
  uint8_t misses;

  uint8_t hit_fx_frames_left;
  int16_t hit_fx_x;
  int16_t hit_fx_y;
  uint32_t hit_text_until_ms;
  uint32_t click_until_ms;
} GameData_t;

static GameData_t s_game;

static uint8_t rect_intersect(int16_t ax, int16_t ay, int16_t aw, int16_t ah,
                              int16_t bx, int16_t by, int16_t bw, int16_t bh);
static void game_apply_difficulty(GameDifficulty_t diff);
static void game_enter_menu(void);
static void game_enter_play(void);
static void game_enter_result(void);
static void game_fire(uint32_t now_ms);
static void game_reload(uint32_t now_ms);
static void game_update_play(uint32_t dt_ms, uint32_t now_ms);
static void game_draw_hud(void);
static void game_draw_crosshair(void);
static void game_draw_target(void);
static void game_draw_bullet(void);
static void game_draw_reload_bar(uint32_t now_ms);
static void game_draw_hit_fx(void);
static const char *game_diff_name(GameDifficulty_t diff);

void App_Game_Init(void)
{
  s_game.best = 0u;
  s_game.difficulty = GAME_DIFFICULTY_NORMAL;
  game_enter_menu();
}

void App_Game_HandleButtonEvent(ButtonEvent_t event)
{
  if (event == BUTTON_EVENT_NONE)
  {
    return;
  }

  if (s_game.state == GAME_STATE_MENU)
  {
    if (event == BUTTON_EVENT_SHORT_PRESS)
    {
      game_enter_play();
      return;
    }

    if (event == BUTTON_EVENT_LONG_PRESS)
    {
      s_game.difficulty = (GameDifficulty_t)((s_game.difficulty + 1u) % GAME_DIFFICULTY_COUNT);
      game_apply_difficulty(s_game.difficulty);
      return;
    }
    return;
  }

  if (s_game.state == GAME_STATE_PLAY)
  {
    if (event == BUTTON_EVENT_SHORT_PRESS)
    {
      game_fire(Hw_GetTickMs());
      return;
    }

    if (event == BUTTON_EVENT_LONG_PRESS)
    {
      game_reload(Hw_GetTickMs());
      return;
    }
    return;
  }

  if (s_game.state == GAME_STATE_RESULT)
  {
    if (event == BUTTON_EVENT_SHORT_PRESS)
    {
      game_enter_play();
      return;
    }

    if (event == BUTTON_EVENT_LONG_PRESS)
    {
      game_enter_menu();
      return;
    }
  }
}

void App_Game_Update(uint32_t dt_ms, uint32_t now_ms)
{
  if (s_game.state == GAME_STATE_PLAY)
  {
    game_update_play(dt_ms, now_ms);
  }
}

void App_Game_Render(uint32_t now_ms)
{
  char line[24];

  Gfx_Clear();

  if (s_game.state == GAME_STATE_MENU)
  {
    Gfx_DrawText(34u, 6u, "TIMING SHOT");
    Gfx_DrawText(8u, 20u, "SHORT: START");
    Gfx_DrawText(8u, 30u, "LONG: DIFF");
    (void)snprintf(line, sizeof(line), "DIFF:%s", game_diff_name(s_game.difficulty));
    Gfx_DrawText(8u, 42u, line);
    Gfx_DrawText(8u, 52u, "HOLD FIRE/RELOAD");
    return;
  }

  if (s_game.state == GAME_STATE_PLAY)
  {
    game_draw_hud();
    game_draw_crosshair();
    game_draw_target();
    game_draw_bullet();
    game_draw_hit_fx();

    if (s_game.reloading != 0u)
    {
      game_draw_reload_bar(now_ms);
    }

    if ((int32_t)(s_game.hit_text_until_ms - now_ms) > 0)
    {
      Gfx_DrawText(90u, 12u, "HIT!");
    }

    if ((int32_t)(s_game.click_until_ms - now_ms) > 0)
    {
      Gfx_DrawText(90u, 20u, "CLICK");
    }
    return;
  }

  if (s_game.state == GAME_STATE_RESULT)
  {
    Gfx_DrawText(34u, 8u, "RESULT");
    (void)snprintf(line, sizeof(line), "SCORE:%u", (unsigned)s_game.score);
    Gfx_DrawText(12u, 24u, line);
    (void)snprintf(line, sizeof(line), "BEST:%u", (unsigned)s_game.best);
    Gfx_DrawText(12u, 34u, line);
    Gfx_DrawText(12u, 46u, "SHORT:RETRY");
    Gfx_DrawText(12u, 56u, "LONG:MENU");
  }
}

static uint8_t rect_intersect(int16_t ax, int16_t ay, int16_t aw, int16_t ah,
                              int16_t bx, int16_t by, int16_t bw, int16_t bh)
{
  if ((ax + aw) <= bx)
  {
    return 0u;
  }
  if ((bx + bw) <= ax)
  {
    return 0u;
  }
  if ((ay + ah) <= by)
  {
    return 0u;
  }
  if ((by + bh) <= ay)
  {
    return 0u;
  }
  return 1u;
}

static void game_apply_difficulty(GameDifficulty_t diff)
{
  switch (diff)
  {
    case GAME_DIFFICULTY_EASY:
      s_game.target_w = 26u;
      s_game.target_vx = 35;
      break;

    case GAME_DIFFICULTY_HARD:
      s_game.target_w = 14u;
      s_game.target_vx = 70;
      break;

    case GAME_DIFFICULTY_NORMAL:
    default:
      s_game.target_w = 20u;
      s_game.target_vx = 50;
      break;
  }
}

static void game_enter_menu(void)
{
  s_game.state = GAME_STATE_MENU;
  s_game.reloading = 0u;
  s_game.bullet.active = 0u;
  s_game.hit_fx_frames_left = 0u;
}

static void game_enter_play(void)
{
  s_game.state = GAME_STATE_PLAY;
  s_game.score = 0u;
  s_game.misses = 0u;
  s_game.ammo = GAME_MAX_AMMO;
  s_game.reloading = 0u;
  s_game.reload_start_ms = 0u;

  s_game.bullet.active = 0u;
  s_game.bullet.x = (int16_t)GAME_CROSSHAIR_X;
  s_game.bullet.y = GAME_BULLET_START_Y;

  s_game.hit_fx_frames_left = 0u;
  s_game.hit_text_until_ms = 0u;
  s_game.click_until_ms = 0u;

  game_apply_difficulty(s_game.difficulty);
  s_game.target_x = (int16_t)((GAME_SCREEN_W - s_game.target_w) / 2u);
}

static void game_enter_result(void)
{
  s_game.state = GAME_STATE_RESULT;
  s_game.reloading = 0u;
  s_game.bullet.active = 0u;
  if (s_game.score > s_game.best)
  {
    s_game.best = s_game.score;
  }
}

static void game_fire(uint32_t now_ms)
{
  if (s_game.reloading != 0u)
  {
    s_game.click_until_ms = now_ms + GAME_CLICK_FEEDBACK_MS;
    return;
  }

  if (s_game.ammo == 0u)
  {
    s_game.click_until_ms = now_ms + GAME_CLICK_FEEDBACK_MS;
    return;
  }

  if (s_game.bullet.active != 0u)
  {
    s_game.click_until_ms = now_ms + GAME_CLICK_FEEDBACK_MS;
    return;
  }

  s_game.ammo--;
  s_game.bullet.active = 1u;
  s_game.bullet.x = (int16_t)GAME_CROSSHAIR_X;
  s_game.bullet.y = GAME_BULLET_START_Y;
}

static void game_reload(uint32_t now_ms)
{
  if (s_game.reloading != 0u)
  {
    return;
  }
  if (s_game.ammo == GAME_MAX_AMMO)
  {
    s_game.click_until_ms = now_ms + GAME_CLICK_FEEDBACK_MS;
    return;
  }
  s_game.reloading = 1u;
  s_game.reload_start_ms = now_ms;
}

static void game_update_play(uint32_t dt_ms, uint32_t now_ms)
{
  int32_t dx = ((int32_t)s_game.target_vx * (int32_t)dt_ms) / 1000;
  int16_t min_x = 0;
  int16_t max_x = (int16_t)(GAME_SCREEN_W - s_game.target_w);

  s_game.target_x = (int16_t)(s_game.target_x + dx);
  if (s_game.target_x <= min_x)
  {
    s_game.target_x = min_x;
    s_game.target_vx = (int16_t)(-s_game.target_vx);
  }
  else if (s_game.target_x >= max_x)
  {
    s_game.target_x = max_x;
    s_game.target_vx = (int16_t)(-s_game.target_vx);
  }

  if (s_game.reloading != 0u)
  {
    if ((now_ms - s_game.reload_start_ms) >= GAME_RELOAD_MS)
    {
      s_game.reloading = 0u;
      s_game.ammo = GAME_MAX_AMMO;
    }
  }

  if (s_game.bullet.active != 0u)
  {
    int32_t bullet_step = ((int32_t)GAME_BULLET_SPEED_PX_S * (int32_t)dt_ms) / 1000;
    if (bullet_step < 1)
    {
      bullet_step = 1;
    }
    s_game.bullet.y = (int16_t)(s_game.bullet.y - (int16_t)bullet_step);

    if (rect_intersect((int16_t)(s_game.bullet.x - 1), (int16_t)(s_game.bullet.y - 1), 3, 3,
                       s_game.target_x, GAME_TARGET_Y, s_game.target_w, GAME_TARGET_H) != 0u)
    {
      s_game.bullet.active = 0u;
      s_game.score = (uint16_t)(s_game.score + GAME_HIT_SCORE);
      s_game.hit_fx_frames_left = GAME_HIT_FX_FRAMES;
      s_game.hit_fx_x = (int16_t)(s_game.target_x + (s_game.target_w / 2));
      s_game.hit_fx_y = (int16_t)(GAME_TARGET_Y + (GAME_TARGET_H / 2));
      s_game.hit_text_until_ms = now_ms + GAME_HIT_TEXT_MS;
    }
    else if (s_game.bullet.y <= (int16_t)(GAME_HUD_H + 1u))
    {
      s_game.bullet.active = 0u;
#if (GAME_ENABLE_MISS_GAME_OVER == 1u)
      s_game.misses++;
      if (s_game.misses >= GAME_MISS_LIMIT)
      {
        game_enter_result();
      }
#endif
    }
  }

  if (s_game.hit_fx_frames_left > 0u)
  {
    s_game.hit_fx_frames_left--;
  }
}

static void game_draw_hud(void)
{
  char line[24];
  uint8_t i = 0u;
  uint8_t x = 70u;

  Gfx_DrawHLine(0u, GAME_HUD_H, GAME_SCREEN_W);

  (void)snprintf(line, sizeof(line), "S:%u", (unsigned)s_game.score);
  Gfx_DrawText(0u, 0u, line);

  Gfx_DrawText(36u, 0u, "A:");
  for (i = 0u; i < GAME_MAX_AMMO; i++)
  {
    if (i < s_game.ammo)
    {
      Gfx_FillRect(x, 1u, 6u, 6u);
    }
    else
    {
      Gfx_DrawRect(x, 1u, 6u, 6u);
    }
    x = (uint8_t)(x + 8u);
  }
}

static void game_draw_crosshair(void)
{
  for (uint8_t y = (uint8_t)(GAME_HUD_H + 1u); y < GAME_SCREEN_H; y = (uint8_t)(y + 2u))
  {
    Gfx_DrawPixel(GAME_CROSSHAIR_X, y);
  }
  Gfx_DrawHLine((uint8_t)(GAME_CROSSHAIR_X - 4u), 32u, 9u);
}

static void game_draw_target(void)
{
  Gfx_DrawRect((uint8_t)s_game.target_x, GAME_TARGET_Y, s_game.target_w, GAME_TARGET_H);
  Gfx_FillRect((uint8_t)(s_game.target_x + 2), (uint8_t)(GAME_TARGET_Y + 2),
               (uint8_t)(s_game.target_w - 4u), (uint8_t)(GAME_TARGET_H - 4u));
}

static void game_draw_bullet(void)
{
  if (s_game.bullet.active == 0u)
  {
    return;
  }

  Gfx_FillRect((uint8_t)(s_game.bullet.x - 1), (uint8_t)(s_game.bullet.y - 1), 3u, 3u);
}

static void game_draw_reload_bar(uint32_t now_ms)
{
  char line[20];
  uint32_t elapsed = now_ms - s_game.reload_start_ms;
  uint8_t fill_w = 0u;

  if (elapsed > GAME_RELOAD_MS)
  {
    elapsed = GAME_RELOAD_MS;
  }

  fill_w = (uint8_t)((elapsed * 40u) / GAME_RELOAD_MS);
  Gfx_DrawText(42u, 22u, "RELOADING");
  Gfx_DrawRect(44u, 32u, 42u, 8u);
  Gfx_FillRect(45u, 33u, fill_w, 6u);

#if (GAME_ENABLE_MISS_GAME_OVER == 1u)
  (void)snprintf(line, sizeof(line), "MISS:%u/%u",
                 (unsigned)s_game.misses, (unsigned)GAME_MISS_LIMIT);
  Gfx_DrawText(40u, 44u, line);
#endif
}

static void game_draw_hit_fx(void)
{
  uint8_t frame = s_game.hit_fx_frames_left;
  int16_t x = s_game.hit_fx_x;
  int16_t y = s_game.hit_fx_y;

  if (frame == 0u)
  {
    return;
  }

  Gfx_DrawPixel((uint8_t)x, (uint8_t)y);
  if (frame >= 1u)
  {
    Gfx_DrawPixel((uint8_t)(x - 2), (uint8_t)y);
    Gfx_DrawPixel((uint8_t)(x + 2), (uint8_t)y);
    Gfx_DrawPixel((uint8_t)x, (uint8_t)(y - 2));
    Gfx_DrawPixel((uint8_t)x, (uint8_t)(y + 2));
  }
  if (frame >= 2u)
  {
    Gfx_DrawPixel((uint8_t)(x - 3), (uint8_t)(y - 1));
    Gfx_DrawPixel((uint8_t)(x + 3), (uint8_t)(y - 1));
    Gfx_DrawPixel((uint8_t)(x - 3), (uint8_t)(y + 1));
    Gfx_DrawPixel((uint8_t)(x + 3), (uint8_t)(y + 1));
  }
}

static const char *game_diff_name(GameDifficulty_t diff)
{
  switch (diff)
  {
    case GAME_DIFFICULTY_EASY:
      return "EASY";
    case GAME_DIFFICULTY_HARD:
      return "HARD";
    case GAME_DIFFICULTY_NORMAL:
    default:
      return "NORMAL";
  }
}
