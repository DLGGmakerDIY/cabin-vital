/**
 * Core2_env —— M5Stack Core2 + GUI Guider 导出的「舱内环境」仪表盘
 *              实机（M5Stack Core2 / M5Unified）与 PC SDL 仿真共用同一份源码
 *
 * 目录（src_dir 就在本目录，见 platformio.ini）：
 *
 *     Core2_env/
 *       ├── main.cpp      ← 本文件：Board 侧（显示 / 触摸 / 按键 / 主循环）
 *       ├── custom.cpp/.h   ← GUI Guider 自定义钩子：自己的代码写这里，别改 generated/
 *       ├── generated/    ← GUI Guider 1.10.1 导出。以后重新导出时，整目录覆盖即可
 *       │   ├── gui_guider.c/.h        lv_ui 结构体 + 屏幕切换/动画工具
 *       │   ├── setup_scr_Core2_env.c  ★ 界面本体，此后由 GUI Guider 维护
 *       │   ├── widgets_init.c/.h      Guider 控件回调工具（kb/ta 等）
 *       │   ├── events_init.c/.h       事件绑定
 *       │   ├── guider_fonts/          界面用到的字体（montserrat 数字 + 思源宋体中文）
 *       │   ├── guider_customer_fonts/ 自定义字体（本界面没有）
 *       │   └── images/                界面用到的图片（本界面没有）
 *       ├── custom/       ← Guider 自带的钩子模板目录；本工程不用它（见 platformio.ini
 *       │                    的 build_src_filter，钩子统一放在上面的 custom.cpp/.h）
 *       └── sdl/          ← PC SDL 仿真（只在 native_sdl 环境编译，实机被 filter 排除）
 *           ├── main.cpp                 PC 程序入口（调 setup()/loop()）
 *           ├── arduino_compat.h         桌面端精简 Arduino 兼容层
 *           ├── configure_native.py      按系统配 SDL2 / mingw 编译参数
 *           └── sdl2_build_extra.py      upload/execute -> 直接跑可执行文件
 *
 * 界面（由 setup_scr_Core2_env.c 描述，根屏叫 Core2_env，320x240）：
 *   CO2 浓度 + 量程条（刻度 800/1500）、温度、湿度、电池与时间、底部传感器/TX 状态。
 *   数值来源在 custom.cpp：
 *     实机 = M5Stack Unit CO2（Sensirion SCD40，PORT.A = SDA G32 / SCL G33）
 *            → CO2 / 温度 / 湿度都是真值
 *            → 电池电量走 M5.Power；充电标志 = "USB 在供电"（VBUS > 4V），
 *              不是"电池正在充电"（AXP192 充满后 isCharging() 会变 0）
 *            → 时间走 Core2 板载 RTC（BM8563）；RTC 不可信/不可用时用编译时间
 *              （__DATE__/__TIME__）校准，再不行就退回"编译时间+运行时长"的系统时钟。
 *              串口可手输校时：`T 18:44:00` / `T 2026-10-09 18:44:00`；`?` 看状态。
 *     仿真 = 三组演示数据自动轮播（PC 上没有那条 I2C 总线，也没有 PMIC），
 *            时间跟 PC 主机时钟走；顶部副标题与底栏会标出"仿真"字样，
 *            和实机一眼可分（改文案见 custom.cpp 顶部）。
 * 交互：实体键 A/B/C 交给 custom.cpp 的 custom_button_pressed()。
 *
 * 两套后端的差异都收在本文件里（#ifdef NATIVE_SDL），生成代码与 custom.cpp 完全共用：
 *
 *   实机  ：M5Unified + M5GFX（ILI9342C），flush 回调里 byte-swap 后 pushImageDMA；
 *           输入是 Core2 的电容触摸（LVGL pointer indev）；
 *           时基用 esp_timer（lv_tick_set_cb），所以 loop() 里**不**再 lv_tick_inc。
 *           Bottom2 的 MPU6886 只在两条长边朝下时，把面板在旋转 1 / 3 之间翻 180°。
 *           界面是写死的 320×240，不转到竖屏（旋转 0 / 2 会把宽高对调）。
 *   仿真  ：LVGL 自带 SDL 后端（窗口 + 鼠标 + 滚轮 + 键盘）；
 *           **SDL 后端在 lv_sdl_window_create() 内部自己 lv_tick_set_cb(SDL_GetTicks)**，
 *           所以仿真下不能再设时基、也不能再 lv_tick_inc，否则时间走两倍。
 *
 * 按键统一走项目级 include/core_buttons.h：
 *   实机 = M5.BtnA/B/C；仿真 = 窗口底部那条仿实机按键区（鼠标点）+ 键盘 ← ↓ →。
 *
 * 编译配置见 platformio.ini：
 *   [env:m5stack-core2]  LVGL 9 走 LV_CONF_SKIP（与参考工程同一套已实测可编译的配置宏）
 *   [env:native_sdl]     platform = native，需要 MSYS2 mingw64 的 g++/SDL2（见 sdl/README.md）
 */

#ifdef NATIVE_SDL
#include "sdl/arduino_compat.h" /* PC：精简 Arduino 兼容层（Serial / millis / delay） */
#else
#include <Arduino.h>
#include <M5Unified.h>
#include <esp_timer.h>
/* lgfx::i2c::readRegister()：直读 FT6336 用（绕开 M5GFX 里 TP_INT 的门控） */
#include <lgfx/v1/platforms/common.hpp>
#endif

#include <lvgl.h>

#include "generated/gui_guider.h"
#include "custom.h"

/* 实体按键 A/B/C：实机走 M5Unified；仿真在窗口底部画一条"实机风格"的按键区
   （机身灰底 + 三个圆形按键）+ 键盘 ← ↓ →。项目级公用件，见 include/core_buttons.h */
#include "core_buttons.h"
#include "fw_version.h"

/* GUI Guider 要求：全局唯一一份 lv_ui 实例（gui_guider.h 里 extern 的） */
lv_ui guider_ui;

/* ------------------------------------------------------------------ */
/* 屏幕参数                                                            */
/* ------------------------------------------------------------------ */
/* Guider 导出界面的逻辑尺寸（见 setup_scr_Core2_env.c），用于和实际屏/窗口做一致性检查 */
static constexpr int32_t kGuiderHorRes = 320;
static constexpr int32_t kGuiderVerRes = 240;

#ifdef NATIVE_SDL
/* 仿真：窗口比界面本身高一条，最底下是 A/B/C 按键区（仿实机 Core2 的样子，
   见 include/core_buttons.h）。#undef 是为了盖掉 platformio.ini 里的
   -DSDL_VER_RES=240，免得"窗口高度"在配置和代码两处各写一遍、改一处忘一处。 */
#ifndef SDL_HOR_RES
#define SDL_HOR_RES kGuiderHorRes
#endif
#undef SDL_VER_RES
#define SDL_VER_RES (kGuiderVerRes + CORE_BTN_BAR_H)
#ifndef SDL_ZOOM
#define SDL_ZOOM 2
#endif
#else
/* 实机面板宽（Core2 rot=1 时 320）。绘制缓冲按这个宽度预留，见下。 */
static constexpr int32_t kMaxHorRes = 320;

/* 绘制缓冲行数：缓冲 = kMaxHorRes * kBufLines * 2 字节（RGB565 = 2 字节/像素）。
   40 行 = 25.6KB，能明显减少 flush 次数。
   注意这是**静态**占用的 DRAM，而 ESP32 的 dram0 一共才 ~120KB 可用
   （LVGL 自己的堆 LV_MEM_SIZE 默认就占 64KB），所以改大这里要留意链接期
   报 "region dram0_0_seg overflowed by N bytes"。 */
static constexpr int kBufLines = 40;

/* 被 flush 回调刷过的次数：只有它 >0 才说明画面真的推到屏幕了 */
static uint32_t s_flush_count = 0;
#endif

static lv_display_t *s_disp = NULL;

#ifndef NATIVE_SDL

static lv_indev_t *s_indev = NULL;

/* ------------------------------------------------------------------ */
/* 实机：显示 LVGL -> M5GFX / 输入 Core2 触摸 -> LVGL pointer indev      */
/* ------------------------------------------------------------------ */
static void lvgl_flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
    const uint32_t w = (uint32_t)(area->x2 - area->x1 + 1);
    const uint32_t h = (uint32_t)(area->y2 - area->y1 + 1);

    /* LVGL 出来的 RGB565 与 ILI9342C 需要的字节序相反，必须交换 */
    lv_draw_sw_rgb565_swap(px_map, w * h);
    M5.Display.pushImageDMA<uint16_t>(area->x1, area->y1, w, h, (uint16_t *)px_map);
    lv_display_flush_ready(disp);
    ++s_flush_count;
}

static void lvgl_touch_cb(lv_indev_t *indev, lv_indev_data_t *data)
{
    (void)indev;

    /* 注意：这里**不**调 M5.update()。M5.update() 统一放在 loop() 里，
       一次循环里既要喂触摸也要喂 A/B/C，调两遍纯属浪费。 */
    if (M5.Touch.getCount() == 0)
    {
        data->state = LV_INDEV_STATE_RELEASED;
        return;
    }

    const auto t = M5.Touch.getDetail(0);
    data->state = LV_INDEV_STATE_PRESSED;
    data->point.x = t.x;
    data->point.y = t.y;
}

/* 统一的毫秒时基（参考工程用 esp_timer_get_time()） */
static uint32_t lvgl_tick_cb(void)
{
    return (uint32_t)(esp_timer_get_time() / 1000LL);
}

#endif /* !NATIVE_SDL */

/* ------------------------------------------------------------------ */
/* LVGL 初始化：实机 M5Unified+M5GFX / 仿真 LVGL 自带 SDL 后端           */
/* ------------------------------------------------------------------ */
static void lvgl_display_init(void)
{
#ifdef NATIVE_SDL
    /* PC 仿真：兼容层不会自己开串口，这里手动开（SdSerial 每条日志立即 flush） */
    Serial.begin(115200);
    delay(200);
#else
    auto cfg = M5.config();
    /* 板卡自检兜底：M5Unified 自检失败时会 fallback 到 AtomLite，
       那样 LCD / 按键的引脚映射全都不对。这里钉成 Core2。 */
    cfg.fallback_board = m5::board_t::board_M5StackCore2;
    /* 本节点不发声、不用麦。默认开着的扬声器功放多耗一截电流，
       ESP-NOW 发射时更容易把电池电压拉塌。 */
    cfg.internal_spk = false;
    cfg.internal_mic = false;
    M5.begin(cfg); /* M5.begin() 会顺带把 Serial @115200 打开 */
#endif

    Serial.println("\n========================================");
    Serial.printf("  Core2_env - GUI Guider (cabin-vital)  fw %s\n", FW_VERSION);
    Serial.printf("  build: %s\n", FW_BUILD_STAMP);
#ifdef NATIVE_SDL
    Serial.println("  backend: SDL (PC)");
#else
    Serial.println("  backend: M5Stack Core2 + M5Unified");
#endif
    Serial.println("========================================");

#ifndef NATIVE_SDL
    /* 背光兜底：自检失败时 M5Unified 不会把背光恢复（begin 里先关了），
       屏幕会整块黑，看着像"程序没跑起来" */
    if (M5.Display.getBrightness() == 0)
    {
        M5.Display.setBrightness(128);
        Serial.println("[LCD] brightness was 0 -> forced 128");
    }

    M5.Display.setRotation(1); /* 横屏。倒过来时 screen_orient_poll 改成 3 */
    M5.Display.setColorDepth(16);
    M5.Display.fillScreen(TFT_BLACK);

    const int32_t hor = (int32_t)M5.Display.width();
    const int32_t ver = (int32_t)M5.Display.height();
    Serial.printf("[LCD] board=%d  %dx%d  rot=%d  bright=%d\n",
                  (int)M5.getBoard(), (int)hor, (int)ver,
                  (int)M5.Display.getRotation(), (int)M5.Display.getBrightness());
    Serial.println("[boot] LVGL");
    Serial.flush();

    if (hor != kGuiderHorRes || ver != kGuiderVerRes)
    {
        /* 界面是 Guider 写死的尺寸，对不上会有一块画不到 / 屏上留边。
           真遇到这种情况，先回 GUI Guider 里确认工程的屏幕尺寸设置。 */
        Serial.printf("[LCD] WARN: Guider screen is %dx%d but panel is %dx%d\n",
                      (int)kGuiderHorRes, (int)kGuiderVerRes, (int)hor, (int)ver);
    }
#endif

    lv_init();

#ifdef NATIVE_SDL
    /* 建 SDL 窗口 + 鼠标 / 滚轮 / 键盘三个 indev。
       注意：lv_sdl_window_create() 内部会 lv_tick_set_cb(SDL_GetTicks)，
       所以这里不设时基、loop() 里也不 lv_tick_inc，否则时间走两倍。 */
    s_disp = lv_sdl_window_create(SDL_HOR_RES, SDL_VER_RES);
    if (s_disp != NULL)
    {
        lv_sdl_window_set_zoom(s_disp, (float)SDL_ZOOM);
        lv_sdl_window_set_title(
            s_disp, "simple_gui (SDL) - M5 Core2 style, click A/B/C below");
    }
    lv_sdl_mouse_create();
    lv_sdl_mousewheel_create();
    lv_sdl_keyboard_create();
#else
    lv_tick_set_cb(lvgl_tick_cb);

    s_disp = lv_display_create(hor, ver);
    lv_display_set_color_format(s_disp, LV_COLOR_FORMAT_RGB565);
    lv_display_set_flush_cb(s_disp, lvgl_flush_cb);

    /* static：绘制缓冲不能是栈上局部变量。
       类型必须是 2 字节 —— LVGL 9 的 lv_color_t 是 3 字节的 RGB888 结构
       （lvgl/src/misc/lv_color.h，16 位那个叫 lv_color16_t），而本显示用的是
       LV_COLOR_FORMAT_RGB565。用 lv_color_t 会白占 1/3：320*40*3 = 38400B，
       正好把 dram0 撑爆（实测链接报 overflowed by 6072 bytes）。 */
    /* SPI DMA 要求源地址 4 字节对齐。前面若再放 1 字节的静态变量，
       链接器会把这块挤到 2 字节边界，第一帧 DMA 直接卡死，串口停在上面那行。 */
    alignas(4) static uint16_t draw_buf[kMaxHorRes * kBufLines];
    lv_display_set_buffers(s_disp, draw_buf, NULL, sizeof(draw_buf),
                           LV_DISPLAY_RENDER_MODE_PARTIAL);

    s_indev = lv_indev_create();
    lv_indev_set_type(s_indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(s_indev, lvgl_touch_cb);
#endif
}

/* ------------------------------------------------------------------ */
/* 界面就绪：调 Guider 的 setup_ui()，再补 Board 侧的收尾               */
/* ------------------------------------------------------------------ */
static void ui_ready(void)
{
    Serial.println("[boot] 建界面");
    Serial.flush();
    setup_ui(&guider_ui);

    /* 上一版界面（textarea 日志框）的根屏背景是透明的，需要在这里补一层黑底；
       这一版 setup_scr_Core2_env.c 自己就把根屏画成不透明深色底
       （bg_opa=255 / 0x0D1117），再补一层反而会盖掉设计色，所以不再补。 */

    /* 自定义钩子（custom.cpp）：实机在这里初始化 Unit CO2、给板载 RTC 校时、
       刷一次电池/充电标志/时间；仿真里换成"仿真"文案 + 演示数据，之后靠
       loop() 里的 custom_tick() 持续刷新。 */
    custom_init(&guider_ui);
}

/* ------------------------------------------------------------------ */
/* 实体按键 A/B/C：按下后交给 custom.cpp 的 custom_button_pressed()         */
/* 读取逻辑在 include/core_buttons.h（实机 M5Unified / 仿真 鼠标点按键区 + 键盘 ←↓→），
   本文件只负责"按下之后交给谁"                                                  */
/* ------------------------------------------------------------------ */
static const char *const kBtnName[3] = {"A", "B", "C"};

#ifndef NATIVE_SDL
/* ------------------------------------------------------------------ */
/* Core2 的 A/B/C 不是实体键，是屏幕下方那 40px 的电容触摸区            */
/* ------------------------------------------------------------------ */
/* 面板是 320x280（FT6336），界面只占 y=0..239；y>240 那条就是 A/B/C 三块，
   按 x 每 107px 一块（与 M5Unified.cpp:914 的 Core2 分支同一套判据）。

   ⚠️ 不能只靠 M5Unified 的 M5.BtnA/B/C：它最终走的是
   Touch_FT5x06::getTouchRaw()，那里有一段 TP_INT(GPIO39) 电平门控 ——
   `_flg_released` 一旦被置成"松手"，之后每次调用都直接 `return 0`，
   驱动再也拿不到触摸点，整条按键区（连 LVGL 触摸）都会哑掉，而且
   界面是只读的，平时根本看不出来。所以这里再加一路"直读 FT6336"
   （0x38 / I2C_NUM_1，只读 TD_STATUS + 第 1 点坐标），绕开 INT 门控。 */

#define TP_STRIP_Y   240                   /* 触摸区起始行（面板 320x280，界面 320x240） */
#define TP_ZONE_W    107                   /* 每块宽度：(raw.x-2)/107 → 0/1/2 */
#define TP_I2C_PORT  1                     /* M5GFX 给 Core2 触摸分配的 I2C_NUM_1 */
#define TP_I2C_ADDR  0x38                  /* FT6336 */

/* 读一个触摸点：先问驱动（正常路径），驱动没点再直读芯片。
   返回 false = 本轮没有任何触摸。px/py 是面板原始坐标（未旋转）。 */
static bool tp_read_point(int16_t *px, int16_t *py)
{
    static uint32_t last_ms = 0;
    static bool     cached  = false;
    static int16_t  cx = 0, cy = 0;
    const uint32_t now = millis();

    /* 1) 驱动路径：INT 正常时它已经读好了，直接用 */
    if (M5.Touch.getCount() > 0)
    {
        const auto raw = M5.Touch.getTouchPointRaw(0);
        *px = (int16_t)raw.x;
        *py = (int16_t)raw.y;
        cached = false;                    /* 让直读缓存作废 */
        return true;
    }

    /* 2) 直读路径：限速 50Hz，读到一次保持 60ms（按键按下去至少一百多 ms，够用） */
    if (cached && now - last_ms < 60)
    {
        *px = cx;
        *py = cy;
        return true;
    }
    if (now - last_ms < 20)
    {
        return false;
    }
    last_ms = now;
    cached  = false;

    uint8_t d[5] = {0};
    auto r = lgfx::i2c::readRegister(TP_I2C_PORT, TP_I2C_ADDR, 0x02, d, sizeof(d), 400000);
    if (!r.has_value() || (d[0] & 0x0F) == 0)
    {
        return false;
    }
    cx = (int16_t)(((d[1] & 0x0F) << 8) | d[2]);
    cy = (int16_t)(((d[3] & 0x0F) << 8) | d[4]);
    cached = true;
    *px = cx;
    *py = cy;
    return true;
}

/* 触摸点落在按键区时返回 0/1/2（A/B/C），否则 -1 */
static int tp_strip_key(int16_t *out_x, int16_t *out_y)
{
    int16_t x, y;
    int i;

    if (!tp_read_point(&x, &y))
    {
        return -1;
    }
    if (out_x) { *out_x = x; }
    if (out_y) { *out_y = y; }

    if (y <= TP_STRIP_Y)
    {
        return -1;                         /* 点在屏幕上，不是按键 */
    }
    i = (x - 2) / TP_ZONE_W;
    return i < 0 ? 0 : (i > 2 ? 2 : i);
}
#endif /* !NATIVE_SDL */

static void buttons_scan(void)
{
#ifdef NATIVE_SDL
    for (int i = 0; i < CORE_BTN_COUNT; ++i)
    {
        if (!core_btn_was_pressed(i))
        {
            continue;
        }
        Serial.printf("[BTN] %s pressed\n", kBtnName[i]);
        custom_button_pressed(i); /* 界面侧动作：A 上一组 / B 下一组 / C 立即刷新 */
    }
#else
    /* 实机：M5Unified 的按下沿 + 触摸区原件边沿，合成一路；同一次按下只派发一次 */
    static int      hold = -1;             /* 上一轮落在哪个区（-1 = 没按住按键区） */
    static uint32_t last_ms[CORE_BTN_COUNT] = {0};
    static int      last_raw_x = -1, last_raw_y = -1;

    int16_t x = 0, y = 0;
    const int strip = tp_strip_key(&x, &y);
    const uint32_t now = millis();
    int hit = -1;
    const char *src = "";

    if (strip >= 0 && strip != hold)
    {
        Serial.printf("[TP] 按键区 %s  raw=(%d,%d)\n", kBtnName[strip], (int)x, (int)y);
        last_raw_x = x;
        last_raw_y = y;
    }

    for (int i = 0; i < CORE_BTN_COUNT; ++i)
    {
        bool edge = core_btn_was_pressed(i);   /* 每轮都要读掉，否则标志一直挂着 */
        if (edge)
        {
            src = "m5";
        }
        if (strip == i && hold != i)
        {
            if (!edge)
            {
                src = "tp";
            }
            edge = true;
        }
        if (!edge || hit >= 0)
        {
            continue;
        }
        if (now - last_ms[i] < 200)
        {
            continue;                          /* 两路同时报同一键时去重 */
        }
        last_ms[i] = now;
        hit = i;
    }
    hold = strip;

    if (hit < 0)
    {
        return;
    }
    Serial.printf("[BTN] %s pressed (%s, raw=%d,%d)\n", kBtnName[hit], src,
                  (int)last_raw_x, (int)last_raw_y);
    custom_button_pressed(hit); /* 界面侧动作：A 打印诊断 / B 重启测量 / C 立即刷新 */
#endif
}

/* 串口状态打印周期(ms)：0 = 关闭。再排查显示/按键问题时改成 1000，
   就能每秒看到 lvgl 的刷新次数与三个键的实时电平 */
#ifndef BTN_STAT_PERIOD_MS
#define BTN_STAT_PERIOD_MS 0
#endif

static void buttons_report(void)
{
#if BTN_STAT_PERIOD_MS > 0
    static uint32_t last_report_ms = 0;
    const uint32_t now = millis();
    if (now - last_report_ms < BTN_STAT_PERIOD_MS)
    {
        return;
    }
    last_report_ms = now;
#ifdef NATIVE_SDL
    Serial.printf("[STAT] btn A/B/C = %d/%d/%d\n",
                  (int)core_btn_is_down(CORE_BTN_A), (int)core_btn_is_down(CORE_BTN_B),
                  (int)core_btn_is_down(CORE_BTN_C));
#else
    Serial.printf("[STAT] lvgl_flush=%lu  btn A/B/C = %d/%d/%d\n",
                  (unsigned long)s_flush_count,
                  (int)core_btn_is_down(CORE_BTN_A), (int)core_btn_is_down(CORE_BTN_B),
                  (int)core_btn_is_down(CORE_BTN_C));
#endif
#else
#ifndef NATIVE_SDL
    (void)s_flush_count; /* 关掉打印时 s_flush_count 只被写不被读 */
#endif
#endif
}

#ifndef NATIVE_SDL
/* ------------------------------------------------------------------ */
/* 屏向：Bottom2 上的 MPU6886（内部 I2C G21/G22，M5.begin 默认已打开）   */
/*                                                                    */
/* 官方轴图（屏幕朝人、三个按键在下）：+X 向右，+Y 向上，+Z 朝人。       */
/* 静止时朝上的那根轴大约 +1 g。界面是绝对坐标的 320×240，只能保持横屏： */
/*   按键朝下（朝上分量 > +0.78 g）→ setRotation(1)                    */
/*   按键朝上（朝上分量 < -0.78 g）→ setRotation(3)，同一横屏转 180°    */
/* 平放、斜靠、短边朝下都到不了门限，保持当前朝向。                      */
/* 上板后若按键在下画面却是倒的，把 kOrientYSign 改成 -1。              */
/* ------------------------------------------------------------------ */
static constexpr float kOrientYSign = 1.0f;
static constexpr float kOrientTripG = 0.78f;
static constexpr float kOrientLpf = 0.30f;
static constexpr int kOrientConfirm = 4;
static constexpr uint32_t kOrientPeriodMs = 100;
static constexpr uint8_t kRotButtonsDown = 1;
static constexpr uint8_t kRotButtonsUp = 3;

enum {
    ORIENT_NONE = 0,
    ORIENT_BTN_DOWN, /* 按键这条长边朝下 */
    ORIENT_BTN_UP,
};

static bool s_imu_ok = false;
static int s_orient_latched = ORIENT_NONE;

/* 还没往屏幕推过像素时不必整屏重画：下一帧本来就会按新旋转画出来 */
static void screen_orient_apply(uint8_t rot)
{
    if (M5.Display.getRotation() == rot)
    {
        return;
    }
    /* waitDMA 是死等 SPI 忙标志。忙标志若粘住，这里会永远不回来。 */
    for (int i = 0; i < 50 && M5.Display.dmaBusy(); ++i)
    {
        delay(1);
    }
    M5.Display.setRotation(rot);
    if ((int32_t)M5.Display.width() != kGuiderHorRes ||
        (int32_t)M5.Display.height() != kGuiderVerRes)
    {
        Serial.printf("[IMU] 旋转 %u 后变成 %dx%d，界面是 %dx%d，改回 %u\n",
                      (unsigned)rot, (int)M5.Display.width(), (int)M5.Display.height(),
                      (int)kGuiderHorRes, (int)kGuiderVerRes, (unsigned)kRotButtonsDown);
        M5.Display.setRotation(kRotButtonsDown);
        return;
    }
    /* 触摸坐标由 M5.Touch 按当前旋转换算，这里只把已经画上去的内容作废 */
    if (s_flush_count > 0 && s_disp != NULL)
    {
        lv_obj_invalidate(lv_screen_active());
    }
}

static void screen_orient_init(void)
{
    s_imu_ok = M5.Imu.isEnabled();
    if (!s_imu_ok)
    {
        Serial.println("[IMU] 没找到 MPU6886，屏幕保持横屏不跟随");
        return;
    }

    /* 不在这里读加速度。内部 I2C 还要给 AXP / RTC 用，开机先把界面刷出来。
       朝向交给 loop 里的 screen_orient_poll，约 0.4 秒后才会翻。 */
    Serial.println("[IMU] MPU6886 在，两条长边朝下时翻 180°");
}

static void screen_orient_poll(void)
{
    if (!s_imu_ok)
    {
        return;
    }

    static uint32_t last_ms = 0;
    const uint32_t now = millis();
    if (now - last_ms < kOrientPeriodMs)
    {
        return;
    }
    last_ms = now;

    float ax = 0.0f;
    float ay = 0.0f;
    float az = 0.0f;
    static int fail = 0;
    if (!M5.Imu.getAccel(&ax, &ay, &az))
    {
        if (++fail % 50 == 1)
        {
            Serial.printf("[IMU] 读加速度失败已累计 %d 次，屏向保持不动\n", fail);
        }
        return;
    }
    if (fail != 0)
    {
        Serial.printf("[IMU] 加速度恢复（此前连败 %d 次）\n", fail);
        fail = 0;
    }

    static float filt = 0.0f;
    static bool filt_ok = false;
    const float up = ay * kOrientYSign;
    if (!filt_ok)
    {
        filt = up;
        filt_ok = true;
    }
    else
    {
        filt += kOrientLpf * (up - filt);
    }

    int side = ORIENT_NONE;
    if (filt > kOrientTripG)
    {
        side = ORIENT_BTN_DOWN;
    }
    else if (filt < -kOrientTripG)
    {
        side = ORIENT_BTN_UP;
    }

    static int cnt = 0;
    if (side == ORIENT_NONE || side == s_orient_latched)
    {
        cnt = 0;
        return;
    }
    if (++cnt < kOrientConfirm)
    {
        return;
    }
    cnt = 0;

    const uint8_t rot = (side == ORIENT_BTN_DOWN) ? kRotButtonsDown : kRotButtonsUp;
    screen_orient_apply(rot);
    s_orient_latched = side;
    Serial.printf("[IMU] 朝上分量 %+.2f g → 旋转 %u（%s）\n",
                  filt, (unsigned)rot,
                  side == ORIENT_BTN_DOWN ? "按键朝下" : "按键朝上");
}
#endif /* !NATIVE_SDL */

/* ------------------------------------------------------------------ */
void setup()
{
    lvgl_display_init(); /* 实机：M5.begin() + 打横幅 + lv_init() + 建 display/indev
                            仿真：开串口 + 打横幅 + lv_init() + 建 SDL 窗口与 indev */
    ui_ready();
    /* 仿真的 A/B/C 按键条要挂在 active screen 上，所以必须等 ui_ready() 里的
       setup_ui() 跑完再调；实机是空操作（M5.begin() 已经做完板卡与按键初始化） */
    core_buttons_init();

    Serial.println("BTN ready  :  A/B/C -> custom_button_pressed()");
#ifdef NATIVE_SDL
    Serial.println("             sim : A 上一组演示  B 下一组演示  C 当前数据步进并刷新");
    Serial.println("                   click the A/B/C bar at the bottom, or keys LEFT / DOWN / RIGHT");
    Serial.println("SIM        : 屏幕数字是演示数据，不是传感器");
#else
    Serial.println("             real: A 打印诊断(序列号/电源/时间/偏移)  B 重启测量  C 等到新帧再刷新");
    {
        /* 触摸芯片自检：Core2 的 A/B/C 全在这颗 FT6336 的 y>240 区域，
           这里直读一次 TD_STATUS，能应答就说明"直读兜底"这条路是通的 */
        uint8_t d[5] = {0};
        auto r = lgfx::i2c::readRegister(TP_I2C_PORT, TP_I2C_ADDR, 0x02, d, sizeof(d), 400000);
        Serial.printf("[TP] M5.Touch=%d  FT6336@0x%02X TD_STATUS=0x%02X %s\n",
                      (int)M5.Touch.isEnabled(), TP_I2C_ADDR, (unsigned)d[0],
                      r.has_value() ? "(芯片应答)" : "(无应答！按键区会失灵)");
    }
    Serial.println("SERIAL cmd :  ?                     看状态(电源 + 校准 + 时间)");
    Serial.println("              C                     等到新的一帧再刷新(等价按 C 键，最多约 5 秒)");
    Serial.println("              CAL                   校准说明");
    Serial.println("              T                     用编译时间给 RTC 校时");
    Serial.println("              T 18:44:00            用今天的该时刻校时");
    Serial.println("              T 2026-10-09 18:44:00 完整日期时间");
    Serial.println("              O                     读回传感器温度偏移");
    Serial.println("              O -6                  读数比真实低 6C -> 偏移 -= 6（湿度跟着变）");
    Serial.println("              FRC 420               CO2 强制校准到 420ppm（须已连续测满 3 分钟）");
    Serial.println("              ASC 0|1               关/开自动基线");
    Serial.println("              ALT 1000              海拔，单位米");
    Serial.println("              RESET YES             校准恢复出厂");
    if (custom_sensor_online())
    {
        Serial.println("REAL       : 屏幕数字来自 SCD40。约 5 秒后串口每帧打印 [CO2] ppm / C / %RH");
    }
    else
    {
        Serial.println("REAL       : 没找到 SCD40，屏幕会停在 --");
    }
    screen_orient_init();
#endif
}

void loop()
{
#ifndef NATIVE_SDL
    /* A/B/C 与触摸状态都在这里刷新 */
    M5.update();
#endif

    buttons_scan();
    buttons_report();

    /* 界面数值刷新（custom.cpp）：实机 200ms 问一次 Unit CO2、1s 刷一次电池/时间；
       仿真里换演示数据。内部自己按毫秒节流，这里可以每圈都调。 */
    custom_tick(millis());

    /* 时基：实机由 lv_tick_set_cb(esp_timer) 提供、仿真由 SDL 后端提供，
       两边都不需要在 loop 里 lv_tick_inc */
    lv_timer_handler();
#ifndef NATIVE_SDL
    /* 这一帧已经推完再翻。翻的时候不再死等 DMA。 */
    screen_orient_poll();
#endif
    delay(5);
}
