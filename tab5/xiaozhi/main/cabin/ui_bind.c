// 把两路体征、总览和舱内环境页的实测值画进界面，并把设置页设备清单标成在线或离线。
// P5 行车页这一期仍不填。
// 中文只使用该字号字体里已经有的字，否则会显示成方框。
#include "ui_bind.h"

#include <stdio.h>
#include <time.h>

#include "cabin_version.h"
#include "alarm_beep.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "lvgl.h"
#include "vital_model.h"
#include "wifi_sta.h"

#define COL_OK     0x00C864
#define COL_ALARM  0xFF4757
#define COL_MUTED  0x606A76
#define COL_TEXT   0xF0F4F8
#define COL_HR     0x00E0C8
#define COL_SPO2   0xFF8C42

static lv_ui *s_ui;

static void set_text(lv_obj_t *obj, const char *text)
{
    if (obj == NULL) {
        return;
    }
    lv_label_set_text(obj, text);
}

static void set_text_color(lv_obj_t *obj, uint32_t hex)
{
    if (obj == NULL) {
        return;
    }
    lv_obj_set_style_text_color(obj, lv_color_hex(hex), LV_PART_MAIN | LV_STATE_DEFAULT);
}

static void set_bg(lv_obj_t *obj, uint32_t hex)
{
    if (obj == NULL) {
        return;
    }
    lv_obj_set_style_bg_color(obj, lv_color_hex(hex), LV_PART_MAIN | LV_STATE_DEFAULT);
}

static void hide_obj(lv_obj_t *obj);
static void paint_co2_trend(void);

static void set_border(lv_obj_t *obj, uint32_t hex)
{
    if (obj == NULL) {
        return;
    }
    lv_obj_set_style_border_color(obj, lv_color_hex(hex), LV_PART_MAIN | LV_STATE_DEFAULT);
}

static uint32_t link_color(link_state_t link)
{
    if (link == LINK_OK) {
        return COL_OK;
    }
    if (link == LINK_ALARM) {
        return COL_ALARM;
    }
    return COL_MUTED;
}

static const char *status_word(const vital_view_t *v)
{
    switch (v->link) {
    case LINK_OK:
        return "状态 正常";
    case LINK_ALARM:
        return "状态 告警";
    case LINK_IDLE:
        // 手指贴住了但心率血氧还没收敛，也算「已佩戴」。
        return v->finger_on ? "已佩戴" : "未佩戴";
    case LINK_DOWN:
    case LINK_STALE:
    default:
        return "离线";
    }
}

static void box_text(const vital_view_t *v, char *out, size_t n)
{
    if (v->spo2_alarm) {
        snprintf(out, n, "告警 · 血氧过低");
        return;
    }
    if (v->hr_alarm && v->hr < HR_LOW) {
        snprintf(out, n, "告警 · 心率过低");
        return;
    }
    if (v->hr_alarm) {
        snprintf(out, n, "告警 · 心率上限");
        return;
    }
    if (v->link == LINK_IDLE) {
        // 「测量」两个字都在 17px 字体里；「中」不在，别写「测量中」。
        snprintf(out, n, v->finger_on ? "测量" : "未佩戴");
        return;
    }
    if (v->link == LINK_OK) {
        snprintf(out, n, "正常 · 阈值范围内");
        return;
    }
    snprintf(out, n, "离线");
}

static void set_metric(lv_obj_t *label, lv_obj_t *arc, bool show, bool alarm, int value, uint32_t ok_color)
{
    if (label != NULL) {
        if (!show) {
            lv_label_set_text(label, "--");
            set_text_color(label, COL_MUTED);
        } else {
            lv_label_set_text_fmt(label, "%d", value);
            set_text_color(label, alarm ? COL_ALARM : ok_color);
        }
    }
    if (arc != NULL) {
        int shown = 0;
        if (show) {
            shown = value;
            if (shown < 0) {
                shown = 0;
            }
            if (shown > 100) {
                shown = 100;
            }
        }
        lv_arc_set_value(arc, shown);
    }
}

static void fmt_age(char *out, size_t n, int64_t then_us)
{
    if (then_us <= 0) {
        snprintf(out, n, "--");
        return;
    }
    int sec = (int)((esp_timer_get_time() - then_us) / 1000000);
    if (sec < 0) {
        sec = 0;
    }
    if (sec > 99) {
        sec = 99;
    }
    snprintf(out, n, "%ds", sec);
}

static bool alarm_line(const vital_view_t *v, const char *who, char *out, size_t n)
{
    if (v->link != LINK_ALARM) {
        return false;
    }
    if (v->spo2_alarm) {
        snprintf(out, n, "告警：%s血氧 %d%% 过低", who, v->spo2);
        return true;
    }
    if (v->hr < HR_LOW) {
        snprintf(out, n, "告警：%s心率 %d 过低", who, v->hr);
        return true;
    }
    snprintf(out, n, "告警：%s心率 %d 上限", who, v->hr);
    return true;
}

static void detail_line(const vital_view_t *pico, const vital_view_t *stick, char *out, size_t n)
{
    if (pico->spo2_alarm) {
        snprintf(out, n, "有线血氧过低");
        return;
    }
    if (pico->hr_alarm && pico->hr < HR_LOW) {
        snprintf(out, n, "有线心率过低");
        return;
    }
    if (pico->hr_alarm) {
        snprintf(out, n, "有线心率上限");
        return;
    }
    if (stick->spo2_alarm) {
        snprintf(out, n, "无线血氧过低");
        return;
    }
    if (stick->hr_alarm && stick->hr < HR_LOW) {
        snprintf(out, n, "无线心率过低");
        return;
    }
    if (stick->hr_alarm) {
        snprintf(out, n, "无线心率上限");
        return;
    }
    if (pico->link == LINK_OK || stick->link == LINK_OK) {
        snprintf(out, n, "都在正常范围");
        return;
    }
    if (pico->link == LINK_IDLE || stick->link == LINK_IDLE) {
        snprintf(out, n, (pico->finger_on || stick->finger_on) ? "测量" : "未佩戴");
        return;
    }
    snprintf(out, n, "离线");
}

static void paint_subtitle(const vital_view_t *pico)
{
    char buf[64];
    if (pico->hr_show && pico->spo2_show) {
        snprintf(buf, sizeof(buf), "当前血氧 %d%%，心率 %d，%s",
                 pico->spo2, pico->hr,
                 pico->link == LINK_ALARM ? "状态告警" : "都在正常范围");
    } else if (pico->hr_show) {
        snprintf(buf, sizeof(buf), "当前心率 %d", pico->hr);
    } else if (pico->spo2_show) {
        snprintf(buf, sizeof(buf), "当前血氧 %d%%", pico->spo2);
    } else if (pico->link == LINK_IDLE) {
        snprintf(buf, sizeof(buf), pico->finger_on ? "正在测量" : "有线未佩戴");
    } else {
        snprintf(buf, sizeof(buf), "有线离线");
    }
    set_text(s_ui->P1_overview_sub_txt, buf);
}

static void paint_banner(const vital_view_t *pico, const vital_view_t *stick)
{
    char buf[64];
    const bool alarming = alarm_line(pico, "有线", buf, sizeof(buf))
                          || alarm_line(stick, "无线", buf, sizeof(buf));

    lv_obj_set_style_text_font(s_ui->P1_overview_banner_txt,
                               &lv_font_SourceHanSerifSC_Regular_17,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
    if (!alarming) {
        set_text(s_ui->P1_overview_banner_txt, "提示：当前无告警");
        set_text_color(s_ui->P1_overview_banner_txt, 0x94A0AC);
        set_bg(s_ui->P1_overview_banner, 0x181E27);
        set_border(s_ui->P1_overview_banner, 0x26303C);
        set_bg(s_ui->P1_overview_banner_dot, COL_MUTED);
    } else {
        set_text(s_ui->P1_overview_banner_txt, buf);
        set_text_color(s_ui->P1_overview_banner_txt, COL_TEXT);
        set_bg(s_ui->P1_overview_banner, 0x3A1218);
        set_border(s_ui->P1_overview_banner, COL_ALARM);
        set_bg(s_ui->P1_overview_banner_dot, COL_ALARM);
    }

    if (alarm_beep_cooling()) {
        set_text(s_ui->P1_overview_banner_sub, "语音已播报 · 60s 冷却");
    } else {
        set_text(s_ui->P1_overview_banner_sub, "");
    }
}

static void paint_alarm_card(const vital_view_t *pico, const vital_view_t *stick)
{
    const bool alarming = pico->link == LINK_ALARM || stick->link == LINK_ALARM;
    char detail[32];
    detail_line(pico, stick, detail, sizeof(detail));

    lv_obj_set_style_text_font(s_ui->P1_overview_alm_box_t,
                               &lv_font_SourceHanSerifSC_Regular_17,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(s_ui->P1_overview_alm_box_d,
                               &lv_font_SourceHanSerifSC_Regular_17,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
    set_text(s_ui->P1_overview_alm_box_t, alarming ? "告警" : "正常");
    set_text_color(s_ui->P1_overview_alm_box_t, alarming ? COL_ALARM : COL_OK);
    set_bg(s_ui->P1_overview_alm_dot, alarming ? COL_ALARM : COL_OK);
    set_text(s_ui->P1_overview_alm_box_d, detail);
    set_text(s_ui->P1_overview_alm_recent, alarming ? "最近：超限" : "最近：无");
}

static void paint_env_value(lv_obj_t *label, bool ok, const char *text, uint32_t ok_color)
{
    set_text(label, ok ? text : "--");
    set_text_color(label, ok ? ok_color : COL_MUTED);
}

static void paint_env(void)
{
    env_view_t env;
    char buf[24];
    vital_model_env_view(&env);

    const bool online = env.co2_ok || env.temp_ok || env.hum_ok;
    set_text(s_ui->P1_overview_env_st, online ? "在线" : "离线");
    set_text_color(s_ui->P1_overview_env_st, online ? COL_OK : COL_MUTED);

    snprintf(buf, sizeof(buf), "%d ppm", env.co2);
    paint_env_value(s_ui->P1_overview_env_v0, env.co2_ok, buf, 0xFFB22C);

    // 温度带 ℃，必须用思源 34，Montserrat 里没有这个字。
    lv_obj_set_style_text_font(s_ui->P1_overview_env_v1, &lv_font_SourceHanSerifSC_Regular_34,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
    if (env.temp_ok) {
        int v = env.temp_x10;
        if (v < 0) {
            v = -v;
            snprintf(buf, sizeof(buf), "-%d.%d ℃", v / 10, v % 10);
        } else {
            snprintf(buf, sizeof(buf), "%d.%d ℃", v / 10, v % 10);
        }
    }
    paint_env_value(s_ui->P1_overview_env_v1, env.temp_ok, buf, COL_TEXT);

    if (env.hum_ok) {
        snprintf(buf, sizeof(buf), "%d %%", env.hum);
    }
    paint_env_value(s_ui->P1_overview_env_v2, env.hum_ok, buf, COL_TEXT);
}

// 舱内环境页的三个大数字。单位是旁边单独的字，这里只写数字。圆环满格按 1500 ppm。
static void paint_env_page(void)
{
    if (s_ui->P4_env == NULL) {
        return;
    }
    env_view_t env;
    char buf[24];
    vital_model_env_view(&env);

    if (env.co2_ok) {
        snprintf(buf, sizeof(buf), "%d", env.co2);
    }
    paint_env_value(s_ui->P4_env_co2_v, env.co2_ok, buf, 0xFFB22C);
    if (s_ui->P4_env_co2_arc != NULL) {
        int arc = 0;
        if (env.co2_ok && env.co2 > 0) {
            arc = env.co2 * 100 / 1500;
            if (arc > 100) {
                arc = 100;
            }
        }
        lv_arc_set_value(s_ui->P4_env_co2_arc, arc);
    }
    paint_co2_trend();

    if (env.temp_ok) {
        int v = env.temp_x10;
        if (v < 0) {
            v = -v;
            snprintf(buf, sizeof(buf), "-%d.%d", v / 10, v % 10);
        } else {
            snprintf(buf, sizeof(buf), "%d.%d", v / 10, v % 10);
        }
    }
    paint_env_value(s_ui->P4_env_temp_v, env.temp_ok, buf, COL_TEXT);

    if (env.hum_ok) {
        snprintf(buf, sizeof(buf), "%d", env.hum);
    }
    paint_env_value(s_ui->P4_env_hum_v, env.hum_ok, buf, COL_TEXT);

    // 较 10 分钟前先不显示。没有这 10 分钟的记录，调试时去掉隐藏再打开。
    // set_text(s_ui->P4_env_temp_d, "较 10 分钟前 +0.8 ℃");
    hide_obj(s_ui->P4_env_temp_d);
    // 通风建议先不显示。还没有对应判断，调试时去掉隐藏再打开。
    // set_text(s_ui->P4_env_advice, "通风建议：开启外循环");
    hide_obj(s_ui->P4_env_advice);
    // 底下那句播报先不显示。整条字幕留着，调试时去掉隐藏再打开。
    // set_text(s_ui->P4_env_sub_txt, "舱内二氧化碳 842 ppm，有点闷，建议通风");
    hide_obj(s_ui->P4_env_sub_bar);
}

// P1 卡片标签和顶栏圆点都走 vital_view_online，和设置页设备清单同一口径。
static void paint_dev_status(const vital_view_t *pico, const vital_view_t *stick);

static void paint_overview(const vital_view_t *pico, const vital_view_t *stick)
{
    set_metric(s_ui->P1_overview_card_wired_hr_v, s_ui->P1_overview_card_wired_arc_hr,
               pico->hr_show, pico->hr_alarm, pico->hr, COL_TEXT);
    set_metric(s_ui->P1_overview_card_wired_sp_v, s_ui->P1_overview_card_wired_arc_sp,
               pico->spo2_show, pico->spo2_alarm, pico->spo2, COL_TEXT);
    // 卡片 tag 只表达在线/离线：链路内部量（OK 标志、数据新鲜度）不放总览页。
    const bool pico_on = vital_view_online(pico);
    set_text(s_ui->P1_overview_card_wired_tag, pico_on ? "在线" : "离线");
    set_text_color(s_ui->P1_overview_card_wired_tag, pico_on ? COL_OK : COL_MUTED);

    set_metric(s_ui->P1_overview_card_wless_hr_v, s_ui->P1_overview_card_wless_arc_hr,
               stick->hr_show, stick->hr_alarm, stick->hr, COL_TEXT);
    set_metric(s_ui->P1_overview_card_wless_sp_v, s_ui->P1_overview_card_wless_arc_sp,
               stick->spo2_show, stick->spo2_alarm, stick->spo2, COL_TEXT);
    const bool stick_on = vital_view_online(stick);
    set_text(s_ui->P1_overview_card_wless_tag, stick_on ? "在线" : "离线");
    set_text_color(s_ui->P1_overview_card_wless_tag, stick_on ? COL_OK : COL_MUTED);

    paint_banner(pico, stick);
    paint_alarm_card(pico, stick);
    paint_subtitle(pico);
    paint_env();
    paint_dev_status(pico, stick);
}

static void paint_readout(lv_obj_t *st, lv_obj_t *hr, lv_obj_t *sp, lv_obj_t *box, lv_obj_t *dot,
                          lv_obj_t *wear, const char *wear_on, const char *wear_off, const char *wear_down,
                          const vital_view_t *v)
{
    char box_buf[32];
    box_text(v, box_buf, sizeof(box_buf));

    if (st != NULL) {
        lv_obj_set_style_text_font(st, &lv_font_SourceHanSerifSC_Regular_17,
                                   LV_PART_MAIN | LV_STATE_DEFAULT);
    }
    set_text(st, status_word(v));
    set_text_color(st, link_color(v->link));
    set_metric(hr, NULL, v->hr_show, v->hr_alarm, v->hr, COL_HR);
    set_metric(sp, NULL, v->spo2_show, v->spo2_alarm, v->spo2, COL_SPO2);
    set_text(box, box_buf);
    set_text_color(box, link_color(v->link));
    set_bg(dot, link_color(v->link));

    // 手指检测只认 finger_on：贴住了就写「已佩戴」，跟心率血氧有没有数无关。
    // 无线那路没有 finger 字段，finger_on 退化成「这一拍有有效读数」。
    if (v->link == LINK_DOWN || v->link == LINK_STALE) {
        set_text(wear, wear_down);
    } else if (v->finger_on) {
        set_text(wear, wear_on);
    } else {
        set_text(wear, wear_off);
    }
}

// 纵轴留出 50~120 两侧的空档。没数时画在正中，看起来是一条直线。
#define HR_CHART_MIN  40
#define HR_CHART_MAX  140
#define HR_CHART_FLAT 90

static lv_obj_t *s_hr_chart;
static lv_chart_series_t *s_hr_ser;

static void hide_obj(lv_obj_t *obj)
{
    if (obj != NULL) {
        lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
    }
}

static void ensure_hr_chart(void)
{
    if (s_hr_chart != NULL || s_ui->P2_wired_card_trend == NULL) {
        return;
    }
    // 设计图是一张画死的趋势图，而且能点但没有反应。换成按秒更新的折线。
    if (s_ui->P2_wired_trend_img != NULL) {
        lv_obj_add_flag(s_ui->P2_wired_trend_img, LV_OBJ_FLAG_HIDDEN);
        lv_obj_remove_flag(s_ui->P2_wired_trend_img, LV_OBJ_FLAG_CLICKABLE);
    }
    s_hr_chart = lv_chart_create(s_ui->P2_wired_card_trend);
    lv_obj_set_pos(s_hr_chart, 28, 56);
    lv_obj_set_size(s_hr_chart, 540, 150);
    lv_obj_remove_flag(s_hr_chart, LV_OBJ_FLAG_CLICKABLE);
    lv_chart_set_type(s_hr_chart, LV_CHART_TYPE_LINE);
    lv_chart_set_point_count(s_hr_chart, HR_TREND_SEC);
    lv_chart_set_range(s_hr_chart, LV_CHART_AXIS_PRIMARY_Y, HR_CHART_MIN, HR_CHART_MAX);
    lv_chart_set_div_line_count(s_hr_chart, 0, 0);
    lv_obj_set_style_bg_opa(s_hr_chart, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(s_hr_chart, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(s_hr_chart, 2, LV_PART_MAIN);
    lv_obj_set_style_radius(s_hr_chart, 0, LV_PART_MAIN);
    lv_obj_set_style_line_width(s_hr_chart, 3, LV_PART_ITEMS);
    lv_obj_set_style_size(s_hr_chart, 0, 0, LV_PART_INDICATOR);
    s_hr_ser = lv_chart_add_series(s_hr_chart, lv_color_hex(COL_MUTED), LV_CHART_AXIS_PRIMARY_Y);
    if (s_ui->P2_wired_trend_hi != NULL) {
        lv_obj_move_foreground(s_ui->P2_wired_trend_hi);
    }
    if (s_ui->P2_wired_trend_lo != NULL) {
        lv_obj_move_foreground(s_ui->P2_wired_trend_lo);
    }
}

static void paint_hr_trend(void)
{
    ensure_hr_chart();
    if (s_hr_chart == NULL || s_hr_ser == NULL) {
        return;
    }

    hr_trend_view_t trend;
    vital_model_pico_hr_trend(&trend);
    if (!trend.any) {
        lv_chart_set_series_color(s_hr_chart, s_hr_ser, lv_color_hex(COL_MUTED));
        lv_chart_set_all_value(s_hr_chart, s_hr_ser, HR_CHART_FLAT);
        set_text(s_ui->P2_wired_trend_avg, "均值 --");
        set_text_color(s_ui->P2_wired_trend_avg, COL_MUTED);
    } else {
        lv_chart_set_series_color(s_hr_chart, s_hr_ser, lv_color_hex(COL_HR));
        for (int i = 0; i < HR_TREND_SEC; i++) {
            const int v = trend.ok[i] ? trend.y[i] : LV_CHART_POINT_NONE;
            lv_chart_set_value_by_id(s_hr_chart, s_hr_ser, (uint32_t)i, v);
        }
        char buf[24];
        snprintf(buf, sizeof(buf), "均值 %d bpm", trend.avg);
        set_text(s_ui->P2_wired_trend_avg, buf);
        set_text_color(s_ui->P2_wired_trend_avg, COL_HR);
    }
    lv_chart_refresh(s_hr_chart);
}

// 舱内环境页 CO2 趋势卡：生成代码里是一张贴死的曲线图（"峰值 968" 也是写死的），
// 换成 10 秒一格、近 5 分钟（30 点）的折线。纵轴按常规室内量程取 400–2000 ppm，
// 峰值更高就自适应扩；没数时画在正中。
#define CO2_CHART_MIN  400
#define CO2_CHART_MAX  2000
#define CO2_CHART_FLAT 1200
#define COL_CO2 0xFFB22C

static lv_obj_t *s_co2_chart;
static lv_chart_series_t *s_co2_ser;

static void ensure_co2_chart(void)
{
    if (s_co2_chart != NULL || s_ui->P4_env_card_trend == NULL) {
        return;
    }
    // 静态贴图藏掉。x 轴的 "现在" 标签是独立控件，位置不动。
    if (s_ui->P4_env_trend_img != NULL) {
        lv_obj_add_flag(s_ui->P4_env_trend_img, LV_OBJ_FLAG_HIDDEN);
        lv_obj_remove_flag(s_ui->P4_env_trend_img, LV_OBJ_FLAG_CLICKABLE);
    }
    s_co2_chart = lv_chart_create(s_ui->P4_env_card_trend);
    lv_obj_set_pos(s_co2_chart, 28, 60);
    lv_obj_set_size(s_co2_chart, 286, 290);
    lv_obj_remove_flag(s_co2_chart, LV_OBJ_FLAG_CLICKABLE);
    lv_chart_set_type(s_co2_chart, LV_CHART_TYPE_LINE);
    lv_chart_set_point_count(s_co2_chart, CO2_TREND_POINTS);
    lv_chart_set_range(s_co2_chart, LV_CHART_AXIS_PRIMARY_Y, CO2_CHART_MIN, CO2_CHART_MAX);
    lv_chart_set_div_line_count(s_co2_chart, 0, 0);
    lv_obj_set_style_bg_opa(s_co2_chart, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(s_co2_chart, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(s_co2_chart, 2, LV_PART_MAIN);
    lv_obj_set_style_radius(s_co2_chart, 0, LV_PART_MAIN);
    lv_obj_set_style_line_width(s_co2_chart, 3, LV_PART_ITEMS);
    lv_obj_set_style_size(s_co2_chart, 0, 0, LV_PART_INDICATOR);
    s_co2_ser = lv_chart_add_series(s_co2_chart, lv_color_hex(COL_CO2), LV_CHART_AXIS_PRIMARY_Y);
    // 标题和 x 轴标签是生成代码里的静态文字（"近 60 分钟" / "-60min"），按实际窗口改掉。
    set_text(s_ui->P4_env_trend_t, "CO2 · 近 5 分钟");
    set_text(s_ui->P4_env_trend_x0, "-5min");
    // "阈值 1500" 先不显示：阈值还没接进告警判定，而且实测会冲到 3000+，
    // 这个标尺放在图上只会误导。等阈值真正可调后再打开。
    hide_obj(s_ui->P4_env_trend_th);
}

static void paint_co2_trend(void)
{
    ensure_co2_chart();
    if (s_co2_chart == NULL || s_co2_ser == NULL) {
        return;
    }

    co2_trend_view_t trend;
    vital_model_co2_trend(&trend);
    if (!trend.any) {
        lv_chart_set_series_color(s_co2_chart, s_co2_ser, lv_color_hex(COL_MUTED));
        lv_chart_set_all_value(s_co2_chart, s_co2_ser, CO2_CHART_FLAT);
        set_text(s_ui->P4_env_trend_pk, "峰值 --");
        set_text_color(s_ui->P4_env_trend_pk, COL_MUTED);
    } else {
        lv_chart_set_series_color(s_co2_chart, s_co2_ser, lv_color_hex(COL_CO2));
        for (int i = 0; i < CO2_TREND_POINTS; i++) {
            const int v = trend.ok[i] ? trend.y[i] : LV_CHART_POINT_NONE;
            lv_chart_set_value_by_id(s_co2_chart, s_co2_ser, (uint32_t)i, v);
        }
        char buf[24];
        snprintf(buf, sizeof(buf), "峰值 %d", trend.peak);
        set_text(s_ui->P4_env_trend_pk, buf);
        set_text_color(s_ui->P4_env_trend_pk, COL_CO2);
        // 纵程自适应：峰值超过 2000 就按 500 上取整扩量程，别把曲线削顶。
        int hi = CO2_CHART_MAX;
        if (trend.peak > hi) {
            hi = (trend.peak + 499) / 500 * 500;
        }
        lv_chart_set_range(s_co2_chart, LV_CHART_AXIS_PRIMARY_Y, CO2_CHART_MIN, hi);
    }
    lv_chart_refresh(s_co2_chart);
}

static void paint_wired(const vital_view_t *pico)
{
    if (s_ui->P2_wired == NULL) {
        return;
    }
    paint_readout(s_ui->P2_wired_read_st,
                  s_ui->P2_wired_read_hr_v, s_ui->P2_wired_read_sp_v,
                  s_ui->P2_wired_read_box_t, s_ui->P2_wired_read_box_dot,
                  s_ui->P2_wired_read_finger,
                  "手指检测：已佩戴", /* "手指检测：已佩戴 · 信号质量 良好" */
                  "手指检测：未佩戴", "手指检测：离线",
                  pico);

    char buf[16];
    snprintf(buf, sizeof(buf), "%u Hz", pico->hz);
    set_text(s_ui->P2_wired_read_rate, buf);
    paint_hr_trend();
    set_text(s_ui->P2_wired_diag_st, pico->gateway_online ? "CDC 已连接" : "CDC 离线");
    set_text_color(s_ui->P2_wired_diag_st, pico->gateway_online ? COL_OK : COL_MUTED);
    // 接收帧率和上面的采样率是同一个数，先不显示。
    // snprintf(buf, sizeof(buf), "%u Hz", pico->hz);
    // set_text(s_ui->P2_wired_diag_v0, buf);
    hide_obj(s_ui->P2_wired_diag_k0);
    hide_obj(s_ui->P2_wired_diag_v0);
    // 空出来的那一行让下面三行顶上来。原来的 y 是 85 / 121 / 157。
    if (s_ui->P2_wired_diag_k1 != NULL) {
        lv_obj_set_y(s_ui->P2_wired_diag_k1, 49);
    }
    if (s_ui->P2_wired_diag_v1 != NULL) {
        lv_obj_set_y(s_ui->P2_wired_diag_v1, 49);
    }
    if (s_ui->P2_wired_diag_k2 != NULL) {
        lv_obj_set_y(s_ui->P2_wired_diag_k2, 85);
    }
    if (s_ui->P2_wired_diag_v2 != NULL) {
        lv_obj_set_y(s_ui->P2_wired_diag_v2, 85);
    }
    if (s_ui->P2_wired_diag_k3 != NULL) {
        lv_obj_set_y(s_ui->P2_wired_diag_k3, 121);
    }
    if (s_ui->P2_wired_diag_v3 != NULL) {
        lv_obj_set_y(s_ui->P2_wired_diag_v3, 121);
    }
    snprintf(buf, sizeof(buf), "%u", pico->overflows);
    set_text(s_ui->P2_wired_diag_v1, buf);
    // USB 没有丢包计数。这一格是没解析出来的行，不叫丢包。
    set_text(s_ui->P2_wired_diag_k2, "异常行");
    snprintf(buf, sizeof(buf), "%u", pico->bad_lines);
    set_text(s_ui->P2_wired_diag_v2, buf);
    fmt_age(buf, sizeof(buf), pico->gateway_online ? pico->sample_us : 0);
    set_text(s_ui->P2_wired_diag_v3, buf);
}

static void paint_wless(const vital_view_t *stick)
{
    if (s_ui->P3_wless == NULL) {
        return;
    }
    paint_readout(s_ui->P3_wless_read_st,
                  s_ui->P3_wless_read_hr_v, s_ui->P3_wless_read_sp_v,
                  s_ui->P3_wless_read_box_t, s_ui->P3_wless_read_box_dot,
                  s_ui->P3_wless_read_wear,
                  "佩戴检测：已佩戴", "佩戴检测：未佩戴", "佩戴检测：离线",
                  stick);

    set_text(s_ui->P3_wless_link_st, stick->gateway_online ? "在线" : "离线");
    set_text_color(s_ui->P3_wless_link_st, stick->gateway_online ? COL_OK : COL_MUTED);
    // 「1 Hz」先不显示。无线没有采样率，调试时去掉这行隐藏。
    hide_obj(s_ui->P3_wless_read_rate);
    // 信号强度先不显示。协议里还没有 RSSI，调试时去掉隐藏再打开。
    // set_text(s_ui->P3_wless_link_v0, "--");
    hide_obj(s_ui->P3_wless_link_k0);
    hide_obj(s_ui->P3_wless_link_v0);
    // 丢包先不显示。调试时去掉隐藏再打开。
    // set_text(s_ui->P3_wless_link_v2, "--");
    hide_obj(s_ui->P3_wless_link_k2);
    hide_obj(s_ui->P3_wless_link_v2);
    // 空出来的两行让最后上报、上报周期顶上来。原来的 y 是 99 / 183。
    if (s_ui->P3_wless_link_k1 != NULL) {
        lv_obj_set_y(s_ui->P3_wless_link_k1, 57);
    }
    if (s_ui->P3_wless_link_v1 != NULL) {
        lv_obj_set_y(s_ui->P3_wless_link_v1, 57);
    }
    if (s_ui->P3_wless_link_k3 != NULL) {
        lv_obj_set_y(s_ui->P3_wless_link_k3, 99);
    }
    if (s_ui->P3_wless_link_v3 != NULL) {
        lv_obj_set_y(s_ui->P3_wless_link_v3, 99);
    }

    char buf[16];
    fmt_age(buf, sizeof(buf), stick->sample_us);
    set_text(s_ui->P3_wless_link_v1, buf);
    if (stick->interval_us > 0) {
        int sec = (int)((stick->interval_us + 500000) / 1000000);
        if (sec < 1) {
            sec = 1;
        }
        snprintf(buf, sizeof(buf), "%ds", sec);
        set_text(s_ui->P3_wless_link_v3, buf);
    } else {
        set_text(s_ui->P3_wless_link_v3, "--");
    }
}

// 顶栏汇总：3/3 在线 + 三路圆点/简称各自变色。
// 告警态沿用 COL_ALARM（红），在线绿、离线灰。在线口径见 vital_view_online，与 P7 一致。
static void paint_dev_status(const vital_view_t *pico, const vital_view_t *stick)
{
    if (s_ui->P1_overview_dev_capsule == NULL) {
        return;
    }
    const bool online[3] = {
        vital_view_online(pico),
        vital_view_online(stick),
        vital_model_core2_online(),
    };
    int n = 0;
    for (int i = 0; i < 3; ++i) {
        if (online[i]) {
            ++n;
        }
    }
    char buf[16];
    snprintf(buf, sizeof(buf), "%d/3 在线", n);
    set_text(s_ui->P1_overview_dev_count, buf);
    set_text_color(s_ui->P1_overview_dev_count, n == 3 ? COL_OK : 0xFFB22C);

    set_bg(s_ui->P1_overview_dev_pico_dot, online[0] ? COL_OK : COL_MUTED);
    set_bg(s_ui->P1_overview_dev_stick_dot, online[1] ? COL_OK : COL_MUTED);
    set_bg(s_ui->P1_overview_dev_core_dot, online[2] ? COL_OK : COL_MUTED);
    set_text_color(s_ui->P1_overview_dev_pico, online[0] ? COL_TEXT : COL_MUTED);
    set_text_color(s_ui->P1_overview_dev_stick, online[1] ? COL_TEXT : COL_MUTED);
    set_text_color(s_ui->P1_overview_dev_core, online[2] ? COL_TEXT : COL_MUTED);
}

static void paint_dev(lv_obj_t *st, bool online)
{
    set_text(st, online ? "在线" : "离线");
    set_text_color(st, online ? COL_OK : COL_MUTED);
}

static void paint_devices(const vital_view_t *pico, const vital_view_t *stick)
{
    if (s_ui->P7_setting_dev0_s == NULL) {
        return;
    }
    paint_dev(s_ui->P7_setting_dev0_s, vital_view_online(pico));
    paint_dev(s_ui->P7_setting_dev1_s, vital_view_online(stick));
    paint_dev(s_ui->P7_setting_dev2_s, vital_model_core2_online());
}

// WiFi 状态全部来自 wifi_sta.c：连上（拿到 IP）才有 SSID/IP，图标才变绿。
// 没配 SSID 或连不上时 s_up 一直是 false，图标就是未连接的灰。
static void paint_wifi_icon(lv_obj_t *img, bool up)
{
    if (img == NULL) {
        return;
    }
    if (up) {
        lv_obj_set_style_image_recolor_opa(img, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        return;
    }
    lv_obj_set_style_image_recolor(img, lv_color_hex(COL_MUTED), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_image_recolor_opa(img, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// 设置页「网络与系统」第一行（WiFi）：连上写「已连接 · SSID」，没连写「未连接」。
// SSID 只收纯 ASCII —— 17px 宋体子集里没有的汉字会显示成方框，那还不如只写「已连接」。
static bool ascii_only(const char *s)
{
    for (; *s != '\0'; s++) {
        if ((unsigned char)*s >= 0x80) {
            return false;
        }
    }
    return true;
}

static void paint_wifi_row(bool up)
{
    if (s_ui->P7_setting_sys_v0 == NULL) {
        return;
    }
    const char *ssid = cv_wifi_ssid();
    if (up && ascii_only(ssid)) {
        char buf[64];
        snprintf(buf, sizeof(buf), "已连接 · %s", ssid);
        set_text(s_ui->P7_setting_sys_v0, buf);
    } else {
        set_text(s_ui->P7_setting_sys_v0, up ? "已连接" : "未连接");
    }
    set_text_color(s_ui->P7_setting_sys_v0, up ? COL_OK : COL_MUTED);
}

static void paint_capsule(bool wifi_up)
{
    // 胶囊里的状态词、电量由小智写（状态标签被收进胶囊，设计稿那行静态字藏着）。
    // 这里只刷七页的 WiFi 图标，颜色跟小智实际连上的网一致。
    paint_wifi_icon(s_ui->P1_overview_xg_wifi, wifi_up);
    paint_wifi_icon(s_ui->P2_wired_xg_wifi, wifi_up);
    paint_wifi_icon(s_ui->P3_wless_xg_wifi, wifi_up);
    paint_wifi_icon(s_ui->P4_env_xg_wifi, wifi_up);
    paint_wifi_icon(s_ui->P5_drive_xg_wifi, wifi_up);
    paint_wifi_icon(s_ui->P6_alarm_xg_wifi, wifi_up);
    paint_wifi_icon(s_ui->P7_setting_xg_wifi, wifi_up);
}

static void paint_clock(void)
{
    time_t now = time(NULL);
    struct tm tm;
    localtime_r(&now, &tm);

    char buf[8];
    // 没对上时系统钟停在 1970，按 CST-8 会显示成 08:00，看着像真时间。
    if (tm.tm_year < (2025 - 1900)) {
        snprintf(buf, sizeof(buf), "--:--");
    } else {
        snprintf(buf, sizeof(buf), "%02d:%02d", tm.tm_hour, tm.tm_min);
    }
    set_text(s_ui->P1_overview_lbl_time, buf);
    set_text(s_ui->P2_wired_lbl_time, buf);
    set_text(s_ui->P3_wless_lbl_time, buf);
    set_text(s_ui->P4_env_lbl_time, buf);
    set_text(s_ui->P5_drive_lbl_time, buf);
    set_text(s_ui->P6_alarm_lbl_time, buf);
    set_text(s_ui->P7_setting_lbl_time, buf);

    // NTP 那行跟着真实同步状态走：连上 WiFi 且 SNTP 报成功才变「正常」绿字。
    if (s_ui->P7_setting_sys_v1 != NULL) {
        const bool synced = cv_wifi_time_synced();
        set_text(s_ui->P7_setting_sys_v1, synced ? "正常" : "未同步");
        set_text_color(s_ui->P7_setting_sys_v1, synced ? COL_OK : COL_MUTED);
    }
}

static void paint(lv_timer_t *timer)
{
    (void)timer;
    ui_bind_refresh();
}

void ui_bind_refresh(void)
{
    if (s_ui == NULL) {
        return;
    }
    vital_view_t pico;
    vital_view_t stick;
    vital_model_pico_view(&pico);
    vital_model_stick_view(&stick);
    // WiFi 有没有连上，这一轮只取一次，图标和设置页那行共用。
    const bool wifi_up = cv_wifi_connected();
    paint_capsule(wifi_up);
    paint_wifi_row(wifi_up);
    paint_overview(&pico, &stick);
    paint_env_page();
    paint_wired(&pico);
    paint_wless(&stick);
    paint_devices(&pico, &stick);
    paint_clock();
}

void ui_bind_start(lv_ui *ui)
{
    s_ui = ui;
    ui_bind_refresh();
    // 固件版本号：P7 静态初值是 GUIGuider 假值，这里用唯一来源宏覆盖。
    set_text(s_ui->P7_setting_sys_v2, CABIN_VER_STR);
    // 一眼确认这份 ui_bind.c 到底有没有烧进去：看到这行才算新代码在跑。
    ESP_LOGI("ui_bind", "顶栏 WiFi 图标读小智已连上的网：未连接灰 / 已连接绿");
    lv_timer_create(paint, 200, NULL);
}
