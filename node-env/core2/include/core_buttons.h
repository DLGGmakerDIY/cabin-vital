#pragma once

/**
 * M5Stack Core(Gray) 的三个实体按键（A/B/C）—— 实机与 PC 仿真共用同一套接口。
 *
 * 放这里的原因：本仓库的仿真工程都是 Core 项目，仿真时都要这三个键，
 * 所以做成项目级公用件（include/ 是 PlatformIO 的公共头目录，所有 env 自动可见）。
 *
 *   实机：M5Unified 的 M5.BtnA/B/C（引脚 39/38/37，由板卡自检映射）。
 *         本仓库在 M5.config() 里已把 fallback_board 钉成 board_M5Stack，
 *         自检没认出板子时按键也不会是哑的。
 *   仿真：**主窗口最底部画一条"实机风格"的按键区**（机身灰底 + 三个圆形按键，
 *         排布与 M5Stack Core 实机一致：A 左 / B 中（略大略低）/ C 右）——
 *         不额外开窗口，看起来就是一台 Core；鼠标点击圆形按键即可按下。
 *         同时也支持键盘 ← ↓ →（键位与 M5GFX 的 SDL 平台默认映射一致：
 *         lgfx/v1/platforms/sdl/Panel_sdl.inl 的 ← =39 ↓ =38 → =37）。
 *         键盘走 SDL_AddEventWatch 旁听，返回值被 SDL 忽略，事件照常传给
 *         LVGL，所以不会抢输入。
 *
 *         按键区要占屏幕底部 CORE_BTN_BAR_H 个像素，所以仿真窗口比界面本身高：
 *         显示高度 = 界面高度 + CORE_BTN_BAR_H（见 app.cpp 的 SDL_VER_RES）。
 *         按键区建在 active screen 上，因此 core_buttons_init() 要在 setup_ui()
 *         之后调用。不想要按键区就把 CORE_BTN_BAR_H 设为 0。
 *
 * 用法（各 Core 工程写法一致）：
 *
 *     #include "core_buttons.h"
 *     ...
 *     #define SDL_VER_RES (WEATHER_VER_RES + CORE_BTN_BAR_H)   // 仿真：给底部按键条留位置
 *
 *     void setup()
 *     {
 *         lv_init();
 *         lvgl_display_init();                  // 仿真建窗口 / 实机 M5.begin(cfg)
 *         core_buttons_init();                  // 实机：空操作
 *         ui_ready();                           // ← 仿真建按键条需要 active screen 已就位
 *     }
 *
 *     void loop()
 *     {
 *     #ifndef NATIVE_SDL
 *         M5.update();                          // 实机必须先 update，按键才有状态
 *     #endif
 *         if (core_btn_was_pressed(CORE_BTN_A)) { ... }
 *         if (core_btn_was_pressed(CORE_BTN_B)) { ... }
 *         if (core_btn_was_pressed(CORE_BTN_C)) { ... }
 *     }
 *
 * 本头只维护按键状态与仿真按键条，不含任何业务逻辑（按了之后干什么由各工程自己决定）。
 * 只有真正用到按键的源文件才 include 它。
 */

/** 按键索引 */
#define CORE_BTN_A 0
#define CORE_BTN_B 1
#define CORE_BTN_C 2
#define CORE_BTN_COUNT 3

#ifdef NATIVE_SDL

/* ---------------- PC 仿真：底部实机风格按键区 + 键盘 ← ↓ → ---------------- */

#include <SDL.h>
#include <lvgl.h>

/* 底部按键区高度（LVGL 逻辑像素）。0 = 不要按键区。
   启用后，LVGL 显示高度必须留出这一条，即 界面高度 + CORE_BTN_BAR_H。
   80 = 240x320 的界面对上一块 320x320 的"实机"屏（宽高正好成 320x320）。 */
#ifndef CORE_BTN_BAR_H
#define CORE_BTN_BAR_H 80
#endif

/* 机身底色（M5Stack Core Gray 的深灰壳） */
#ifndef CORE_BTN_BODY_COLOR
#define CORE_BTN_BODY_COLOR 0x4a4a4a
#endif

static int s_core_btn_down[CORE_BTN_COUNT]; /* 当前电平：1 = 按下 */
static int s_core_btn_edge[CORE_BTN_COUNT]; /* 待消费的"按下沿" */
static int s_core_btn_inited = 0;

#if CORE_BTN_BAR_H > 0

static lv_obj_t *s_core_btn_bar = NULL;

/* 按键条上按钮的事件 → 与实机按键共用同一套"电平 + 按下沿"状态 */
static void core_btn__bar_event(lv_event_t *e)
{
    const int idx = (int)(intptr_t)lv_event_get_user_data(e);
    const lv_event_code_t code = lv_event_get_code(e);

    if (idx < 0 || idx >= CORE_BTN_COUNT)
    {
        return;
    }

    if (code == LV_EVENT_PRESSED)
    {
        if (!s_core_btn_down[idx])
        {
            s_core_btn_edge[idx] = 1; /* 只记按下沿 */
        }
        s_core_btn_down[idx] = 1;
    }
    else if (code == LV_EVENT_RELEASED || code == LV_EVENT_PRESS_LOST)
    {
        s_core_btn_down[idx] = 0;
    }
}

/* 实机 Core 的三个按键都是圆形，A 左 / B 中（略大、略低）/ C 右。
   下面三组数值是"相对按键区左上角"的逻辑像素（320 宽的屏、按键区高 80）。 */
static const int32_t s_core_btn_cx[CORE_BTN_COUNT] = {66, 160, 254};
static const int32_t s_core_btn_cy[CORE_BTN_COUNT] = {34, 40, 34};
static const int32_t s_core_btn_dia[CORE_BTN_COUNT] = {52, 58, 52};

/* 在 active screen 底部建"实机风格"的按键区 */
static void core_btn__bar_create(void)
{
    static const char *const kName[CORE_BTN_COUNT] = {"A", "B", "C"};
    lv_obj_t *scr;
    lv_display_t *disp;
    int32_t w;
    int32_t h;
    int i;

    if (s_core_btn_bar)
    {
        return;
    }

    scr = lv_screen_active();
    if (scr == NULL)
    {
        return;
    }

    disp = lv_obj_get_display(scr);
    w = lv_display_get_horizontal_resolution(disp);
    h = lv_display_get_vertical_resolution(disp);

    /* Guider 导出的 screen 尺寸是写死的（通常就是界面的 320x240，比显示屏矮一截），
       矮出来的那一条会落到 bottom layer 上 —— 那是只画、不接收点击的层，
       按键区放那里点不动。所以先把 screen 拉满整屏。
       界面里的控件都是绝对坐标，拉高 screen 不会让它们移位。
       （若 LVGL 本来就把 screen 撑满，这两行等于空操作。） */
    lv_obj_set_pos(scr, 0, 0);
    lv_obj_set_size(scr, w, h);
    lv_obj_remove_flag(scr, LV_OBJ_FLAG_SCROLLABLE);

    /* 机身：屏幕下方这一条就是 Core 的深灰壳 */
    s_core_btn_bar = lv_obj_create(scr);
    lv_obj_remove_style_all(s_core_btn_bar);
    lv_obj_set_pos(s_core_btn_bar, 0, h - CORE_BTN_BAR_H);
    lv_obj_set_size(s_core_btn_bar, w, CORE_BTN_BAR_H);
    lv_obj_set_style_bg_opa(s_core_btn_bar, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(s_core_btn_bar, lv_color_hex(CORE_BTN_BODY_COLOR), LV_PART_MAIN);
    /* 屏幕与机身之间的那条接缝 */
    lv_obj_set_style_border_side(s_core_btn_bar, LV_BORDER_SIDE_TOP, LV_PART_MAIN);
    lv_obj_set_style_border_width(s_core_btn_bar, 2, LV_PART_MAIN);
    lv_obj_set_style_border_color(s_core_btn_bar, lv_color_hex(0x232323), LV_PART_MAIN);
    lv_obj_remove_flag(s_core_btn_bar, LV_OBJ_FLAG_SCROLLABLE);

    for (i = 0; i < CORE_BTN_COUNT; ++i)
    {
        const int32_t d = s_core_btn_dia[i];
        lv_obj_t *btn = lv_button_create(s_core_btn_bar);
        lv_obj_t *lb;

        lv_obj_set_size(btn, d, d);
        lv_obj_set_pos(btn, s_core_btn_cx[i] - d / 2, s_core_btn_cy[i] - d / 2);
        lv_obj_set_style_radius(btn, LV_RADIUS_CIRCLE, LV_PART_MAIN);
        lv_obj_set_style_shadow_width(btn, 0, LV_PART_MAIN);
        /* 实机键帽是嵌在壳上的黑色圆钮：黑底 + 浅灰描边 */
        lv_obj_set_style_bg_color(btn, lv_color_hex(0x141414), LV_PART_MAIN);
        lv_obj_set_style_border_width(btn, 2, LV_PART_MAIN);
        lv_obj_set_style_border_color(btn, lv_color_hex(0x7a7a7a), LV_PART_MAIN);
        /* 按下变橙：只做交互反馈，实机没有（方便一眼看出按没按到） */
        lv_obj_set_style_bg_color(btn, lv_color_hex(0xd08020),
                                  LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_set_style_border_color(btn, lv_color_hex(0xf0b060),
                                      LV_PART_MAIN | LV_STATE_PRESSED);
        /* 点击不抢焦点：否则点过按键之后，键盘就再也打不进 textarea 了 */
        lv_obj_remove_flag(btn, LV_OBJ_FLAG_CLICK_FOCUSABLE);
        lv_obj_add_event_cb(btn, core_btn__bar_event, LV_EVENT_PRESSED, (void *)(intptr_t)i);
        lv_obj_add_event_cb(btn, core_btn__bar_event, LV_EVENT_RELEASED, (void *)(intptr_t)i);
        lv_obj_add_event_cb(btn, core_btn__bar_event, LV_EVENT_PRESS_LOST, (void *)(intptr_t)i);

        lb = lv_label_create(btn);
        lv_label_set_text(lb, kName[i]);
#if LV_FONT_MONTSERRAT_18
        lv_obj_set_style_text_font(lb, &lv_font_montserrat_18, LV_PART_MAIN);
#else
        lv_obj_set_style_text_font(lb, &lv_font_montserrat_14, LV_PART_MAIN);
#endif
        lv_obj_set_style_text_color(lb, lv_color_hex(0xd8d8d8), LV_PART_MAIN);
        lv_obj_center(lb);
    }
}

#endif /* CORE_BTN_BAR_H > 0 */

/* 键盘 → 按键索引；返回 -1 表示这个键不关心 */
static inline int core_btn__key_to_index(int sym)
{
    switch (sym)
    {
    case SDLK_LEFT:
        return CORE_BTN_A;
    case SDLK_DOWN:
        return CORE_BTN_B;
    case SDLK_RIGHT:
        return CORE_BTN_C;
    default:
        return -1;
    }
}

/* SDL 事件观察者：返回值被 SDL 忽略，事件照常传给 LVGL，这里只做记录 */
static int SDLCALL core_btn__watch(void *userdata, SDL_Event *event)
{
    int idx;
    int down;

    (void)userdata;

    if (event->type != SDL_KEYDOWN && event->type != SDL_KEYUP)
    {
        return 0;
    }

    idx = core_btn__key_to_index((int)event->key.keysym.sym);
    if (idx < 0)
    {
        return 0;
    }

    down = (event->type == SDL_KEYDOWN) ? 1 : 0;
    /* 长按会连发 KEYDOWN，这里只在真正的按下沿记一次 */
    if (down && !s_core_btn_down[idx])
    {
        s_core_btn_edge[idx] = 1;
    }
    s_core_btn_down[idx] = down;
    return 0;
}

/** 注册键盘观察者、建底部按键条。
    须在 LVGL 显示创建之后调用（仿真），且按键条要建在 active screen 上，
    所以本函数要在 setup_ui() 之后调用。重复调用无副作用。 */
static inline void core_buttons_init(void)
{
    int i;

    if (s_core_btn_inited)
    {
        return;
    }
    s_core_btn_inited = 1;

    for (i = 0; i < CORE_BTN_COUNT; ++i)
    {
        s_core_btn_down[i] = 0;
        s_core_btn_edge[i] = 0;
    }
    SDL_AddEventWatch(core_btn__watch, NULL);

#if CORE_BTN_BAR_H > 0
    core_btn__bar_create();
#endif
}

/** 本次是否发生"按下沿"（读过即清除，语义对齐 M5Unified 的 wasPressed()） */
static inline bool core_btn_was_pressed(int idx)
{
    int e;

    if (idx < 0 || idx >= CORE_BTN_COUNT)
    {
        return false;
    }
    e = s_core_btn_edge[idx];
    s_core_btn_edge[idx] = 0;
    return e != 0;
}

/** 该键当前是否处于按住状态 */
static inline bool core_btn_is_down(int idx)
{
    if (idx < 0 || idx >= CORE_BTN_COUNT)
    {
        return false;
    }
    return s_core_btn_down[idx] != 0;
}

#else /* !NATIVE_SDL —— 实机 */

/* ---------------- 实机：M5Unified 的 M5.BtnA/B/C ---------------- */

#include <M5Unified.h>

/** 实机无需额外初始化（M5.begin() 已完成板卡识别与按键初始化）；保留空实现以统一调用点。 */
static inline void core_buttons_init(void)
{
}

/** 本次是否发生"按下沿" */
static inline bool core_btn_was_pressed(int idx)
{
    switch (idx)
    {
    case CORE_BTN_A:
        return M5.BtnA.wasPressed();
    case CORE_BTN_B:
        return M5.BtnB.wasPressed();
    case CORE_BTN_C:
        return M5.BtnC.wasPressed();
    default:
        return false;
    }
}

/** 该键当前是否处于按住状态 */
static inline bool core_btn_is_down(int idx)
{
    switch (idx)
    {
    case CORE_BTN_A:
        return M5.BtnA.isPressed();
    case CORE_BTN_B:
        return M5.BtnB.isPressed();
    case CORE_BTN_C:
        return M5.BtnC.isPressed();
    default:
        return false;
    }
}

#endif /* NATIVE_SDL */
