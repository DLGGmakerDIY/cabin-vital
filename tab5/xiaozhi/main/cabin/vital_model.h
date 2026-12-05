#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// 两路体征的共享状态。USB 回调和 Grove 任务只写，界面和蜂鸣只读。
// 阈值与 docs/10 §8 的默认值一致：心率 50~120，血氧不低于 95。体征只有一档，越限即告警。

#define HR_LOW           50
#define HR_HIGH          120
#define SPO2_LOW         95
#define CO2_HIGH         1500   // 超过即判为通风不足，语音提醒开窗
#define ALARM_CONFIRM_N  3      // 连续 3 次收到的读数都越限才判告警（语音/红字共用）
#define PICO_STALE_MS    3000   // 有线约 1 Hz，3 秒没行就当这拍没了
#define STICKC_STALE_MS  10000  // 测量读数的新鲜期（10 秒没读数 → 这拍算无效）
#define STICKC_ALIVE_MS  12000  // stickC 在线心跳 3s 一帧，12s（4 倍余量）没来 = 设备离线
#define HR_TREND_SEC     60     // 有线页心率折线：最近 60 秒，一秒一点

typedef enum {
    LINK_DOWN = 0,  // USB 拔出，或网关心跳超时
    LINK_STALE,     // 链路还在，但这路读数已经超时
    LINK_IDLE,      // 刚收到数，但是无效（未佩戴 / OK=0）
    LINK_OK,
    LINK_ALARM,
} link_state_t;

typedef struct {
    link_state_t link;
    bool gateway_online;  // 有线：CDC 已打开；无线：stickC 在线心跳还在（设备可达，≠ 在测量）
    // 手指/佩戴检测。有线取 PICO 报的 FINGER 字段，跟数据有效性无关：
    // 手指刚放上、心率血氧还没收敛时它就已经是 true。无线没有这个字段，
    // 退化成「有有效读数就算戴着」。
    bool finger_on;
    bool hr_show;
    bool spo2_show;
    bool hr_alarm;
    bool spo2_alarm;
    int hr;
    int spo2;
    int64_t sample_us;    // 这路最后一次读数，0 = 还没有
    int64_t interval_us;  // 无线两次上报的间隔，0 = 还算不出
    unsigned hz;
    unsigned overflows;
    unsigned bad_lines;
} vital_view_t;

void vital_model_init(void);

void vital_model_set_pico_link(bool up);
void vital_model_set_pico_sample(int hr, int spo2, bool hr_valid, bool spo2_valid, int finger);
void vital_model_note_pico_overflow(void);
void vital_model_note_pico_bad_line(void);

void vital_model_set_gateway(bool online);
void vital_model_set_stick_hr(int hr);
void vital_model_set_stick_spo2(int spo2);
// stickC 在线心跳帧（type=52，3s 一帧，与测量无关）。收到就刷新存活时间戳，
// 超过 STICKC_ALIVE_MS 没来 = 设备离线。口径与 Core2 的 note_core2 一致。
void vital_model_note_stick_alive(void);

// Core2 环境帧。10 秒内来过一帧算在线，超时回到离线。
void vital_model_note_core2(void);
bool vital_model_core2_online(void);

// 总览环境卡片。某一路 10 秒内没再来，这一路 ok 为 false，界面显示 --。
void vital_model_set_core2_co2(int ppm);
void vital_model_set_core2_temp_x10(int x10);
void vital_model_set_core2_hum(int percent);

typedef struct {
    bool co2_ok;
    bool temp_ok;
    bool hum_ok;
    int co2;
    int temp_x10;
    int hum;
} env_view_t;

void vital_model_env_view(env_view_t *out);

// 最近 60 秒的有效心率。ok 为 false 的那一秒没有读数。一格都没有时 any 为 false。
typedef struct {
    bool any;
    int avg;
    bool ok[HR_TREND_SEC];
    int y[HR_TREND_SEC];
} hr_trend_view_t;

void vital_model_pico_hr_trend(hr_trend_view_t *out);

// 最近 5 分钟的 CO2。10 秒一格共 30 点，记录该格内最后一笔有效读数（ppm）。
// ok 为 false 的那一格没有读数。一格都没有时 any 为 false、peak 为 0。
#define CO2_TREND_POINTS   30
#define CO2_TREND_BUCKET_S 10
typedef struct {
    bool any;
    int peak;
    bool ok[CO2_TREND_POINTS];
    int y[CO2_TREND_POINTS];
} co2_trend_view_t;

void vital_model_co2_trend(co2_trend_view_t *out);

void vital_model_pico_view(vital_view_t *out);
void vital_model_stick_view(vital_view_t *out);

// 设置页设备清单和总览圆点的在线口径：待机、正常、告警算在线。
// 断链（LINK_DOWN）和有线读数过期（LINK_STALE）算离线。
bool vital_view_online(const vital_view_t *v);

bool vital_model_any_alarm(void);

// 语音报警要按"最严重的一项"选话术，所以除了 bool 还要知道是哪一类。
// 枚举值同时被 cabin_voice.c 当语音索引用，顺序即优先级（越靠前越急）。
typedef enum {
    VITAL_ALARM_NONE = 0,
    VITAL_ALARM_SPO2_LOW,    // 血氧偏低，最急
    VITAL_ALARM_HR_LOW,      // 心率过缓
    VITAL_ALARM_HR_HIGH,     // 心率过速
    VITAL_ALARM_CO2_HIGH,    // 二氧化碳偏高
} vital_alarm_t;

// 返回当前最严重的一类告警。两路体征 + 环境一起看，无告警返回 VITAL_ALARM_NONE。
vital_alarm_t vital_model_worst_alarm(void);

#ifdef __cplusplus
}
#endif
