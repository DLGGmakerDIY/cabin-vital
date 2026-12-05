/*
* Copyright 2024 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/
/*
 * 仓储舱体征仪 · 七页导航切页
 *
 * GUI Guider 生成代码里 events_init() 是空函数，导航图标/文字**没有任何事件绑定**
 * （cv_kit.py 生成每个控件时都写 "event": {}），所以出厂状态点底部 nav 不会动。
 * 这里在 custom.c（用户自留文件，重新 Generate Code 不会覆盖）里补上
 * 7 页 × 7 个 tab 的点击回调，不碰 generated/ 下任何文件。
 *
 * 另：导航图标在 cv_kit.py 里是**固定图片**（总览 ic_home_teal.png 青、其余 6 个 _gray.png 灰），
 * 每页都复用同一套 → "哪个 tab 激活"只体现在 pill 底 / 顶部指示条 / 文字颜色上，
 * 图标永远是"总览亮、其他暗"。这里按页给图标重新着色（见 cv_nav_icon_state），
 * 让当前页对应的那个 tab 图标也变青。
 */

/*********************
 *      INCLUDES
 *********************/
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "lvgl.h"
#include "custom.h"
#include "alarm_beep.h"
#include "ui_bind.h"
#include "cv_sound_icon.h"   /* 顶栏「声音开」图标位图（与 cv_kit.draw_icon("sound") 同源） */

/*********************
 *      DEFINES
 *********************/
/* 七页 = 底部导航的七个 tab，顺序与 docs/ui/guiguider/cv_kit.py 的 PAGES 一致 */
#define NAV_TAB_NUM 7

/* 导航图标高亮色，与 cv_kit.py 的 C_TEAL / C_MUTED 保持一致 */
#define NAV_ICON_ON_HEX   0x00E0C8   /* C_TEAL  */
#define NAV_ICON_OFF_HEX  0x94A0AC   /* C_MUTED */

/* 图标重着色开关。
 * 原理：GUI Guider 导出的图标是 RGB565A8（带 alpha）。LVGL 9.3 的
 * lv_draw_sw_img.c::recolor_only() 在 recolor_opa=255 时把 RGB 整片换成目标色、
 * alpha 取 A8 平面 → 图标形状不变、只换颜色。
 * 万一某版本/色深下 recolor 不生效（图标颜色不变），把这行改成 0 关掉即可，
 * 那时只剩 image_opa 的明暗差异。彻底方案是给 7 个图标各出一份 teal 版资源
 * （cv_kit.py 的 draw_icon 现成，改 NAV 表 + 重导工程），属 UI 改动，要先改预览图。 */
#define CV_NAV_ICON_RECOLOR 1

enum {
    TAB_OVERVIEW = 0,
    TAB_WIRED,
    TAB_WLESS,
    TAB_ENV,
    TAB_DRIVE,
    TAB_ALARM,
    TAB_SETTING,
};

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    lv_obj_t **scr;         /* &ui->Px_xxx：页对象未建时为 NULL，但取址始终有效 */
    ui_setup_scr_t setup;   /* 生成代码里的建页函数 setup_scr_Px_xxx */
    bool built;             /* 已建过对象 → 之后直接复用，不再重建 */
} cv_page_t;

/**********************
 *  STATIC VARIABLES
 **********************/

static lv_ui *s_ui;
static cv_page_t s_page[NAV_TAB_NUM];
/* [哪一页][哪个 tab][0=图标 1=文字] */
static lv_obj_t *s_nav[NAV_TAB_NUM][NAV_TAB_NUM][2];
static int s_cur = TAB_OVERVIEW;

/* 顶栏声音图标：每页胶囊里原生的 xg_mute（灰 + 斜杠）和自建的「声音开」图，
 * 同坐标叠放，按 P6 的「报警」开关切显隐。见 cv_sound_icon_attach()。 */
static lv_obj_t *s_mute[NAV_TAB_NUM];    /* 生成代码里的 P?_xg_mute */
static lv_obj_t *s_sound[NAV_TAB_NUM];   /* 自建 image，src = cv_ic_sound_green */
static bool s_sound_on = true;           /* 与 P6 第 0 个开关（报警 · 蜂鸣）同步 */

/* 页表：只登记对象地址和建页函数，不依赖对象是否已创建 */
#define PAGE_ENTRY(page, idx)                       \
    do {                                            \
        s_page[idx].scr   = &s_ui->page;            \
        s_page[idx].setup = setup_scr_##page;       \
        s_page[idx].built = false;                  \
    } while (0)

/* 导航项：把某一页的 7 组「图标 + 文字」登记进 s_nav[idx][...] */
#define NAV_ENTRY(page, idx)                                                  \
    do {                                                                      \
        s_nav[idx][TAB_OVERVIEW][0] = s_ui->page##_ic_nav_overview;           \
        s_nav[idx][TAB_OVERVIEW][1] = s_ui->page##_lbl_nav_overview;          \
        s_nav[idx][TAB_WIRED][0]    = s_ui->page##_ic_nav_wired;              \
        s_nav[idx][TAB_WIRED][1]    = s_ui->page##_lbl_nav_wired;             \
        s_nav[idx][TAB_WLESS][0]    = s_ui->page##_ic_nav_wless;              \
        s_nav[idx][TAB_WLESS][1]    = s_ui->page##_lbl_nav_wless;             \
        s_nav[idx][TAB_ENV][0]      = s_ui->page##_ic_nav_env;                \
        s_nav[idx][TAB_ENV][1]      = s_ui->page##_lbl_nav_env;               \
        s_nav[idx][TAB_DRIVE][0]    = s_ui->page##_ic_nav_drive;              \
        s_nav[idx][TAB_DRIVE][1]    = s_ui->page##_lbl_nav_drive;             \
        s_nav[idx][TAB_ALARM][0]    = s_ui->page##_ic_nav_alarm;              \
        s_nav[idx][TAB_ALARM][1]    = s_ui->page##_lbl_nav_alarm;             \
        s_nav[idx][TAB_SETTING][0]  = s_ui->page##_ic_nav_setting;            \
        s_nav[idx][TAB_SETTING][1]  = s_ui->page##_lbl_nav_setting;           \
    } while (0)

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void cv_bind_nav(int idx);
static void cv_nav_click(lv_event_t *e);
static void cv_touch_probe(lv_event_t *e);
static void cv_nav_icon_state(lv_obj_t *icon, bool on);
static void cv_sound_icon_attach(int idx);
static void cv_sound_icon_sync(int idx, bool on);
static void cv_sound_icon_sync_all(bool on);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

/**
 * 触摸探针：挂在 pointer 型 indev 上，任何一次按下都会打一行坐标
 * （挂在控件上只能覆盖没被别的可点对象吃掉的区域，不可靠）。
 * 作用是把"点了没反应"分成两种：一行都不打 = 触摸没进来；有坐标但切不了页 = 事件/对象问题。
 * 调通后删掉这个回调和 custom_init 里的注册即可。
 */
static void cv_touch_probe(lv_event_t *e)
{
    (void)e;
    lv_indev_t *indev = lv_indev_active();
    if (indev == NULL) {
        return;
    }
    lv_point_t p;
    lv_indev_get_point(indev, &p);
    printf("[touch] %d,%d\n", (int)p.x, (int)p.y);
}

/**
 * 图标状态：当前页对应的 tab 图标 → teal + 满不透明；其余 → muted + 略暗。
 *
 * 每一页的导航条是各自独立的一套对象，且建页时就已经定好"本页激活哪个 tab"
 * （cv_kit 的 add_nav(s, tab)），所以这里只按"页内静态状态"设一次即可，
 * 切页后自然就是新页自己那套颜色，不需要在 cv_nav_click 里再做状态迁移。
 */
static void cv_nav_icon_state(lv_obj_t *icon, bool on)
{
    if (icon == NULL) {
        return;
    }
#if CV_NAV_ICON_RECOLOR
    lv_obj_set_style_image_recolor(icon, lv_color_hex(on ? NAV_ICON_ON_HEX : NAV_ICON_OFF_HEX), 0);
    lv_obj_set_style_image_recolor_opa(icon, LV_OPA_COVER, 0);
#endif
    lv_obj_set_style_image_opa(icon, on ? LV_OPA_COVER : LV_OPA_70, 0);
}

/* ---------- 顶栏声音图标：报警开 / 关 ---------- */
/*
 * 生成代码里每页胶囊只有一张固定的 ic_mute_gray（灰 + 斜杠），图标本身不参与任何
 * 状态，所以以前"报警明明是开着的，顶栏却顶着静音图标"。这里不改生成代码：每页建好时
 * 在 xg_mute 同坐标叠一张自建的「声音开」图（cv_sound_icon.c，绿喇叭 + 两道波纹），
 * 之后只切这两张图的显隐。两张图的喇叭多边形是同一份 draw_icon 出的，基座对齐，
 * 切换时不会"跳"。
 */

static lv_obj_t *cv_sound_mute_of(int idx)
{
    switch (idx) {
        case TAB_OVERVIEW: return s_ui->P1_overview_xg_mute;
        case TAB_WIRED:    return s_ui->P2_wired_xg_mute;
        case TAB_WLESS:    return s_ui->P3_wless_xg_mute;
        case TAB_ENV:      return s_ui->P4_env_xg_mute;
        case TAB_DRIVE:    return s_ui->P5_drive_xg_mute;
        case TAB_ALARM:    return s_ui->P6_alarm_xg_mute;
        case TAB_SETTING:  return s_ui->P7_setting_xg_mute;
        default:           return NULL;
    }
}

/** 单页声音图标切状态：开 → 隐藏灰斜杠、露出绿波纹；关 → 反过来。 */
static void cv_sound_icon_sync(int idx, bool on)
{
    if (idx < 0 || idx >= NAV_TAB_NUM || s_sound[idx] == NULL) {
        return;
    }
    if (on) {
        lv_obj_add_flag(s_mute[idx], LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(s_sound[idx], LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_clear_flag(s_mute[idx], LV_OBJ_FLAG_HIDDEN);
        lv_obj_add_flag(s_sound[idx], LV_OBJ_FLAG_HIDDEN);
    }
}

/** 七页都切一遍（开关在 P6 上，但七页顶栏都得跟着变）。 */
static void cv_sound_icon_sync_all(bool on)
{
    s_sound_on = on;
    for (int i = 0; i < NAV_TAB_NUM; i++) {
        cv_sound_icon_sync(i, on);
    }
}

/**
 * 某页对象建好后，在它的胶囊里补一张「声音开」图。
 * 坐标直接取同页 xg_mute 的 x/y（=190,8），不写死数字，改版也不会错位。
 */
static void cv_sound_icon_attach(int idx)
{
    if (idx < 0 || idx >= NAV_TAB_NUM || s_sound[idx] != NULL) {
        return;
    }
    lv_obj_t *mute = cv_sound_mute_of(idx);
    if (mute == NULL) {
        return;
    }
    lv_obj_t *par = lv_obj_get_parent(mute);
    if (par == NULL) {
        return;
    }
    lv_obj_t *img = lv_image_create(par);
    if (img == NULL) {
        return;
    }
    lv_image_set_src(img, &cv_ic_sound_green);
    lv_obj_set_pos(img, lv_obj_get_x(mute), lv_obj_get_y(mute));
    lv_obj_clear_flag(img, LV_OBJ_FLAG_CLICKABLE);   /* 别抢触摸 */

    s_mute[idx]  = mute;
    s_sound[idx] = img;
    cv_sound_icon_sync(idx, s_sound_on);
}

/**
 * 给某一页的导航项挂点击回调。
 * 只在该页对象刚建好（或开机时的 P1）调用一次，不重复挂。
 */
static void cv_bind_nav(int idx)
{
    switch (idx) {
        case TAB_OVERVIEW: NAV_ENTRY(P1_overview, TAB_OVERVIEW); break;
        case TAB_WIRED:    NAV_ENTRY(P2_wired,    TAB_WIRED);    break;
        case TAB_WLESS:    NAV_ENTRY(P3_wless,    TAB_WLESS);    break;
        case TAB_ENV:      NAV_ENTRY(P4_env,      TAB_ENV);      break;
        case TAB_DRIVE:    NAV_ENTRY(P5_drive,    TAB_DRIVE);    break;
        case TAB_ALARM:    NAV_ENTRY(P6_alarm,    TAB_ALARM);    break;
        case TAB_SETTING:  NAV_ENTRY(P7_setting,  TAB_SETTING);  break;
        default: return;
    }

    for (int tab = 0; tab < NAV_TAB_NUM; tab++) {
        lv_obj_t *icon = s_nav[idx][tab][0];
        lv_obj_t *text = s_nav[idx][tab][1];

        if (icon != NULL) {
            /* 图标只有 32x32，手指点不准；放大热区但不影响外观 */
            lv_obj_add_flag(icon, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_ext_click_area(icon, 18);
            lv_obj_add_event_cb(icon, cv_nav_click, LV_EVENT_CLICKED, (void *)(intptr_t)tab);
            /* 本页激活的 tab 图标点亮，其余压暗（见函数注释） */
            cv_nav_icon_state(icon, tab == idx);
        }
        if (text != NULL) {
            /* label 默认不可点，得自己打开 */
            lv_obj_add_flag(text, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_ext_click_area(text, 10);
            lv_obj_add_event_cb(text, cv_nav_click, LV_EVENT_CLICKED, (void *)(intptr_t)tab);
        }
    }

    /* 本页顶栏的声音图标（报警开关的显示端），对象一建好就补上 */
    cv_sound_icon_attach(idx);
}

static void cv_brightness_changed(lv_event_t *e)
{
    int v = lv_slider_get_value(lv_event_get_target(e));
    lv_label_set_text_fmt(s_ui->P7_setting_sl0_v, "%d%%", v);
    cv_backlight_set(v);
}

static void cv_volume_changed(lv_event_t *e)
{
    int v = lv_slider_get_value(lv_event_get_target(e));
    lv_label_set_text_fmt(s_ui->P7_setting_sl1_v, "%d%%", v);
    cv_volume_set(v);          /* 真正改 ES8388 输出音量 */
    alarm_beep_set_volume(v);  /* 记一份，报警侧留档 */
}

// 设置页第一次点进去才创建。60% / 80% 只是生成代码里的静态文字。
// 语音可能在进页之前就改过亮度和音量，这里按硬件当前值刷一次，再挂拖动回调。
// 先写数值再挂回调：set_value 不会打到还没挂上的 VALUE_CHANGED，避免把同一档又写回硬件。
// 卡片默认可滚动，手指拖滑条会被页面吃掉，所以先关掉滚动。
static void cv_bind_setting(void)
{
    int brightness = cv_backlight_get();
    int volume = cv_volume_get();

    if (s_ui->P7_setting != NULL) {
        lv_obj_clear_flag(s_ui->P7_setting, LV_OBJ_FLAG_SCROLLABLE);
    }
    if (s_ui->P7_setting_card_av != NULL) {
        lv_obj_clear_flag(s_ui->P7_setting_card_av, LV_OBJ_FLAG_SCROLLABLE);
    }
    if (brightness >= 0) {
        if (s_ui->P7_setting_sl0 != NULL) {
            lv_slider_set_value(s_ui->P7_setting_sl0, brightness, LV_ANIM_OFF);
        }
        if (s_ui->P7_setting_sl0_v != NULL) {
            lv_label_set_text_fmt(s_ui->P7_setting_sl0_v, "%d%%", brightness);
        }
    }
    if (volume >= 0) {
        if (s_ui->P7_setting_sl1 != NULL) {
            lv_slider_set_value(s_ui->P7_setting_sl1, volume, LV_ANIM_OFF);
        }
        if (s_ui->P7_setting_sl1_v != NULL) {
            lv_label_set_text_fmt(s_ui->P7_setting_sl1_v, "%d%%", volume);
        }
        alarm_beep_set_volume(volume);
    }
    if (s_ui->P7_setting_sl0 != NULL) {
        lv_obj_add_flag(s_ui->P7_setting_sl0, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_set_ext_click_area(s_ui->P7_setting_sl0, 20);
        lv_obj_add_event_cb(s_ui->P7_setting_sl0, cv_brightness_changed, LV_EVENT_VALUE_CHANGED, NULL);
    }
    if (s_ui->P7_setting_sl1 != NULL) {
        lv_obj_add_flag(s_ui->P7_setting_sl1, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_set_ext_click_area(s_ui->P7_setting_sl1, 20);
        lv_obj_add_event_cb(s_ui->P7_setting_sl1, cv_volume_changed, LV_EVENT_VALUE_CHANGED, NULL);
    }
}

/* ---------- P6 智能预警：阈值滑条 + 三个开关 ---------- */
/* 滑条/开关都是 GUI Guider 生成的死控件：events_init() 是空函数，所以
 *   - 滑条拖了不动右侧数值（界面里那个数字是静态文本）
 *   - 开关是 cont 画的药丸 + 圆点，不是 lv_switch，点了也不会动
 * 这里跟设置页一样在 custom.c 里补绑定。 */

#define ALARM_SL_NUM 4
#define ALARM_SW_NUM 3

static lv_obj_t *s_alarm_sl[ALARM_SL_NUM];    /* P6_alarm_sl0..3 */
static lv_obj_t *s_alarm_slv[ALARM_SL_NUM];   /* 右侧数值 P6_alarm_sl0_v..3_v */
static lv_obj_t *s_alarm_sw[ALARM_SW_NUM];    /* P6_alarm_sw0..2 药丸底 */
static lv_obj_t *s_alarm_knob[ALARM_SW_NUM];  /* P6_alarm_sw0..2_knob 圆点 */

/* 设计稿默认：报警开、光告警开、联动车载提示关（与 cv_kit.py page_alarm 一致） */
static bool s_alarm_on[ALARM_SW_NUM] = {true, true, false};

static void cv_alarm_switch_set(int i, bool on);

static void cv_alarm_slider_changed(lv_event_t *e)
{
    lv_obj_t *lbl = (lv_obj_t *)lv_event_get_user_data(e);
    if (lbl != NULL) {
        lv_label_set_text_fmt(lbl, "%d", (int)lv_slider_get_value(lv_event_get_target(e)));
    }
}

static void cv_alarm_switch_click(lv_event_t *e)
{
    const int i = (int)(intptr_t)lv_event_get_user_data(e);
    if (i < 0 || i >= ALARM_SW_NUM) {
        return;
    }
    cv_alarm_switch_set(i, !s_alarm_on[i]);
}

/**
 * 开关状态刷新。药丸 56x28、圆点 24x24：开=圆点 x 30，关=圆点 x 2（生成代码里的两个值）。
 * 只有第 0 个（报警）有实际行为：开合语音报警播报。光告警/联动提示还是占位。
 */
static void cv_alarm_switch_set(int i, bool on)
{
    s_alarm_on[i] = on;
    if (s_alarm_knob[i] != NULL) {
        lv_obj_set_x(s_alarm_knob[i], on ? 30 : 2);
    }
    if (s_alarm_sw[i] != NULL) {
        lv_obj_set_style_bg_color(s_alarm_sw[i], lv_color_hex(on ? 0x00E0C8 : 0x2D3744),
                                  LV_PART_MAIN | LV_STATE_DEFAULT);
    }
    if (i == 0) {
        alarm_beep_set_enabled(on);
        /* 顶栏 wifi 右边那个声音图标跟开关走（七页一起切） */
        cv_sound_icon_sync_all(on);
    }
}

static void cv_bind_alarm(void)
{
    if (s_ui->P6_alarm == NULL) {
        return;
    }
    /* 卡片默认可滚动，手指拖滑条会被页面吃掉 —— 和设置页同一处坑 */
    lv_obj_clear_flag(s_ui->P6_alarm, LV_OBJ_FLAG_SCROLLABLE);
    if (s_ui->P6_alarm_card_th != NULL) {
        lv_obj_clear_flag(s_ui->P6_alarm_card_th, LV_OBJ_FLAG_SCROLLABLE);
    }

    /* 文案：设计稿里写的是「声音告警 (蜂鸣)」，用户要求改成「报警 (蜂鸣)」。
     * 生成代码里这是静态 label，运行时改文本就行，不必为此重导工程；
     * 17px 宋体子集里「报」「警」都在（225 字形里核过），不会显示成方框。 */
    if (s_ui->P6_alarm_sw0_t != NULL) {
        lv_label_set_text(s_ui->P6_alarm_sw0_t, "报警 (蜂鸣)");
    }

    s_alarm_sl[0]  = s_ui->P6_alarm_sl0;  s_alarm_slv[0] = s_ui->P6_alarm_sl0_v;
    s_alarm_sl[1]  = s_ui->P6_alarm_sl1;  s_alarm_slv[1] = s_ui->P6_alarm_sl1_v;
    s_alarm_sl[2]  = s_ui->P6_alarm_sl2;  s_alarm_slv[2] = s_ui->P6_alarm_sl2_v;
    s_alarm_sl[3]  = s_ui->P6_alarm_sl3;  s_alarm_slv[3] = s_ui->P6_alarm_sl3_v;
    s_alarm_sw[0]  = s_ui->P6_alarm_sw0;  s_alarm_knob[0] = s_ui->P6_alarm_sw0_knob;
    s_alarm_sw[1]  = s_ui->P6_alarm_sw1;  s_alarm_knob[1] = s_ui->P6_alarm_sw1_knob;
    s_alarm_sw[2]  = s_ui->P6_alarm_sw2;  s_alarm_knob[2] = s_ui->P6_alarm_sw2_knob;

    for (int i = 0; i < ALARM_SL_NUM; i++) {
        if (s_alarm_sl[i] == NULL) {
            continue;
        }
        /* 滑条只有 22 高，手指拖不准；放大热区不影响外观 */
        lv_obj_add_flag(s_alarm_sl[i], LV_OBJ_FLAG_CLICKABLE);
        lv_obj_set_ext_click_area(s_alarm_sl[i], 16);
        lv_obj_add_event_cb(s_alarm_sl[i], cv_alarm_slider_changed,
                            LV_EVENT_VALUE_CHANGED, s_alarm_slv[i]);
    }

    for (int i = 0; i < ALARM_SW_NUM; i++) {
        if (s_alarm_sw[i] == NULL) {
            continue;
        }
        lv_obj_add_flag(s_alarm_sw[i], LV_OBJ_FLAG_CLICKABLE);
        lv_obj_set_ext_click_area(s_alarm_sw[i], 14);
        lv_obj_add_event_cb(s_alarm_sw[i], cv_alarm_switch_click,
                            LV_EVENT_CLICKED, (void *)(intptr_t)i);
    }

    /* 初值按设计稿刷一遍：圆点位置/底色跟 s_alarm_on 对齐，蜂鸣任务也同步成"开" */
    for (int i = 0; i < ALARM_SW_NUM; i++) {
        cv_alarm_switch_set(i, s_alarm_on[i]);
    }
}

/**
 * 导航点击：首次进入某页才建对象（setup_ui 开机只建了 P1），之后直接复用。
 * 七页常驻内存，切页不做删除重建 —— LVGL 走 clib malloc（CONFIG_LV_USE_CLIB_MALLOC=y），
 * 487 个对象常驻没有压力，换来切页零延迟。
 */
static void cv_nav_click(lv_event_t *e)
{
    int idx = (int)(intptr_t)lv_event_get_user_data(e);

    if (idx < 0 || idx >= NAV_TAB_NUM || idx == s_cur) {
        return;
    }

    cv_page_t *page = &s_page[idx];
    if (page->scr == NULL || page->setup == NULL) {
        return;
    }

    if (!page->built || *page->scr == NULL) {
        page->setup(s_ui);
        page->built = true;
        cv_bind_nav(idx);
        if (idx == TAB_SETTING) {
            cv_bind_setting();
        }
        if (idx == TAB_ALARM) {
            cv_bind_alarm();
        }
    }

    ui_bind_refresh();
    s_cur = idx;
    /* 七页都是小智容器里的兄弟节点，用显隐切页。lv_screen_load 会把小智那层屏顶掉。 */
    for (int i = 0; i < NAV_TAB_NUM; i++) {
        if (s_page[i].scr == NULL || *s_page[i].scr == NULL) {
            continue;
        }
        if (i == idx) {
            lv_obj_t *root = *s_page[i].scr;
            lv_obj_clear_flag(root, LV_OBJ_FLAG_HIDDEN);
            /* 挂到容器上之后默认主题会加描边和内边距，清掉才铺满 1280x720。 */
            lv_obj_set_style_border_width(root, 0, 0);
            lv_obj_set_style_outline_width(root, 0, 0);
            lv_obj_set_style_radius(root, 0, 0);
            lv_obj_set_style_pad_all(root, 0, 0);
            lv_obj_align(root, LV_ALIGN_TOP_LEFT, 0, 0);
        } else {
            lv_obj_add_flag(*s_page[i].scr, LV_OBJ_FLAG_HIDDEN);
        }
    }
    cv_xiaozhi_on_page(idx);
    printf("[nav] -> tab %d\n", idx);
}

void custom_init(lv_ui *ui)
{
    s_ui = ui;
    s_cur = TAB_OVERVIEW;

    /* 七页的地址 / 建页函数：此时对象未必存在，取地址是安全的 */
    PAGE_ENTRY(P1_overview, TAB_OVERVIEW);
    PAGE_ENTRY(P2_wired,    TAB_WIRED);
    PAGE_ENTRY(P3_wless,    TAB_WLESS);
    PAGE_ENTRY(P4_env,      TAB_ENV);
    PAGE_ENTRY(P5_drive,    TAB_DRIVE);
    PAGE_ENTRY(P6_alarm,    TAB_ALARM);
    PAGE_ENTRY(P7_setting,  TAB_SETTING);

    /* setup_ui() 已经建好并加载了 P1，它的导航项现在可以挂了 */
    cv_bind_nav(TAB_OVERVIEW);

    /* 开机自检：没有 indev = 触摸根本没注册，切页当然不会有反应 */
    int indev_num = 0;
    for (lv_indev_t *i = lv_indev_get_next(NULL); i != NULL; i = lv_indev_get_next(i)) {
        indev_num++;
        if (lv_indev_get_type(i) == LV_INDEV_TYPE_POINTER) {
            lv_indev_add_event_cb(i, cv_touch_probe, LV_EVENT_PRESSED, NULL);
        }
    }
    printf("[nav] indev=%d, nav 已绑定 7 个 tab（当前 tab %d）\n", indev_num, s_cur);
    cv_xiaozhi_on_page(s_cur);
}
