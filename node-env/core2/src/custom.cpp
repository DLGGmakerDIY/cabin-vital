/**
 * GUI Guider 自定义逻辑钩子 —— 本文件不会被 GUI Guider 重新导出覆盖，
 * Board 侧 / 业务侧的代码写在这里，不要写进 generated/。
 *
 * 为什么是 .cpp 而不是 Guider 模板里的 custom.c：
 *   电池（M5.Power）、板载 RTC（M5.Rtc）这些板级接口都是 C++ 的，
 *   .c 按 C 编译根本用不了它们。generated/ 里的 .c 是通过 custom.h
 *   （函数声明带 extern "C"）来调本文件的，所以改成 .cpp 对调用方没有影响。
 *
 *   custom_init()           ：界面建好之后调一次（main.cpp 的 ui_ready() 里）
 *   custom_tick(now_ms)     ：每个 loop 调一次（内部自己按毫秒节流）
 *   custom_button_pressed() ：A/B/C 按下时调（0=A / 1=B / 2=C）
 *
 * 界面是「舱内环境」仪表盘（generated/setup_scr_Core2_env.c），数值来源按后端分流：
 *
 *   实机 ：M5Stack Unit CO2（Sensirion SCD40，PORT.A = SDA G32 / SCL G33）
 *          → CO2 / 温度 / 湿度都是真值，每出一帧经 ESP-NOW 发给网关（再转给 Tab5）
 *          → 温度：不再自动加偏移。以前写进传感器的那额外 6 ℃，开机时减回去。
 *            校准走串口：`CAL` 看说明。温度 `O <Δ>`（湿度跟着变），
 *            CO2 在已知浓度里测满 3 分钟后 `FRC <ppm>`，恢复出厂 `RESET YES`
 *          电池电量 走 M5.Power（AXP192）
 *          充电标志看充电电流（大于约 30 mA）且 VBUS 电压高于 4 V。
 *             插着线但电池已满、或者已经拔线，电流接近 0，不显示。
 *             不能只看 isCharging()：拔了 USB 这一位也会停在 1。
 *             也不能只看 VBUS 在位：插着线就亮，电池并没在充也会显示「充电中」。
 *          时间走 Core2 板载 RTC（BM8563），不可信时用编译时间（__DATE__/__TIME__）校准；
 *             RTC 彻底不可用则退回"编译时间 + 运行时长"的系统时钟。
 *             串口可以手输时间：`T 18:44:00` / `T 2026-10-09 18:44:00` / `?` 看状态
 *   仿真 ：没有 I2C 总线、没有 PMIC（native_sdl 也不编 scd4x.cpp）
 *          → CO2/温湿度用下面 kScenes 的三组演示数据轮播
 *          → 电池保留设计稿数值、不显示充电标志；时间跟 PC 主机时钟走
 *          → 顶部副标题、底部两行都换成"仿真"字样，和实机一眼可分
 *
 * ⚠️ 中文字体的坑（踩过一次，务必看 tools/README.md）：
 *   generated/guider_fonts/ 里的中文字体是 GUI Guider 按"设计稿里出现过的字符"
 *   子集化生成的。本文件里新增的每一个汉字，都必须先补进 tools/font_charset.txt
 *   再跑 tools/gen_guider_fonts.py，否则那个字会**渲染成空白**（不报错、不警告）。
 *   从 GUI Guider 重新导出界面之后也要重跑一次（导出会覆盖回子集版）。
 */
#include "custom.h"
#include <stdio.h>
#include <string.h>

#ifdef NATIVE_SDL
#include <time.h> /* 仿真：时间跟主机时钟 */
#else
#include <M5Unified.h> /* M5.Ex_I2C / M5.Power / M5.Rtc 都是板级接口 */
#include <sys/time.h>  /* settimeofday：RTC 不可用时用编译时间播种系统时钟 */
#include <WiFi.h>
#include <esp_wifi.h>
#include "scd4x.h"
#include "fw_version.h"
/* 配置必须在库头之前：库靠 USE_ESPNOW / GTWY_MAC / READING_ID 这些宏决定编哪条链路 */
#include "fdrs_node_config.h"
#include <fdrs_node.h>
#endif

static lv_ui *s_ui = NULL;

/* ------------------------------------------------------------------ */
/* 文案（改这里的中文 → 同步补 tools/font_charset.txt，见文件头警告）    */
/* ------------------------------------------------------------------ */
#define TXT_SENSOR_ONLINE "CO2 传感器 · 在线"
#define TXT_SENSOR_OFFLINE "CO2 传感器 · 离线"
#define TXT_SENSOR_ABSENT "CO2 传感器 · 未检测到"
#define TXT_SENSOR_PROBING "CO2 传感器 · 探测中"
#define TXT_WARMUP "采集稳定中"
#define TXT_NOT_READY "传感器未就绪"
#define TXT_NO_VALUE "--" /* 还没有一帧真值时，三个读数和变化量都显示这个 */
#define TXT_CHARGING "充电中"
/* 传感器在线、但网关连续几包不回 ACK：底栏左侧改说上行断，别只写"在线"误导人 */
#define TXT_LINK_DOWN "上行连接中断"

/* 仿真标识 */
#define TXT_SIM_SUB "· Core2 环境仿真"
#define TXT_SIM_SENSOR "仿真 · 无传感器"

/* ------------------------------------------------------------------ */
/* 设计稿里的颜色 / 数值（尽量复用设计稿原色，别自己另起一套）            */
/* ------------------------------------------------------------------ */
#define COLOR_GOOD 0x00C864  /* 设计稿主绿：良好 / 电池图标 / 状态点 */
#define COLOR_WARN 0xEF9F27  /* 偏高 */
#define COLOR_ALARM 0xE24B4A /* 预警 / 低电量 */
#define COLOR_ACCENT 0x00E0C8 /* 设计稿品牌青：仿真标识 / 充电标志 */
#define COLOR_GRAY 0x606A76   /* 设计稿次要灰：没有读数时的字色 / 离线状态点 */

/* 设计稿里量程条 bar_bg 宽 110px、刻度 800 → 28px / 1500 → 76px，
   两点反推 ≈ 400~2000ppm 线性映射到 0~110px —— 正好是 SCD40 的标称量程 */
#define CO2_PPM_MIN 400
#define CO2_PPM_MAX 2000
#define CO2_BAR_W 110

/* 分级阈值 = 设计稿量程条上的两个刻度 */
#define CO2_MID_PPM 800
#define CO2_HIGH_PPM 1500

/* 低电量提醒阈值（%） */
#define BATT_LOW_PCT 15

/* ------------------------------------------------------------------ */
/* 两个后端共用：把数值写进控件                                        */
/* ------------------------------------------------------------------ */
typedef struct
{
    const char *name;
    uint32_t color;
} co2_level_t;

static int co2_bar_width(int32_t ppm)
{
    int w = (int)((ppm - CO2_PPM_MIN) * CO2_BAR_W / (CO2_PPM_MAX - CO2_PPM_MIN));
    if (w < 0)
    {
        w = 0;
    }
    if (w > CO2_BAR_W)
    {
        w = CO2_BAR_W;
    }
    return w;
}

static co2_level_t co2_level_of(int32_t ppm)
{
    co2_level_t l;
    if (ppm < CO2_MID_PPM)
    {
        l.name = "良好";
        l.color = COLOR_GOOD;
    }
    else if (ppm <= CO2_HIGH_PPM)
    {
        l.name = "偏高";
        l.color = COLOR_WARN;
    }
    else
    {
        l.name = "预警";
        l.color = COLOR_ALARM;
    }
    return l;
}

/* 整数 / 一位小数两个小工具：先 snprintf 到栈上缓冲再喂给 label，
   免得依赖 LVGL 内置的浮点格式化（LV_SPRINTF 那条路不一定开） */
static void set_label_int(lv_obj_t *label, int32_t v)
{
    char buf[16];
    snprintf(buf, sizeof(buf), "%ld", (long)v);
    lv_label_set_text(label, buf);
}

static void set_label_f1(lv_obj_t *label, float v)
{
    char buf[16];
    snprintf(buf, sizeof(buf), "%.1f", (double)v);
    lv_label_set_text(label, buf);
}

static void ui_apply_co2(int32_t ppm, const char *hint)
{
    const co2_level_t l = co2_level_of(ppm);

    set_label_int(s_ui->Core2_env_co2_v, ppm);
    lv_label_set_text(s_ui->Core2_env_co2_lv, l.name);
    lv_obj_set_style_text_color(s_ui->Core2_env_co2_lv, lv_color_hex(l.color),
                                LV_PART_MAIN | LV_STATE_DEFAULT);
    /* 量程条：bar_fill 与 bar_bg 同原点，只改宽度和颜色 */
    lv_obj_set_width(s_ui->Core2_env_bar_fill, co2_bar_width(ppm));
    lv_obj_set_style_bg_color(s_ui->Core2_env_bar_fill, lv_color_hex(l.color),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
    if (hint != NULL)
    {
        lv_label_set_text(s_ui->Core2_env_co2_hint, hint);
    }
}

static void ui_apply_temp(float t, const char *hint)
{
    set_label_f1(s_ui->Core2_env_temp_v, t);
    if (hint != NULL)
    {
        lv_label_set_text(s_ui->Core2_env_temp_h, hint);
    }
}

static void ui_apply_rh(float rh)
{
    set_label_int(s_ui->Core2_env_hum_v, (int32_t)(rh + 0.5f));
}

/* 设计稿里的 612 / 26.5 / 45 是占位，不是测量值。第一帧到来之前改成 --。 */
static void ui_show_unmeasured(void)
{
    lv_label_set_text(s_ui->Core2_env_co2_v, TXT_NO_VALUE);
    lv_label_set_text(s_ui->Core2_env_temp_v, TXT_NO_VALUE);
    lv_label_set_text(s_ui->Core2_env_hum_v, TXT_NO_VALUE);
    lv_label_set_text(s_ui->Core2_env_co2_lv, TXT_NO_VALUE);
    lv_obj_set_style_text_color(s_ui->Core2_env_co2_lv, lv_color_hex(0x606A76),
                                LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(s_ui->Core2_env_co2_hint, TXT_NO_VALUE);
    lv_label_set_text(s_ui->Core2_env_temp_h, TXT_NO_VALUE);
    lv_obj_set_width(s_ui->Core2_env_bar_fill, 0);
}

static void set_text_style_color(lv_obj_t *o, uint32_t c)
{
    lv_obj_set_style_text_color(o, lv_color_hex(c), LV_PART_MAIN | LV_STATE_DEFAULT);
}

/* ------------------------------------------------------------------ */
/* 底栏左侧：传感器状态 + 上行状态                                       */
/* ------------------------------------------------------------------ */
/* 以前这儿只写传感器状态，于是「网关一包都没回」的时候左边仍是
   「CO2 传感器 · 在线」—— 读数根本出不去，这个"在线"会误导。
   现在按优先级：传感器不在线（原状态、灰点）> 在线但连续 N 包没 ACK
   （「上行连接中断」、琥珀点）> 都正常（「在线」、绿点）。 */
#define LINK_NOACK_SHOW 3

static const char *s_bot_txt = TXT_SENSOR_ONLINE;
static uint32_t s_ack_fail_streak = 0; /* 连续没有 MAC 层 ACK 的包数 */

static void bot_status_refresh(void)
{
    if (s_ui == NULL || s_ui->Core2_env_bot_sensor == NULL)
    {
        return;
    }

    const bool online = (s_bot_txt == TXT_SENSOR_ONLINE);
    const bool link_down = online && s_ack_fail_streak >= LINK_NOACK_SHOW;
    const char *txt = link_down ? TXT_LINK_DOWN : s_bot_txt;
    const uint32_t fg = (online && !link_down) ? COLOR_GOOD : COLOR_WARN;
    const uint32_t dot = (online && !link_down) ? COLOR_GOOD
                         : (link_down ? COLOR_WARN : COLOR_GRAY);

    lv_label_set_text(s_ui->Core2_env_bot_sensor, txt);
    set_text_style_color(s_ui->Core2_env_bot_sensor, fg);
    lv_obj_set_style_bg_color(s_ui->Core2_env_bot_dot, lv_color_hex(dot),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
}

/* 所有"传感器状态"都从这里写，好让上行故障能盖掉「在线」 */
static void bot_status_set(const char *txt)
{
    s_bot_txt = txt;
    bot_status_refresh();
}

/* ------------------------------------------------------------------ */
/* C 键的可见反馈：三个读数闪一下品牌青                                  */
/* ------------------------------------------------------------------ */
/* 新帧还要等本周期测完（最多约 5s）。先闪一下，避免等的时候像没按到。
   C 键等帧的那几秒用 value_flash_begin_ms() 把高亮一直挂着 —— 数字持续是
   「刷新中」的颜色，比闪 0.6s 更不容易被误判成没响应。 */
#define FLASH_MS 600

static lv_obj_t *s_flash_obj[3];
static lv_color_t s_flash_col[3];
static bool s_flash_on = false;
static uint32_t s_flash_until = 0;

static void value_flash_begin_ms(uint32_t hold_ms)
{
    if (s_ui == NULL)
    {
        return;
    }

    lv_obj_t *objs[3] = {s_ui->Core2_env_co2_v, s_ui->Core2_env_temp_v,
                         s_ui->Core2_env_hum_v};

    for (int i = 0; i < 3; ++i)
    {
        s_flash_obj[i] = objs[i];
        /* 闪烁还没结束就再进一次时，当前颜色已经是青色，不能拿它当原色存 */
        if (!s_flash_on)
        {
            s_flash_col[i] = lv_obj_get_style_text_color(objs[i], LV_PART_MAIN);
        }
        lv_obj_set_style_text_color(objs[i], lv_color_hex(COLOR_ACCENT),
                                    LV_PART_MAIN | LV_STATE_DEFAULT);
    }
    s_flash_on = true;
    s_flash_until = millis() + hold_ms;
}

static void value_flash_begin(void)
{
    value_flash_begin_ms(FLASH_MS);
}

static void value_flash_tick(uint32_t now_ms)
{
    if (!s_flash_on || (int32_t)(now_ms - s_flash_until) < 0)
    {
        return;
    }
    for (int i = 0; i < 3; ++i)
    {
        if (s_flash_obj[i] != NULL)
        {
            lv_obj_set_style_text_color(s_flash_obj[i], s_flash_col[i],
                                        LV_PART_MAIN | LV_STATE_DEFAULT);
        }
    }
    s_flash_on = false;
}

/* ================================================================== */
#ifndef NATIVE_SDL
/* ==================== 实机：真值（传感器 / 电池 / RTC）============= */
/* ================================================================== */

/* 变化量对照：周期模式 5s 一帧 → 12 帧 ≈ 1 分钟 */
#define HIST_LEN 12

typedef struct
{
    int32_t ppm[HIST_LEN];
    float temp[HIST_LEN];
    int idx; /* 下一个写入位置；填满后它正好是"最旧的那条" */
    int filled;
} hist_t;

static hist_t s_hist;

/* 充电标志：设计稿里没这个控件，运行时在 header 的空档（副标题与电池图标之间，
   x=174..212）建一个小 label。没有 USB 供电就 HIDDEN（保留对象，不做 create/delete） */
static lv_obj_t *s_lbl_charge = NULL;

/* USB 供电状态（只在变化时打一行日志，免得每秒刷屏） */
static bool s_pwr_reported = false;
static bool s_usb_power = false;

/* ESP-NOW 上行计数。底栏「发送 / 失败」用这两个数，不再用传感器读写次数。
   发送 = 网关 MAC 层回了 ACK；失败 = 驱动拒收，或发出去没人应答。 */
static uint32_t s_tx_ok = 0;
static uint32_t s_tx_fail = 0;
static bool s_ack_wait = false;

static void link_label_refresh(void)
{
    char buf[48];
    snprintf(buf, sizeof(buf), "发送 %lu · 失败 %lu",
             (unsigned long)s_tx_ok, (unsigned long)s_tx_fail);
    lv_label_set_text(s_ui->Core2_env_bot_tx, buf);
}

static void link_poll_ack(void)
{
    if (!s_ack_wait || esp_now_ack_flag == CRC_NULL)
    {
        return;
    }
    s_ack_wait = false;
    if (esp_now_ack_flag == CRC_OK)
    {
        s_tx_ok++;
        s_ack_fail_streak = 0;
        printf("[ESP-NOW] 网关已应答（累计 %lu）\n", (unsigned long)s_tx_ok);
    }
    else
    {
        s_tx_fail++;
        if (s_ack_fail_streak < 255)
        {
            s_ack_fail_streak++;
        }
        printf("[ESP-NOW] 网关没有应答（连续 %lu 包 / 累计失败 %lu）。"
               "查网关是否上电、信道是否为 1、MAC 是否为 AA:BB:CC:DD:EE:%02X\n",
               (unsigned long)s_ack_fail_streak, (unsigned long)s_tx_fail, GTWY_MAC);
    }
    link_label_refresh();
    /* 连续几包没 ACK 就把底栏左侧从「在线」改成「上行连接中断」 */
    bot_status_refresh();
}

static void link_begin(void)
{
    beginFDRS();
    if (esp_now_is_peer_exist(gatewayAddress))
    {
        printf("[ESP-NOW] 网关 peer %02X:%02X:%02X:%02X:%02X:%02X 已注册\n",
               gatewayAddress[0], gatewayAddress[1], gatewayAddress[2],
               gatewayAddress[3], gatewayAddress[4], gatewayAddress[5]);
    }
    else
    {
        printf("[ESP-NOW] 网关 peer 没注册上，后面的包发不出去\n");
    }

    uint8_t ch = 0;
    wifi_second_chan_t sec = WIFI_SECOND_CHAN_NONE;
    if (esp_wifi_get_channel(&ch, &sec) == ESP_OK)
    {
        printf("[ESP-NOW] 信道=%u（须与网关同为 1）\n", ch);
    }
    link_label_refresh();
}

/* 一帧真值打包成三条 FDRS 读数：CO2_T=11 / TEMP_T=1 / HUMIDITY_T=3，id=READING_ID。 */
static void link_send(const scd4x_sample_t *s)
{
    loadFDRS((float)s->co2_ppm, CO2_T);
    loadFDRS(s->temp_c, TEMP_T);
    loadFDRS(s->rh_pct, HUMIDITY_T);

    esp_now_ack_flag = CRC_NULL;
    if (sendFDRSAsync())
    {
        s_ack_wait = true;
        printf("[ESP-NOW] 已交给射频  CO2=%ld  T=%.1f  RH=%.1f\n",
               (long)s->co2_ppm, (double)s->temp_c, (double)s->rh_pct);
    }
    else
    {
        s_tx_fail++;
        printf("[ESP-NOW] 驱动拒收，这一包没有进射频（累计失败 %lu）\n",
               (unsigned long)s_tx_fail);
        link_label_refresh();
    }
}

static void hist_push(int32_t ppm, float t)
{
    s_hist.ppm[s_hist.idx] = ppm;
    s_hist.temp[s_hist.idx] = t;
    s_hist.idx = (s_hist.idx + 1) % HIST_LEN;
    if (s_hist.filled < HIST_LEN)
    {
        ++s_hist.filled;
    }
}

static void charge_indicator_create(void)
{
    if (s_lbl_charge != NULL)
    {
        return;
    }
    s_lbl_charge = lv_label_create(s_ui->Core2_env);
    lv_obj_set_pos(s_lbl_charge, 174, 7);
    lv_obj_set_size(s_lbl_charge, 38, 19);
    lv_label_set_long_mode(s_lbl_charge, LV_LABEL_LONG_CLIP);
    lv_label_set_text(s_lbl_charge, TXT_CHARGING);
    set_text_style_color(s_lbl_charge, COLOR_ACCENT);
    lv_obj_set_style_text_font(s_lbl_charge, &lv_font_SourceHanSerifSC_Regular_11,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(s_lbl_charge, LV_TEXT_ALIGN_RIGHT,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(s_lbl_charge, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_flag(s_lbl_charge, LV_OBJ_FLAG_HIDDEN);
}

/* 稳定读数大约 29 ℃，比房间高了好几度。只减温度。
   不写进传感器偏移：芯片会按新温度把湿度重算高，湿度现在是对的。 */
#define TEMP_TRIM_C 4.0f

static void trim_temp(scd4x_sample_t *s)
{
    s->temp_c -= TEMP_TRIM_C;
}

/* ------------------------------------------------------------------ */
/* 数据更新进度条（CO2 卡中部：118x4 蓝条 + 倒计时「N s」）             */
/* ------------------------------------------------------------------ */
/* SCD40 周期模式 5s 出一帧：进度条走满 = 该来新帧了，来了就清零重走。
   C 键立即采集后同样清零 —— 手动刷和自动来这两种节奏在屏上一致。
   仿真没有真传感器，按演示轮播的 4s 节奏走，方便在 PC 上看动效。 */
#ifdef NATIVE_SDL
#define UPD_CYCLE_MS 4000
#else
#define UPD_CYCLE_MS 5000
#endif
#define UPD_BAR_MAX_W 118          /* = gui_guider 里 Core2_env_upd_bar_bg 的宽度 */

static uint32_t s_frame_ms = 0;    /* 最近一帧真值的时间戳 */
static bool s_frame_seen = false;  /* 出过真值帧没有（没出过就显示 --） */

/* 来了新帧：进度清零、倒计时回到整周期。真实读数与仿真换场景都走这里。 */
static void upd_bar_mark(void)
{
    char buf[8];

    s_frame_ms = millis();
    s_frame_seen = true;
    if (s_ui == NULL || s_ui->Core2_env_upd_bar_fill == NULL)
    {
        return;
    }
    lv_obj_set_width(s_ui->Core2_env_upd_bar_fill, 0);
    snprintf(buf, sizeof(buf), "%u s", (unsigned)(UPD_CYCLE_MS / 1000));
    lv_label_set_text(s_ui->Core2_env_upd_cd, buf);
}

/* 10 Hz 刷一次就够：进度条不要求逐帧。超过整周期（丢帧）就停在满格、倒计时 0 s。 */
static void upd_bar_tick(uint32_t now_ms)
{
    static uint32_t next = 0;
    char buf[8];
    uint32_t el;
    uint32_t left;

    if (s_ui == NULL || s_ui->Core2_env_upd_bar_fill == NULL)
    {
        return;
    }
    if ((int32_t)(now_ms - next) < 0)
    {
        return;
    }
    next = now_ms + 100;

    if (!s_frame_seen)
    {
        lv_obj_set_width(s_ui->Core2_env_upd_bar_fill, 0);
        lv_label_set_text(s_ui->Core2_env_upd_cd, "--");
        return;
    }

    el = now_ms - s_frame_ms;
    const bool overdue = (el >= UPD_CYCLE_MS);
    if (overdue)
    {
        el = UPD_CYCLE_MS;
    }
    lv_obj_set_width(s_ui->Core2_env_upd_bar_fill,
                     (int32_t)(UPD_BAR_MAX_W * el / UPD_CYCLE_MS));
    left = overdue ? 0 : (UPD_CYCLE_MS - el + 999) / 1000;
    snprintf(buf, sizeof(buf), "%u s", (unsigned)left);
    lv_label_set_text(s_ui->Core2_env_upd_cd, buf);
}

/* 上一帧成功读到的值。SCD4x 的读数缓冲「取走即清空」（数据手册 3.5.2：
   read_measurement 每个更新周期只能读一次，缓冲空时 NACK），所以 C 键在
   缓冲空的时候没法再跟芯片要一次旧值 —— 只能重发这个缓存。 */
static scd4x_sample_t s_last_sample;
static bool           s_last_valid = false;
static uint32_t       s_last_ms    = 0;

/* 一帧真值 → 界面（不动历史、不发包、不动进度条） */
static void ui_render_sample(const scd4x_sample_t *s)
{
    char hint[48];

    if (s_hist.filled < HIST_LEN)
    {
        /* 头一分钟还没有对照值，先别显示假的 delta */
        ui_apply_co2(s->co2_ppm, TXT_WARMUP);
        ui_apply_temp(s->temp_c, TXT_WARMUP);
    }
    else
    {
        const int32_t d_ppm = s->co2_ppm - s_hist.ppm[s_hist.idx];
        const float d_t = s->temp_c - s_hist.temp[s_hist.idx];

        snprintf(hint, sizeof(hint), "较 1 分钟前 %+ld", (long)d_ppm);
        ui_apply_co2(s->co2_ppm, hint);

        snprintf(hint, sizeof(hint), "较 1 分钟前 %+.1f ℃", (double)d_t);
        ui_apply_temp(s->temp_c, hint);
    }

    ui_apply_rh(s->rh_pct);

    bot_status_set(TXT_SENSOR_ONLINE);
}

/* 一帧真值 → 界面 + 推历史 + 上报 + 进度条清零（自动轮询与 C 键读到的真帧都走这里） */
static void ui_apply_sample(const scd4x_sample_t *s)
{
    hist_push(s->co2_ppm, s->temp_c);
    ui_render_sample(s);

    /* 底栏右侧是上行计数。数值先上屏，再交给 ESP-NOW；ACK 回来后 link_poll_ack 改数字。 */
    link_send(s);

    /* 这一帧已经上屏：进度条清零，重新等下一个 5s */
    upd_bar_mark();

    /* 缓存这一帧（已 trim 过）：C 键遇到空缓冲时靠它重新上报 */
    s_last_sample = *s;
    s_last_valid  = true;
    s_last_ms     = millis();
}

/* ------------------------------------------------------------------ */
/* USB 供电判定（充电标志的判据）                                       */
/* ------------------------------------------------------------------ */
/* AXP192 的电源状态寄存器 REG 0x00（片内比较器，跟 ADC 无关）：
     bit7 ACIN 作为电源 / bit6 ACIN 电压合格
     bit5 VBUS 作为电源 / bit4 VBUS 电压合格
     bit3 VBUS 低于 VHOLD / bit2 电池正在充电
   判"插没插 USB"靠 bit5/bit4；bit2 只代表电池有充电电流（充满了就为 0）。 */
#define AXP192_REG_STATUS 0x00

/* M5Unified 自己从不调 setAdcState()。VBUS 电压和电池充电电流都走 ADC，
   没使能时寄存器停在旧值。开机一次性把全部 ADC 打开，充电标志才读得到电流。 */
static void power_adc_enable(void)
{
#if defined(CONFIG_IDF_TARGET_ESP32)
    M5.Power.Axp192.setAdcState(true);
    printf("[PWR] AXP192 ADC 已使能（reg 0x82 = 0x%02X）\n",
           (unsigned)M5.Power.Axp192.readRegister8(0x82));
#endif
}

/* true = 有 USB / 外部电源在供电。raw 回传 REG 0x00 原始值（诊断用，可传 NULL） */
static bool usb_power_present(uint8_t *raw)
{
#if defined(CONFIG_IDF_TARGET_ESP32)
    /* Axp192 成员只在 ESP32 目标的 Power_Class 里存在（Core2 / Core / StickC） */
    const uint8_t st = (uint8_t)M5.Power.Axp192.readRegister8(AXP192_REG_STATUS);
    if (raw != NULL)
    {
        *raw = st;
    }
    return (st & 0x30) != 0; /* bit5 VBUS 存在 / bit4 VBUS 合格 */
#else
    if (raw != NULL)
    {
        *raw = 0;
    }
    return false;
#endif
}

/* M5Unified 0.1.6 的电压读数在 Axp192 上，单位是伏，这里换成毫伏给界面和日志用 */
static int axp_batt_mv(void)
{
#if defined(CONFIG_IDF_TARGET_ESP32)
    return (int)(M5.Power.Axp192.getBatteryVoltage() * 1000.0f);
#else
    return 0;
#endif
}

static int axp_vbus_mv(void)
{
#if defined(CONFIG_IDF_TARGET_ESP32)
    return (int)(M5.Power.Axp192.getVBUSVoltage() * 1000.0f);
#else
    return 0;
#endif
}

/* 「充电中」看电池充电电流，不看状态位。
   reg00 bit2（isCharging）和 bit5（VBUS 在位）在没充电时也会停在 1。 */
static bool battery_charging_now(void)
{
#if defined(CONFIG_IDF_TARGET_ESP32)
    const float ma = M5.Power.Axp192.getBatteryChargeCurrent();
    return axp_vbus_mv() > 4000 && ma > 30.0f;
#else
    return false;
#endif
}

/* 电池 + 充电标志：1s 刷一次就够 */
static void ui_apply_power(void)
{
    char buf[16];

    const int batt = (int)M5.Power.getBatteryLevel();
    if (batt >= 0) /* 读失败时 AXP192 返回 -1，读不到就别乱写界面 */
    {
        snprintf(buf, sizeof(buf), "%d%%", batt);
        lv_label_set_text(s_ui->Core2_env_lbl_batt, buf);
        /* 低电量把百分比染红；正常用设计稿原绿 */
        set_text_style_color(s_ui->Core2_env_lbl_batt,
                             (batt <= BATT_LOW_PCT) ? COLOR_ALARM : COLOR_GOOD);
    }

    /* 充电标志：VBUS 高于 4 V，并且充电电流大于约 30 mA。 */
    const int vbat = axp_batt_mv();
    const int vbus = axp_vbus_mv();
#if defined(CONFIG_IDF_TARGET_ESP32)
    const int chg_ma = (int)M5.Power.Axp192.getBatteryChargeCurrent();
#else
    const int chg_ma = 0;
#endif
    const bool charging = battery_charging_now();
    uint8_t st = 0;
    usb_power_present(&st);

    if (s_lbl_charge != NULL)
    {
        if (charging)
        {
            lv_obj_remove_flag(s_lbl_charge, LV_OBJ_FLAG_HIDDEN);
        }
        else
        {
            lv_obj_add_flag(s_lbl_charge, LV_OBJ_FLAG_HIDDEN);
        }
    }

    if (!s_pwr_reported || charging != s_usb_power)
    {
        s_pwr_reported = true;
        printf("[PWR] 电量 %d%%  电池 %d mV  VBUS %d mV  充电电流 %d mA  "
               "reg00=0x%02X(VBUS=%d 电流方向=%d)  -> %s\n",
               batt, vbat, vbus, chg_ma, (unsigned)st,
               (st >> 5) & 1, (st >> 2) & 1,
               charging ? "显示充电中" : "不显示充电中");
    }
    s_usb_power = charging;
}

/* ================================================================== */
/* 时钟：显示时间 = 板载 RTC（BM8563）优先；RTC 不可用则退回"编译时间+运行时长" */
/*                                                                   */
/* Core2 的 BM8563 在主电断开（没有独立纽扣电池）后会丢时间，板上又没有别的  */
/* 可信时间源（没有 NTP），所以：                                          */
/*                                                                       */
/*   1) 开机读一次 RTC，判断它可不可信：                                    */
/*        - 读不到 / 年不在 2020-2099 → 无效（从没校过、掉电归零）           */
/*        - voltLow 只打日志，不参与判定（原因见 clock_init）                */
/*        - 比"编译时刻"还早          → 陈旧（上次校时留下的旧值）           */
/*        - 比"编译时刻"晚一年以上    → 乱码年份                            */
/*      都不成立 → 保留不动（不抹掉断电前已经走出来的时长）                  */
/*   2) 不可信 → 用编译时间（__DATE__/__TIME__）写回 RTC                     */
/*   3) RTC 彻底不可用（isEnabled=false）→ 用编译时间设**系统时钟**，之后从   */
/*      系统时钟读（至少是个会走的表，不会永远停在设计稿的 10:24）            */
/*                                                                       */
/* ⚠️ 编译时间 = 编译这台电脑的本地时刻（custom.cpp 的 __DATE__/__TIME__）。  */
/*    编译完放几天才烧录，开机时间就会慢几天 —— 这是本方案固有的上限。        */
/*    要准：a) 串口手输 `T 18:44:00` / `T 2026-10-09 18:44:00`（见下），      */
/*           b) 以后接 NTP。                                             */
/* ================================================================== */

/* 1 = 每次开机都用编译时间覆写 RTC（可预期：时间 = 编译时刻 + 已运行时长）
   0 = 只在 RTC 不可信时才写（默认：能保住 RTC 自己走出来的时间） */
#define CLK_FORCE_SET_FROM_BUILD 0

/* 比编译时刻早超过这么多秒 → 判定 RTC 里是陈旧值（留出 编译→烧录 的时差） */
#define CLK_STALE_TOLERANCE_S 60

/* 比编译时刻晚超过这么多秒 → 判定 RTC 里是乱码/离谱年份。一年足够宽：
   本工程不会有"烧录后连续跑一年以上"的用法，真出现了也只是多校一次时 */
#define CLK_AHEAD_TOLERANCE_S (366LL * 86400)

typedef struct
{
    int y, mo, d, h, mi, s;
} wall_t;

/* days since 1970-01-01（Howard Hinnant 的 days_from_civil；避开 mktime/TZ） */
static int32_t days_from_civil(int y, int m, int d)
{
    y -= (m <= 2);
    const int32_t era = (y >= 0 ? y : y - 399) / 400;
    const uint32_t yoe = (uint32_t)(y - era * 400);
    const uint32_t doy = (153u * (uint32_t)(m + (m > 2 ? -3 : 9)) + 2u) / 5u
                       + (uint32_t)d - 1u;
    const uint32_t doe = yoe * 365u + yoe / 4u - yoe / 100u + doy;
    return era * 146097 + (int32_t)doe - 719468;
}

static int64_t wall_to_epoch(const wall_t *w)
{
    return (int64_t)days_from_civil(w->y, w->mo, w->d) * 86400
         + (int64_t)w->h * 3600 + (int64_t)w->mi * 60 + w->s;
}

/* 周几：0 = 周日（PCF8563/BM8563 的 weekDay 就是这么编的） */
static int weekday_sun0(int y, int m, int d)
{
    static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    if (m < 3)
    {
        --y;
    }
    return (int)((y + y / 4 - y / 100 + y / 400 + t[m - 1] + d) % 7);
}

static bool wall_time_ok(const wall_t *w)
{
    return w->y >= 2020 && w->y <= 2099 &&
           w->mo >= 1 && w->mo <= 12 &&
           w->d >= 1 && w->d <= 31 &&
           w->h >= 0 && w->h <= 23 &&
           w->mi >= 0 && w->mi <= 59;
}

static void wall_str(char *buf, size_t n, const wall_t *w)
{
    snprintf(buf, n, "%04d-%02d-%02d %02d:%02d:%02d",
             w->y, w->mo, w->d, w->h, w->mi, w->s);
}

/* __DATE__ = "Mmm dd yyyy"（日个位数时前面多一个空格）；__TIME__ = "hh:mm:ss" */
static bool build_time_wall(wall_t *w)
{
    static const char *const kMon[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                         "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    char mon[4] = {0};
    int i;

    if (sscanf(__DATE__, "%3s %d %d", mon, &w->d, &w->y) != 3 ||
        sscanf(__TIME__, "%d:%d:%d", &w->h, &w->mi, &w->s) != 3)
    {
        return false;
    }
    w->mo = 0;
    for (i = 0; i < 12; ++i)
    {
        if (strcmp(mon, kMon[i]) == 0)
        {
            w->mo = i + 1;
            break;
        }
    }
    return wall_time_ok(w);
}

static bool rtc_read_wall(wall_t *w)
{
    m5::rtc_date_t d;
    m5::rtc_time_t t;

    if (!M5.Rtc.isEnabled() || !M5.Rtc.getDate(&d) || !M5.Rtc.getTime(&t))
    {
        return false;
    }
    w->y = (int)d.year;
    w->mo = (int)d.month;
    w->d = (int)d.date;
    w->h = (int)t.hours;
    w->mi = (int)t.minutes;
    w->s = (int)t.seconds;
    return true;
}

/* 注意：RTC_Class::setDateTime() 返回 **void**（不返回成败），只能写完回读确认 */
static bool rtc_write_wall(const wall_t *w)
{
    wall_t chk;
    const m5::rtc_date_t d((int16_t)w->y, (int8_t)w->mo, (int8_t)w->d,
                           (int8_t)weekday_sun0(w->y, w->mo, w->d));
    const m5::rtc_time_t t((int8_t)w->h, (int8_t)w->mi, (int8_t)w->s);

    if (!M5.Rtc.isEnabled())
    {
        return false;
    }
    M5.Rtc.setDate(&d);
    M5.Rtc.setTime(&t);
    return rtc_read_wall(&chk) &&
           chk.y == w->y && chk.mo == w->mo && chk.d == w->d &&
           chk.h == w->h && chk.mi == w->mi;
}

/* 系统时钟（ESP newlib）：按 UTC 写、用 gmtime_r 读 —— 整条链路不碰 IDF 的
   TZ 配置，取回来的就是写进去的那组数字 */
static void sysclock_set_wall(const wall_t *w)
{
    struct timeval tv;
    tv.tv_sec = (time_t)wall_to_epoch(w);
    tv.tv_usec = 0;
    settimeofday(&tv, nullptr);
}

static bool sysclock_read_wall(wall_t *w)
{
    const time_t now = time(nullptr);
    struct tm tmv;

    if (now <= 0 || gmtime_r(&now, &tmv) == nullptr)
    {
        return false;
    }
    w->y = tmv.tm_year + 1900;
    w->mo = tmv.tm_mon + 1;
    w->d = tmv.tm_mday;
    w->h = tmv.tm_hour;
    w->mi = tmv.tm_min;
    w->s = tmv.tm_sec;
    return true;
}

/* 当前时间源：true = 板载 RTC，false = 系统时钟 */
static bool s_clock_from_rtc = false;

static bool clock_now(wall_t *w)
{
    return (s_clock_from_rtc ? rtc_read_wall(w) : sysclock_read_wall(w))
           && wall_time_ok(w);
}

/* 开机定时间源（custom_init 里调一次） */
static void clock_init(void)
{
    char t1[24] = "(无效)";
    char t2[24] = "(无效)";
    wall_t b;
    wall_t r;
    bool need_set = false;
    const char *why = "";
    const bool rtc_on = M5.Rtc.isEnabled();
    const bool have_build = build_time_wall(&b);
    bool rtc_ok;

    if (rtc_on)
    {
        const bool low = M5.Rtc.getVoltLow();
        printf("[CLK] 板载 RTC 已启用  voltLow=%d\n", (int)low);
    }
    else
    {
        printf("[CLK] 板载 RTC 未启用（M5.config().internal_rtc ? In_I2C ?）\n");
    }

    if (have_build)
    {
        wall_str(t1, sizeof(t1), &b);
        printf("[CLK] 编译时间 %s\n", t1);
    }
    else
    {
        printf("[CLK] 编译时间解析失败：%s %s\n", __DATE__, __TIME__);
    }

    rtc_ok = rtc_read_wall(&r) && wall_time_ok(&r);
    if (rtc_on)
    {
        if (rtc_ok)
        {
            wall_str(t2, sizeof(t2), &r);
            printf("[CLK] RTC 现值 %s\n", t2);
        }
        else
        {
            printf("[CLK] RTC 现值无效（读不到 / 年份不在 2020-2099）\n");
        }
    }

    /* 要不要用编译时间写 RTC
       —— 判据只看"这值像不像一个正常走着的表"：
            · 读不到 / 年份不在 2020-2099     → 不可信
            · 比编译时刻还早（陈旧值）         → 不可信
              （旧固件留下的校时值一定早于本次编译时刻，正好落这条）
            · 比编译时刻晚一年以上（乱码年份）  → 不可信
          三条都不成立 → RTC 一直在正常走，保留（这样断电前走出来的时间不会被抹掉）。
          voltLow 只打日志、不参与判定：BM8563 的 VL 位不一定会被写时间清掉，
          拿它当判据会导致每次开机都覆写、把走过的时长抹掉。 */
    if (rtc_on && have_build)
    {
        const int64_t eb = wall_to_epoch(&b);
        const int64_t er = wall_to_epoch(&r);

        if (CLK_FORCE_SET_FROM_BUILD)
        {
            need_set = true;
            why = "强制覆写";
        }
        else if (!rtc_ok)
        {
            need_set = true;
            why = "RTC 无效";
        }
        else if (er < eb - CLK_STALE_TOLERANCE_S)
        {
            need_set = true;
            why = "RTC 比编译时刻还早（旧固件留下的陈旧值）";
        }
        else if (er > eb + CLK_AHEAD_TOLERANCE_S)
        {
            need_set = true;
            why = "RTC 比编译时刻晚一年以上（乱码年份）";
        }
        else
        {
            printf("[CLK] RTC 在合理范围内 → 判定它在正常走，保留不动\n");
            printf("[CLK]   若显示的时间不对，串口输一个 `T` 就用编译时间覆盖它\n");
        }
    }

    if (need_set)
    {
        printf("[CLK] 用编译时间写 RTC（%s）：%s  ->  %s\n", why, t2, t1);
        if (rtc_write_wall(&b))
        {
            rtc_ok = rtc_read_wall(&r);
            wall_str(t2, sizeof(t2), &r);
            printf("[CLK] 写后回读 %s（%s）\n", t2, rtc_ok ? "一致" : "不一致，写入没生效!");
        }
        else
        {
            rtc_ok = false;
            printf("[CLK] 写 RTC 失败（I2C 不通？）\n");
        }
    }

    if (rtc_on && rtc_ok)
    {
        s_clock_from_rtc = true;
        M5.Rtc.setSystemTimeFromRtc(); /* 顺手把系统时钟也对齐 */
        printf("[CLK] 时间源 = 板载 RTC\n");
    }
    else if (have_build)
    {
        s_clock_from_rtc = false;
        sysclock_set_wall(&b); /* 按编译时间播种；之后靠 ESP 自己的时钟走 */
        printf("[CLK] 时间源 = 系统时钟（已按编译时间播种）\n");
    }
    else
    {
        s_clock_from_rtc = false;
        printf("[CLK] 没有可用时间源 → 保留设计稿的 10:24\n");
    }
}

/* 只改 hh:mm 那个 label；读不到就保持原值（不写 00:00 之类） */
static void ui_apply_time(void)
{
    char buf[16];
    wall_t w;

    if (!clock_now(&w))
    {
        return;
    }
    snprintf(buf, sizeof(buf), "%02d:%02d", w.h, w.mi);
    lv_label_set_text(s_ui->Core2_env_lbl_time, buf);
}

/* 串口/按键共用的状态报告 */
static void print_calibration(void)
{
    scd4x_cal_t cal;

    scd4x_get_calibration(&cal);
    if (cal.has_offset)
    {
        printf("[CO2] 温度偏移 = %.2f ℃（输出 = 测量 - 偏移；读数偏低就减小它）\n",
               (double)cal.temp_offset_c);
    }
    else
    {
        printf("[CO2] 温度偏移还没读到\n");
    }
    if (cal.has_altitude)
    {
        printf("[CO2] 海拔 = %u m（默认 0。人在高处又不设，CO2 会偏低）\n",
               (unsigned)cal.altitude_m);
    }
    if (cal.has_asc)
    {
        printf("[CO2] 自动基线 ASC = %s（长期密闭建议关掉）\n",
               cal.asc_enabled ? "开" : "关");
    }
}

static void report_status(void)
{
    printf("[FW] Core2_env %s  build %s\n", FW_VERSION, FW_BUILD_STAMP);

    char t[24];
    wall_t w;
    uint8_t st = 0;
    const bool usb = usb_power_present(&st);

    printf("[PWR] 电量 %ld%%  电池 %d mV  VBUS %d mV  充电电流 %d mA  状态位 %d (0=放电 1=充电 2=未知)\n",
           (long)M5.Power.getBatteryLevel(),
           axp_batt_mv(), axp_vbus_mv(),
#if defined(CONFIG_IDF_TARGET_ESP32)
           (int)M5.Power.Axp192.getBatteryChargeCurrent(),
#else
           0,
#endif
           (int)M5.Power.isCharging());
    printf("[PWR] AXP192 reg00=0x%02X  VBUS存=%d 合格=%d 电池在充电=%d  -> %s\n",
           (unsigned)st, (st >> 5) & 1, (st >> 4) & 1, (st >> 2) & 1,
           usb ? "USB 供电" : "电池供电");
    printf("[LINK] 上行 发送 %lu / 失败 %lu / 连续失败 %lu%s\n",
           (unsigned long)s_tx_ok, (unsigned long)s_tx_fail,
           (unsigned long)s_ack_fail_streak,
           s_ack_fail_streak >= LINK_NOACK_SHOW ? "（底栏显示「上行连接中断」）" : "");

    if (scd4x_is_online())
    {
        print_calibration();
    }

    if (clock_now(&w))
    {
        wall_str(t, sizeof(t), &w);
        printf("[CLK] 现在 %s  （源 = %s）\n", t,
               s_clock_from_rtc ? "板载 RTC" : "系统时钟");
    }
    else
    {
        printf("[CLK] 现在读不到时间（源 = %s）\n",
               s_clock_from_rtc ? "板载 RTC" : "系统时钟");
    }
}

/* ------------------------------------------------------------------ */
/* 串口命令行（只有实机有）                                              */
/*   ?                            电源 + 校准缓存 + 时间                   */
/*   T / T 18:44[:ss] / T 日期 时间  校时                                 */
/*   CAL                          打印芯片校准说明                         */
/*   O [Δ]                        温度偏移。Δ = 读数比真实高多少 ℃         */
/*   FRC <ppm>                    CO2 强制校准到该浓度（须已连续测满 3 分钟）*/
/*   ASC 0|1                      关/开自动基线                            */
/*   ALT <米>                     海拔，默认 0                             */
/*   RESET YES                    校准恢复出厂                             */
/* ------------------------------------------------------------------ */
static void cli_apply_time(wall_t *w)
{
    char t[24];

    wall_str(t, sizeof(t), w);
    if (!wall_time_ok(w))
    {
        printf("[CLK] 时间不合法：%s\n", t);
        return;
    }

    if (M5.Rtc.isEnabled() && rtc_write_wall(w))
    {
        s_clock_from_rtc = true;
        M5.Rtc.setSystemTimeFromRtc();
        printf("[CLK] 已校时（RTC）：%s\n", t);
    }
    else
    {
        s_clock_from_rtc = false;
        sysclock_set_wall(w);
        printf("[CLK] RTC 不可用 → 已设系统时钟：%s（断电即失效）\n", t);
    }
    ui_apply_time();
}

/* 温度偏移：把「当前读数比真实温度高多少」补进传感器（Sensirion 官方机制）。
   为什么不在上层做减法：SCD4x 的湿度是用（修正后的）温度算出来的，
   写进传感器的偏移会连湿度一起修正；上层减法只动温度显示。
   偏移本身只能在传感器空闲时读，测着的时候去读会被拒绝，所以用开机时的缓存。 */
static void mark_remeasure(void);

static void cli_temp_offset(const char *p)
{
    scd4x_cal_t cal;
    scd4x_get_calibration(&cal);

    if (!cal.has_offset)
    {
        printf("[CO2] 还没有温度偏移读数 —— 传感器不在线？先按 `?` 看状态\n");
        return;
    }
    const float cur = cal.temp_offset_c;
    printf("[CO2] 传感器当前温度偏移 = %.2f ℃（输出温度 = 测量温度 - 偏移）\n", (double)cur);

    while (*p == ' ' || *p == '\t')
    {
        ++p;
    }
    if (*p == '\0')
    {
        printf("[CO2] 用法：O <Δ>，Δ = 当前读数比真实温度高多少 ℃（偏低就输负数）\n");
        printf("[CO2]       例：界面 32 ℃、参考 28 ℃ → `O 4`；界面 19 ℃、参考 25 ℃ → `O -6`\n");
        return;
    }

    float delta = 0.0f;
    if (sscanf(p, "%f", &delta) != 1 || delta <= -10.0f || delta >= 20.0f)
    {
        printf("[CO2] Δ 不合法：%s（应在 -10 ~ 20 ℃ 之间）\n", p);
        return;
    }

    float want = cur + delta;
    if (want < 0.0f)
    {
        printf("[CO2] 偏移不能为负，将写成 0 ℃。减到 0 仍偏低，就不是温度偏移能补的\n");
        want = 0.0f;
    }
    printf("[CO2] 写入新偏移 %.2f ℃（= 旧 %.2f + %+.2f），重启周期测量…\n",
           (double)want, (double)cur, (double)delta);
    if (!scd4x_set_temperature_offset(want))
    {
        printf("[CO2] 写入失败（传感器掉线了？）\n");
        bot_status_set(TXT_SENSOR_OFFLINE);
        return;
    }
    mark_remeasure();

    scd4x_get_calibration(&cal);
    if (cal.has_offset)
    {
        const float d = cal.temp_offset_c - want;
        printf("[CO2] 写后读回 %.2f ℃  %s\n", (double)cal.temp_offset_c,
               (d > -0.5f && d < 0.5f) ? "一致" : "不一致（写入可能没生效）");
    }
    printf("[CO2] 已持久化到传感器 EEPROM —— 调准后就别再反复写（NVM 有磨损）\n");
    printf("[CO2] 第一帧约 5s 后到。刚停过测量的话，FRC 要重新等满 3 分钟\n");
}

/* 停过测量之后，旧的「较 1 分钟前」没有对照意义 */
static void mark_remeasure(void)
{
    memset(&s_hist, 0, sizeof(s_hist));
    /* 改了偏移/海拔/FRC 或重开过测量：旧读数不再可信，C 键的缓存也一起作废 */
    s_last_valid = false;
    lv_label_set_text(s_ui->Core2_env_co2_hint, TXT_WARMUP);
    lv_label_set_text(s_ui->Core2_env_temp_h, TXT_WARMUP);
    bot_status_set(scd4x_is_online() ? TXT_SENSOR_ONLINE : TXT_SENSOR_OFFLINE);
}

static bool word_is(const char *cmd, const char *word, const char **rest)
{
    size_t n = 0;

    while (word[n] != '\0')
    {
        char a = cmd[n];
        char b = word[n];
        if (a >= 'A' && a <= 'Z')
        {
            a = (char)(a - 'A' + 'a');
        }
        if (b >= 'A' && b <= 'Z')
        {
            b = (char)(b - 'A' + 'a');
        }
        if (a == '\0' || a != b)
        {
            return false;
        }
        ++n;
    }
    if (cmd[n] != '\0' && cmd[n] != ' ' && cmd[n] != '\t')
    {
        return false;
    }
    while (cmd[n] == ' ' || cmd[n] == '\t')
    {
        ++n;
    }
    if (rest != nullptr)
    {
        *rest = cmd + n;
    }
    return true;
}

static void cli_cal_help(void)
{
    print_calibration();
    printf("[CO2] 湿度没有单独的校准，只跟着温度偏移走\n");
    printf("[CO2]   O <Δ>      Δ = 当前温度比真实高多少 ℃，偏低就输负数。例：O -3\n");
    printf("[CO2]   FRC <ppm>  把 CO2 校准到这个浓度。先在该环境连续测满 3 分钟\n");
    printf("[CO2]              户外新鲜空气一般 FRC 420。允许 400~2000\n");
    printf("[CO2]   ASC 0|1    关/开自动基线。舱里长期密闭用 ASC 0\n");
    printf("[CO2]   ALT <米>   海拔。默认 0，按当地海拔设\n");
    printf("[CO2]   RESET YES  清掉上述校准，恢复出厂。先打 RESET 只会提示，不会执行\n");
    printf("[CO2] O / ASC / ALT / RESET 都会停测再开，做完要重新等 3 分钟才能 FRC\n");
}

static void cli_frc(const char *p)
{
    int ppm = 0;
    int16_t corr = 0;

    if (p[0] == '\0')
    {
        printf("[CO2] 用法：FRC <ppm>。先在目标环境连续测满 3 分钟，ppm 填那里的真实浓度\n");
        printf("[CO2]       户外新鲜空气一般是 FRC 420\n");
        return;
    }
    if (sscanf(p, "%d", &ppm) != 1 || ppm < 400 || ppm > 2000)
    {
        printf("[CO2] ppm 不合法：%s（应在 400 ~ 2000）\n", p);
        return;
    }
    printf("[CO2] 强制校准到 %d ppm …\n", ppm);
    if (!scd4x_force_recalibrate((uint16_t)ppm, &corr))
    {
        printf("[CO2] 失败。周期测量还不满 3 分钟、中途停过测，或传感器不在线\n");
        return;
    }
    printf("[CO2] 成功，修正量 %+d ppm，已写入传感器。下一帧约 5 秒后按新基线出数\n",
           (int)corr);
}

static void cli_asc(const char *p)
{
    int v = -1;

    if (sscanf(p, "%d", &v) != 1 || (v != 0 && v != 1))
    {
        printf("[CO2] 用法：ASC 0 关闭，ASC 1 打开\n");
        return;
    }
    printf("[CO2] 正在%s自动基线…\n", v ? "打开" : "关闭");
    if (!scd4x_set_asc_enabled(v == 1))
    {
        printf("[CO2] 写入失败\n");
        bot_status_set(TXT_SENSOR_OFFLINE);
        return;
    }
    mark_remeasure();
    printf("[CO2] ASC 已%s并保存。第一帧约 5 秒后到\n", v ? "打开" : "关闭");
}

static void cli_alt(const char *p)
{
    int meters = -1;

    if (sscanf(p, "%d", &meters) != 1 || meters < 0 || meters > 5000)
    {
        printf("[CO2] 用法：ALT <米>，0 ~ 5000。例如贵阳附近 ALT 1000\n");
        return;
    }
    printf("[CO2] 正在把海拔写成 %d m …\n", meters);
    if (!scd4x_set_altitude((uint16_t)meters))
    {
        printf("[CO2] 写入失败\n");
        bot_status_set(TXT_SENSOR_OFFLINE);
        return;
    }
    mark_remeasure();
    printf("[CO2] 海拔已写成 %d m 并保存。第一帧约 5 秒后到\n", meters);
}

static void cli_factory_reset(const char *p)
{
    if (!(p[0] == 'Y' || p[0] == 'y') || !(p[1] == 'E' || p[1] == 'e') ||
        !(p[2] == 'S' || p[2] == 's') || p[3] != '\0')
    {
        printf("[CO2] 这会清掉温度偏移、海拔、CO2 强制校准和自动基线的历史，回到出厂。\n");
        printf("[CO2] 确认执行再输入：RESET YES\n");
        return;
    }
    printf("[CO2] 正在恢复出厂（约 2 秒）…\n");
    if (!scd4x_factory_reset())
    {
        printf("[CO2] 恢复出厂失败\n");
        bot_status_set(TXT_SENSOR_OFFLINE);
        return;
    }
    mark_remeasure();
    print_calibration();
    printf("[CO2] 已恢复出厂。温度偏移应在 4 ℃ 附近。校 CO2：稳定环境测满 3 分钟后 FRC <ppm>\n");
}

/* 缓冲里如果有未读帧，读出来。读数已经 trim。没有新帧返回 false。 */
static bool take_ready_sample(scd4x_sample_t *out)
{
    if (!scd4x_data_ready())
    {
        return false;
    }
    /* 失败不在这里打印：等待循环里每 40ms 会再问一次，避免刷屏 */
    if (!scd4x_read(out) || out->co2_ppm <= 0)
    {
        return false;
    }
    trim_temp(out);
    return true;
}

static void publish_sample(const scd4x_sample_t *s, const char *how)
{
    const bool has_prev = s_last_valid;
    long d_ppm = 0;
    double d_t = 0.0;
    double d_rh = 0.0;
    double gap_s = 0.0;

    if (has_prev)
    {
        d_ppm = (long)s->co2_ppm - (long)s_last_sample.co2_ppm;
        d_t = (double)(s->temp_c - s_last_sample.temp_c);
        d_rh = (double)(s->rh_pct - s_last_sample.rh_pct);
        gap_s = (double)(millis() - s_last_ms) / 1000.0;
    }

    ui_apply_sample(s); /* 推历史 + 刷屏 + 发一包 + 进度条清零 */
    value_flash_begin();

    /* 把「这一帧和上一帧差多少」打出来：默认 5s 一帧，环境不变时三个数
       本来就一模一样，看日志比看屏更容易分清「没刷新」和「刷新了但值没变」。 */
    if (has_prev)
    {
        printf("[CO2] C 刷新（%s）: %ld ppm  %.1f C  %.1f %%RH"
               "  Δ %+ld ppm / %+.2f C / %+.2f %%RH  （距上帧 %.1f s）\n",
               how, (long)s->co2_ppm, (double)s->temp_c, (double)s->rh_pct,
               d_ppm, d_t, d_rh, gap_s);
    }
    else
    {
        printf("[CO2] C 刷新（%s）: %ld ppm  %.1f C  %.1f %%RH（首帧）\n",
               how, (long)s->co2_ppm, (double)s->temp_c, (double)s->rh_pct);
    }
}

/* 等新帧的这几秒里主循环进不来，这里自己把界面、射频和电源喂上。 */
static void sample_wait_pump(uint32_t *next_sys)
{
    const uint32_t now = millis();

    M5.update();
    if ((int32_t)(now - *next_sys) >= 0)
    {
        *next_sys = now + 1000;
        ui_apply_power();
        ui_apply_time();
    }
    upd_bar_tick(now);
    value_flash_tick(now);
    link_poll_ack();
    loopFDRS();
    lv_timer_handler();
}

/* 立即上报一次（C 键与串口 `C` 命令共用）。
 *
 * SCD4x 的 read_measurement 是「取走即清空」：每个 5s 更新周期只能读一次，
 * 缓冲空时芯片直接 NACK（数据手册 3.5.2）。主循环每 200ms 问一次 data-ready，
 * 一有帧就取走了，所以按 C 时缓冲通常是空的。
 * 这时如果把上一帧缓存再画一遍，三个数和屏幕上完全一样，看起来就像没刷新。
 * SCD40 没有单次测量，最快也要等本周期那一帧（最多约 5s）。等到再上屏。
 *
 * ⚠️ 为什么按压瞬间一定要 upd_bar_mark()：
 *   以前归零放在「拿到帧之后」，等待的这几秒里进度条还按原相位继续走，
 *   屏幕上除了闪一下颜色没有任何变化 —— 用户以为没响应。
 *   现在按下去就把进度条和倒计时清零，从这一刻重走一个完整 5s 周期，
 *   末尾那一帧上屏 = 用户熟悉的「5s 到点刷新」。 */
static bool s_sample_busy = false;

static void sample_now(void)
{
    scd4x_sample_t s;

    if (s_sample_busy)
    {
        return;
    }
    s_sample_busy = true;

    /* 立刻把「时间基准」重置：进度条清零 + 倒计时回到 5 s。
       这是按 C 最直观的可见反馈，不依赖数值有没有变化。 */
    upd_bar_mark();

    /* 读数持续高亮到拿到帧为止（最多约 5.6s）：一眼能看出"正在刷新" */
    value_flash_begin_ms(5800);
    lv_timer_handler();

    if (!scd4x_is_online() && !scd4x_probe())
    {
        printf("[CO2] 立即刷新：传感器不在线\n");
        bot_status_set(TXT_SENSOR_OFFLINE);
        s_sample_busy = false;
        return;
    }

    if (take_ready_sample(&s))
    {
        publish_sample(&s, "缓冲里的新帧");
        s_sample_busy = false;
        return;
    }

    printf("[CO2] C 刷新：缓冲无新帧，等待本周期测量（最多约 5 秒）\n");
    lv_label_set_text(s_ui->Core2_env_co2_hint, TXT_WARMUP);
    lv_label_set_text(s_ui->Core2_env_temp_h, TXT_WARMUP);
    lv_timer_handler();

    uint32_t next_sys = millis() + 1000;
    const uint32_t deadline = millis() + 5600;
    while ((int32_t)(millis() - deadline) < 0)
    {
        delay(40);
        sample_wait_pump(&next_sys);
        if (take_ready_sample(&s))
        {
            publish_sample(&s, "等到的新帧");
            s_sample_busy = false;
            return;
        }
    }

    printf("[CO2] C 刷新：超过 5 秒仍没有新帧（读失败累计 %lu）\n",
           (unsigned long)scd4x_error_count());
    if (s_last_valid)
    {
        /* 超时才退回缓存，避免副标题一直停在「采集稳定中」 */
        ui_render_sample(&s_last_sample);
        link_send(&s_last_sample);
        upd_bar_mark();
        value_flash_begin();
    }
    else
    {
        lv_label_set_text(s_ui->Core2_env_co2_hint, TXT_NOT_READY);
    }
    s_sample_busy = false;
}

static void cli_handle(char *cmd)
{
    while (*cmd == ' ' || *cmd == '\t')
    {
        ++cmd;
    }

    if (*cmd == '?' || *cmd == 'h' || *cmd == 'H')
    {
        report_status();
        return;
    }

    /* 单个 C：等到新的一帧再刷新（= 按 C 键）。必须要求 cmd[1]=='\0'，
       否则会和 CAL 的 c 撞车。 */
    if ((*cmd == 'c' || *cmd == 'C') && cmd[1] == '\0')
    {
        sample_now();
        return;
    }

    if (*cmd == 'o' || *cmd == 'O')
    {
        cli_temp_offset(cmd + 1);
        return;
    }

    if (*cmd == 't' || *cmd == 'T')
    {
        int y = 0, mo = 0, d = 0, h = 0, mi = 0, s = 0;
        const char *p = cmd + 1;
        wall_t w;

        while (*p == ' ' || *p == '\t')
        {
            ++p;
        }

        if (*p == '\0') /* 只输 T：用编译时间校时 */
        {
            if (!build_time_wall(&w))
            {
                printf("[CLK] 编译时间解析失败\n");
                return;
            }
            cli_apply_time(&w);
            return;
        }

        if (sscanf(p, "%d-%d-%d %d:%d:%d", &y, &mo, &d, &h, &mi, &s) >= 5)
        {
            w.y = y;
            w.mo = mo;
            w.d = d;
            w.h = h;
            w.mi = mi;
            w.s = s;
            cli_apply_time(&w);
            return;
        }

        if (sscanf(p, "%d:%d:%d", &h, &mi, &s) >= 2)
        {
            wall_t cur;
            if (!clock_now(&cur)) /* 只给时分 → 日期沿用当前时钟 */
            {
                printf("[CLK] 取不到当天日期，请用 'T YYYY-MM-DD HH:MM:SS'\n");
                return;
            }
            w = cur;
            w.h = h;
            w.mi = mi;
            w.s = s;
            cli_apply_time(&w);
            return;
        }

        printf("[CLK] 用法：T | T 18:44[:00] | T 2026-10-09 18:44[:00]\n");
        return;
    }

    {
        const char *rest = cmd;
        if (word_is(cmd, "cal", &rest))
        {
            cli_cal_help();
            return;
        }
        if (word_is(cmd, "frc", &rest))
        {
            cli_frc(rest);
            return;
        }
        if (word_is(cmd, "asc", &rest))
        {
            cli_asc(rest);
            return;
        }
        if (word_is(cmd, "alt", &rest))
        {
            cli_alt(rest);
            return;
        }
        if (word_is(cmd, "reset", &rest))
        {
            cli_factory_reset(rest);
            return;
        }
    }

    printf("[CLI] 未知命令 `%s`；可用：?  C  CAL  T [时间]  O [Δ]  FRC <ppm>  ASC 0|1  ALT <米>  RESET YES\n", cmd);
}

/* 非阻塞收行；换行触发一次处理。行太长就丢弃重来。 */
static void serial_poll(void)
{
    static char line[48];
    static uint8_t n = 0;

    while (Serial.available() > 0)
    {
        const int c = Serial.read();
        if (c < 0)
        {
            break;
        }
        if (c == '\r' || c == '\n')
        {
            if (n > 0)
            {
                line[n] = '\0';
                cli_handle(line);
                n = 0;
            }
            continue;
        }
        if (n < (uint8_t)(sizeof(line) - 1))
        {
            line[n++] = (char)c;
        }
        else
        {
            n = 0;
        }
    }
}

/* ================================================================== */
#else /* NATIVE_SDL */
/* ==================== 仿真：演示数据 + 主机时钟 ==================== */
/* ================================================================== */

/* 三组假数据：正好覆盖 良好 / 偏高 / 预警 三档配色与量程条长短 */
typedef struct
{
    const char *hint; /* CO2 副标题 */
    int32_t ppm;
    float temp_c;
    const char *temp_h;
    float rh_pct;
} demo_scene_t;

static const demo_scene_t kScenes[] = {
    {"较 5 分钟前 +8", 612, 26.5f, "较 10 分钟前 +0.8 ℃", 45.0f},
    {"较 5 分钟前 +120", 982, 27.8f, "较 10 分钟前 +1.5 ℃", 58.0f},
    {"超过 1500 上限", 1640, 30.2f, "较 10 分钟前 +3.1 ℃", 71.0f},
};
#define SCENE_CNT (int)(sizeof(kScenes) / sizeof(kScenes[0]))

static int s_scene = 0;
/* C 键在当前场景上的步进。同一组数再画一遍时文本不变，LVGL 不会重绘。 */
static int s_sim_bump = 0;

static void apply_scene(void)
{
    const demo_scene_t *s = &kScenes[s_scene];
    const int32_t ppm = s->ppm + (int32_t)s_sim_bump * 17;
    const float temp_c = s->temp_c + 0.3f * (float)s_sim_bump;
    float rh = s->rh_pct + (float)s_sim_bump;
    if (rh > 99.0f)
    {
        rh = 99.0f;
    }

    ui_apply_co2(ppm, s->hint);
    ui_apply_temp(temp_c, s->temp_h);
    ui_apply_rh(rh);
    upd_bar_mark(); /* 仿真里"换一组演示数据"就当成来了新帧 */
    value_flash_begin(); /* 与实机 C 键一致：闪一下表示刚刷新过 */
}

/* 仿真里也要有"充电标志"这个控件，否则它的版式没法在 PC 上先看一遍。
   仿真没有 PMIC，默认隐藏；C 键已改作"立即刷新"，这里不再手动切换。 */
static lv_obj_t *s_lbl_charge_sim = NULL;

static void charge_indicator_sim_create(void)
{
    s_lbl_charge_sim = lv_label_create(s_ui->Core2_env);
    lv_obj_set_pos(s_lbl_charge_sim, 174, 7);
    lv_obj_set_size(s_lbl_charge_sim, 38, 19);
    lv_label_set_long_mode(s_lbl_charge_sim, LV_LABEL_LONG_CLIP);
    lv_label_set_text(s_lbl_charge_sim, TXT_CHARGING);
    set_text_style_color(s_lbl_charge_sim, COLOR_ACCENT);
    lv_obj_set_style_text_font(s_lbl_charge_sim, &lv_font_SourceHanSerifSC_Regular_11,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(s_lbl_charge_sim, LV_TEXT_ALIGN_RIGHT,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(s_lbl_charge_sim, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_flag(s_lbl_charge_sim, LV_OBJ_FLAG_HIDDEN);
}

static void ui_apply_time_sim(void)
{
    char buf[16];
    const time_t now = time(NULL);
    const struct tm *lt = localtime(&now);

    if (lt != NULL)
    {
        snprintf(buf, sizeof(buf), "%02d:%02d", lt->tm_hour, lt->tm_min);
        lv_label_set_text(s_ui->Core2_env_lbl_time, buf);
    }
}

#endif /* NATIVE_SDL */

/* ================================================================== */
/*                       对外接口                                      */
/* ================================================================== */

void custom_init(lv_ui *ui)
{
    s_ui = ui;

    if (ui == NULL)
    {
        return;
    }

#ifdef NATIVE_SDL
    /* 仿真：先把"这是仿真、数据是假的"写清楚，再让数据动起来 */
    lv_label_set_text(s_ui->Core2_env_lbl_sub, TXT_SIM_SUB);
    set_text_style_color(s_ui->Core2_env_lbl_sub, COLOR_ACCENT);

    bot_status_set(TXT_SIM_SENSOR); /* 非"在线"的统一按琥珀字 + 灰点处理 */

    charge_indicator_sim_create();
    apply_scene();
    ui_apply_time_sim();

    printf("[custom] SDL 仿真：无传感器 / 无 PMIC，用 kScenes 演示数据；"
           "时钟跟主机走\n");
#else
    /* 实机：Unit CO2 挂在 PORT.A。
       M5.begin() 只对 Ex_I2C 做了 setPort()，没有 begin()（要显式开 cfg.external_* 才会），
       所以这里必须自己 begin 一次；引脚来自板级表 = SDA G32 / SCL G33。 */
    Serial.println("[boot] 传感器");
    Serial.flush();
    charge_indicator_create();
    power_adc_enable(); /* 电源 ADC 得自己开，否则 VBUS/电池电压读数是陈旧值 */
    ui_show_unmeasured(); /* 设计稿占位数字先清掉，等第一帧真值 */

    if (!M5.Ex_I2C.begin())
    {
        printf("[CO2] Ex_I2C 初始化失败\n");
        bot_status_set(TXT_SENSOR_ABSENT);
        lv_label_set_text(s_ui->Core2_env_co2_hint, TXT_NOT_READY);
    }
    else if (scd4x_begin())
    {
        printf("[CO2] SCD40 已启动（PORT.A G32/G33, addr 0x62），第一帧约 5s 后到\n");
        bot_status_set(TXT_SENSOR_ONLINE);
        print_calibration();
        printf("[CO2] 约 5 秒后开始每帧打印 ppm / 温度 / 湿度，不用输入命令\n");
    }
    else
    {
        printf("[CO2] 没探测到 SCD40 —— 检查 PORT.A 接线：黄=SDA/G32  白=SCL/G33  红=5V  黑=GND\n");
        bot_status_set(TXT_SENSOR_ABSENT);
        lv_label_set_text(s_ui->Core2_env_co2_hint, TXT_NOT_READY);
    }

    /* 电池 / 充电标志 / 时间先各刷一次，别等 1s */
    clock_init();
    ui_apply_power();
    ui_apply_time();

    /* 传感器在不在都把射频拉起来：没探到 SCD40 时只是暂时没数可发 */
    link_begin();
#endif
}

void custom_tick(uint32_t now_ms)
{
    if (s_ui == NULL)
    {
        return;
    }

#ifndef NATIVE_SDL
    /* 掉线就没有"下一帧"可等：进度条置空、倒计时 --（与离线态同一口径） */
    if (!scd4x_is_online())
    {
        s_frame_seen = false;
    }
#endif
    upd_bar_tick(now_ms);
    value_flash_tick(now_ms);

#ifdef NATIVE_SDL
    /* 仿真自动轮播间隔（ms）；设 0 关闭 */
#define SIM_AUTO_CYCLE_MS 4000
#if SIM_AUTO_CYCLE_MS > 0
    static uint32_t next_scene = SIM_AUTO_CYCLE_MS;

    if ((int32_t)(now_ms - next_scene) >= 0)
    {
        next_scene = now_ms + SIM_AUTO_CYCLE_MS;
        s_scene = (s_scene + 1) % SCENE_CNT;
        s_sim_bump = 0;
        apply_scene();
    }
#else
    (void)now_ms;
#endif

    /* 时间每 5s 跟一次主机时钟（分钟自己会跳，一眼看得出界面是活的） */
    {
        static uint32_t next_time = 0;
        if ((int32_t)(now_ms - next_time) >= 0)
        {
            next_time = now_ms + 5000;
            ui_apply_time_sim();
        }
    }

#else
    static uint32_t next_poll = 0;
    static uint32_t next_sys = 0;
    static uint32_t next_probe = 0;

    /* 每圈都走：ACK 是异步的，传感器掉线时也不能把 FDRS 后台停掉 */
    link_poll_ack();
    loopFDRS();

    /* 串口命令行（? / T ...）：不重新编译也能校时、看电源与时间状态 */
    serial_poll();

    /* 掉线后每 5s 重新探测一次：插上就能自己接回来，也不至于狂刷错误计数。
       用 scd4x_probe()（单次尝试）而不是 scd4x_begin()：后者不在线时要空转 1.2s，
       放在主循环里会每 5s 卡一下界面。 */
    if (!scd4x_is_online())
    {
        if ((int32_t)(now_ms - next_probe) >= 0)
        {
            next_probe = now_ms + 5000;
            bot_status_set(TXT_SENSOR_PROBING);
            if (scd4x_probe())
            {
                printf("[CO2] 重新探测成功\n");
                bot_status_set(TXT_SENSOR_ONLINE);
                lv_label_set_text(s_ui->Core2_env_co2_hint, TXT_WARMUP);
            }
            else
            {
                bot_status_set(TXT_SENSOR_OFFLINE);
            }
        }
        /* 传感器不在线时也别让 1s 的电源/时间刷新停摆 */
        if ((int32_t)(now_ms - next_sys) >= 0)
        {
            next_sys = now_ms + 1000;
            ui_apply_power();
            ui_apply_time();
        }
        return;
    }

    /* 200ms 问一次"有没有新帧"；SCD40 周期模式 5s 才出一帧 */
    if ((int32_t)(now_ms - next_poll) >= 0)
    {
        next_poll = now_ms + 200;
        if (scd4x_data_ready())
        {
            scd4x_sample_t s;
            if (scd4x_read(&s) && s.co2_ppm > 0) /* 首帧之前可能是 0，别写进界面 */
            {
                trim_temp(&s);
                ui_apply_sample(&s);
                printf("[CO2] %ld ppm  %.1f C  %.1f %%RH   (读取 %lu / 失败 %lu)\n",
                       (long)s.co2_ppm, (double)s.temp_c, (double)s.rh_pct,
                       (unsigned long)scd4x_read_count(), (unsigned long)scd4x_error_count());
            }
        }
    }

    /* 电池 + 充电标志 + 时间 */
    if ((int32_t)(now_ms - next_sys) >= 0)
    {
        next_sys = now_ms + 1000;
        ui_apply_power();
        ui_apply_time();
    }
#endif
}

bool custom_sensor_online(void)
{
#ifdef NATIVE_SDL
    return false;
#else
    return scd4x_is_online();
#endif
}

void custom_button_pressed(int idx)
{
    if (s_ui == NULL)
    {
        return;
    }

#ifdef NATIVE_SDL
    switch (idx)
    {
    case 0: /* A：上一组演示数据 */
        s_sim_bump = 0;
        s_scene = (s_scene + SCENE_CNT - 1) % SCENE_CNT;
        apply_scene();
        printf("[custom] A -> scene %d (%ld ppm)\n", s_scene, (long)kScenes[s_scene].ppm);
        break;

    case 1: /* B：下一组演示数据 */
        s_sim_bump = 0;
        s_scene = (s_scene + 1) % SCENE_CNT;
        apply_scene();
        printf("[custom] B -> scene %d (%ld ppm)\n", s_scene, (long)kScenes[s_scene].ppm);
        break;

    case 2: /* C：当前场景步进一档，三个数会变，进度条清零 */
        s_sim_bump = (s_sim_bump + 1) % 5;
        apply_scene();
        printf("[custom] C -> refresh scene %d bump %d (%ld ppm)\n", s_scene, s_sim_bump,
               (long)(kScenes[s_scene].ppm + s_sim_bump * 17));
        break;

    default:
        break;
    }

#else
    switch (idx)
    {
    case 0: /* A：打印诊断（序列号 + 计数 + 电池/充电/VBUS/时间/时间源）
               —— 原来在 C 上，C 改成"立即刷新"后挪到这里 */
    {
        uint16_t w0 = 0, w1 = 0, w2 = 0;
        if (scd4x_get_serial(&w0, &w1, &w2))
        {
            printf("[CO2] serial %04X %04X %04X  读数 %lu / 读失败 %lu  "
                   "ESP-NOW 应答 %lu / 失败 %lu\n",
                   (unsigned)w0, (unsigned)w1, (unsigned)w2,
                   (unsigned long)scd4x_read_count(), (unsigned long)scd4x_error_count(),
                   (unsigned long)s_tx_ok, (unsigned long)s_tx_fail);
        }
        else
        {
            printf("[CO2] 读序列号失败，在线=%d  读数 %lu / 读失败 %lu  "
                   "ESP-NOW 应答 %lu / 失败 %lu\n",
                   (int)scd4x_is_online(),
                   (unsigned long)scd4x_read_count(), (unsigned long)scd4x_error_count(),
                   (unsigned long)s_tx_ok, (unsigned long)s_tx_fail);
        }

        report_status();
        break;
    }

    case 1: /* B：停掉再重启周期测量（重新开始采 / 掉线后重连） */
        printf("[CO2] restart measurement ...\n");
        printf(scd4x_restart_measurement() ? "[CO2] 已重启\n" : "[CO2] 重启失败\n");
        bot_status_set(scd4x_is_online() ? TXT_SENSOR_ONLINE : TXT_SENSOR_OFFLINE);
        break;

    case 2: /* C：等到本周期的新帧再刷屏并上报（缓冲空时不重画旧数）*/
        sample_now();
        break;

    default:
        break;
    }
#endif
}
