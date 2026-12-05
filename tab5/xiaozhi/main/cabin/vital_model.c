// 有线 / 无线体征的一份快照。不碰 USB、不碰 UART、不碰 LVGL。
#include "vital_model.h"

#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

static SemaphoreHandle_t s_mu;

typedef struct {
    bool link_up;
    int64_t sample_us;
    int hr;
    int spo2;
    bool hr_valid;
    bool spo2_valid;
    bool finger;          // PICO 报的 FINGER，跟 hr_valid 无关
    unsigned lines;
    unsigned bad_lines;
    unsigned overflows;
    unsigned hz;
    unsigned win_lines;
    int64_t win_us;
} pico_state_t;

typedef struct {
    bool gateway_online;
    int64_t alive_us;   // 最近一次 stickC 在线心跳（type=52）或读数帧，0 = 还没有
    int hr;
    int spo2;
    int64_t hr_us;
    int64_t spo2_us;
    int64_t sample_us;
    int64_t interval_us;
    bool have_sample;
} stick_state_t;

typedef struct {
    int64_t us;
    int value;
    bool have;
} env_ch_t;

static pico_state_t s_pico;
static int s_hr_trend[HR_TREND_SEC];
static int64_t s_hr_trend_sec[HR_TREND_SEC];
static int s_co2_trend[CO2_TREND_POINTS];
static int64_t s_co2_trend_st[CO2_TREND_POINTS];
static stick_state_t s_stick;
static int64_t s_core2_us;
static env_ch_t s_co2;
static env_ch_t s_temp;
static env_ch_t s_hum;
/* 越限连续计数：到 ALARM_CONFIRM_N 才允许告警标志置位（防单次抖动误报）。 */
static int s_pico_hr_bad;
static int s_pico_spo2_bad;
static int s_stick_hr_bad;
static int s_stick_spo2_bad;
static int s_co2_bad;

void vital_model_init(void)
{
    s_mu = xSemaphoreCreateMutex();
}

static bool fresh(int64_t then_us, int stale_ms, int64_t now_us)
{
    if (then_us <= 0) {
        return false;
    }
    return (now_us - then_us) / 1000 <= stale_ms;
}

// 越限连续计数：有效且越限 +1（封顶 ALARM_CONFIRM_N 即够用），有效且正常清零，
// 无效读数不动——佩戴不稳/丢帧既不累计也不把已攒的确认清掉。
static int note_bad_locked(int bad, bool valid, bool beyond)
{
    if (!valid) {
        return bad;
    }
    if (!beyond) {
        return 0;
    }
    return bad < ALARM_CONFIRM_N ? bad + 1 : bad;
}

static void fill_levels(vital_view_t *out, bool link_up, bool sample_fresh,
                        bool hr_fresh, int hr, bool spo2_fresh, int spo2,
                        int hr_bad, int spo2_bad)
{
    out->gateway_online = link_up;
    out->hr = hr;
    out->spo2 = spo2;
    out->hr_show = hr_fresh && hr > 0;
    out->spo2_show = spo2_fresh && spo2 > 0;
    // 当次读数越限 + 连续满 3 次才置位。计数满 3 后当前值回落即自动复位，
    // 所以这里仍要检查当前值是否越限。
    out->hr_alarm = out->hr_show && hr_bad >= ALARM_CONFIRM_N &&
                    (hr < HR_LOW || hr > HR_HIGH);
    out->spo2_alarm = out->spo2_show && spo2_bad >= ALARM_CONFIRM_N && spo2 < SPO2_LOW;

    if (!link_up) {
        out->link = LINK_DOWN;
        out->hr_show = false;
        out->spo2_show = false;
        out->hr_alarm = false;
        out->spo2_alarm = false;
    } else if (!sample_fresh) {
        out->link = LINK_STALE;
        out->hr_show = false;
        out->spo2_show = false;
        out->hr_alarm = false;
        out->spo2_alarm = false;
    } else if (!out->hr_show && !out->spo2_show) {
        out->link = LINK_IDLE;
    } else if (out->hr_alarm || out->spo2_alarm) {
        out->link = LINK_ALARM;
    } else {
        out->link = LINK_OK;
    }
}

void vital_model_set_pico_link(bool up)
{
    xSemaphoreTake(s_mu, portMAX_DELAY);
    s_pico.link_up = up;
    if (!up) {
        s_pico.hz = 0;
    }
    xSemaphoreGive(s_mu);
}

// 这一秒有有效心率就记下。同一秒多行时留下最后一笔。sec 从 1 起，0 表示这一格还空着。
static void note_hr_trend_locked(int hr, bool hr_valid, int64_t now_us)
{
    if (!hr_valid || hr <= 0) {
        return;
    }
    int64_t sec = now_us / 1000000;
    if (sec <= 0) {
        sec = 1;
    }
    const int idx = (int)(sec % HR_TREND_SEC);
    s_hr_trend[idx] = hr;
    s_hr_trend_sec[idx] = sec;
}

void vital_model_set_pico_sample(int hr, int spo2, bool hr_valid, bool spo2_valid, int finger)
{
    // finger 只看手指贴没贴住，跟心率血氧有没有算出来是两件事：
    // 手指刚放上、算法还在攒样本时就是 true，界面这时该显示「已佩戴」。
    const int64_t now = esp_timer_get_time();
    xSemaphoreTake(s_mu, portMAX_DELAY);
    s_pico.sample_us = now;
    s_pico.hr = hr;
    s_pico.spo2 = spo2;
    s_pico.hr_valid = hr_valid;
    s_pico.spo2_valid = spo2_valid;
    s_pico.finger = finger != 0;
    s_pico_hr_bad = note_bad_locked(s_pico_hr_bad, hr_valid && hr > 0,
                                    hr < HR_LOW || hr > HR_HIGH);
    s_pico_spo2_bad = note_bad_locked(s_pico_spo2_bad, spo2_valid && spo2 > 0,
                                      spo2 < SPO2_LOW);
    note_hr_trend_locked(hr, hr_valid, now);
    s_pico.lines++;
    s_pico.win_lines++;
    if (s_pico.win_us == 0) {
        s_pico.win_us = now;
    }
    if (now - s_pico.win_us >= 1000000) {
        s_pico.hz = s_pico.win_lines;
        s_pico.win_lines = 0;
        s_pico.win_us = now;
    }
    xSemaphoreGive(s_mu);
}

void vital_model_note_pico_overflow(void)
{
    xSemaphoreTake(s_mu, portMAX_DELAY);
    s_pico.overflows++;
    xSemaphoreGive(s_mu);
}

void vital_model_note_pico_bad_line(void)
{
    xSemaphoreTake(s_mu, portMAX_DELAY);
    s_pico.bad_lines++;
    xSemaphoreGive(s_mu);
}

void vital_model_set_gateway(bool online)
{
    xSemaphoreTake(s_mu, portMAX_DELAY);
    s_stick.gateway_online = online;
    xSemaphoreGive(s_mu);
}

// 心率和血氧是两条帧，往往隔几毫秒到。间隔只在「下一拍」时更新，不把一对帧当成两次上报。
static void note_stick_time_locked(int64_t now)
{
    if (s_stick.sample_us > 0) {
        const int64_t gap = now - s_stick.sample_us;
        if (gap > 200000) {
            s_stick.interval_us = gap;
        }
    }
    s_stick.sample_us = now;
    s_stick.have_sample = true;
}

void vital_model_set_stick_hr(int hr)
{
    const int64_t now = esp_timer_get_time();
    xSemaphoreTake(s_mu, portMAX_DELAY);
    s_stick.hr = hr;
    s_stick.hr_us = now;
    s_stick.alive_us = now; // 读数帧本身就证明设备在线
    s_stick_hr_bad = note_bad_locked(s_stick_hr_bad, hr > 0,
                                     hr < HR_LOW || hr > HR_HIGH);
    note_stick_time_locked(now);
    xSemaphoreGive(s_mu);
}

void vital_model_set_stick_spo2(int spo2)
{
    const int64_t now = esp_timer_get_time();
    xSemaphoreTake(s_mu, portMAX_DELAY);
    s_stick.spo2 = spo2;
    s_stick.spo2_us = now;
    s_stick.alive_us = now;
    s_stick_spo2_bad = note_bad_locked(s_stick_spo2_bad, spo2 > 0, spo2 < SPO2_LOW);
    note_stick_time_locked(now);
    xSemaphoreGive(s_mu);
}

// stickC 在线心跳（type=52，3s 一帧）。只刷存活时间戳，不碰读数/间隔，
// 口径与 Core2 的 note_core2 一致：设备可达 ≠ 在测量。
void vital_model_note_stick_alive(void)
{
    const int64_t now = esp_timer_get_time();
    xSemaphoreTake(s_mu, portMAX_DELAY);
    s_stick.alive_us = now;
    xSemaphoreGive(s_mu);
}

void vital_model_note_core2(void)
{
    xSemaphoreTake(s_mu, portMAX_DELAY);
    s_core2_us = esp_timer_get_time();
    xSemaphoreGive(s_mu);
}

static void set_env_locked(env_ch_t *ch, int value, int64_t now)
{
    ch->us = now;
    ch->value = value;
    ch->have = true;
    s_core2_us = now;
}

// 同一格里多笔读数留最后一笔。格号从 1 起，0 表示这一格还空着。
static void note_co2_trend_locked(int ppm, int64_t now_us)
{
    if (ppm <= 0) {
        return;
    }
    int64_t st = now_us / ((int64_t)CO2_TREND_BUCKET_S * 1000000);
    if (st <= 0) {
        st = 1;
    }
    const int idx = (int)(st % CO2_TREND_POINTS);
    s_co2_trend[idx] = ppm;
    s_co2_trend_st[idx] = st;
}

void vital_model_set_core2_co2(int ppm)
{
    const int64_t now = esp_timer_get_time();
    xSemaphoreTake(s_mu, portMAX_DELAY);
    set_env_locked(&s_co2, ppm, now);
    note_co2_trend_locked(ppm, now);
    s_co2_bad = note_bad_locked(s_co2_bad, ppm > 0, ppm > CO2_HIGH);
    xSemaphoreGive(s_mu);
}

void vital_model_set_core2_temp_x10(int x10)
{
    const int64_t now = esp_timer_get_time();
    xSemaphoreTake(s_mu, portMAX_DELAY);
    set_env_locked(&s_temp, x10, now);
    xSemaphoreGive(s_mu);
}

void vital_model_set_core2_hum(int percent)
{
    const int64_t now = esp_timer_get_time();
    xSemaphoreTake(s_mu, portMAX_DELAY);
    set_env_locked(&s_hum, percent, now);
    xSemaphoreGive(s_mu);
}

static bool env_fresh_locked(const env_ch_t *ch, int64_t now)
{
    return ch->have && fresh(ch->us, STICKC_STALE_MS, now);
}

void vital_model_env_view(env_view_t *out)
{
    const int64_t now = esp_timer_get_time();
    xSemaphoreTake(s_mu, portMAX_DELAY);
    out->co2_ok = env_fresh_locked(&s_co2, now);
    out->temp_ok = env_fresh_locked(&s_temp, now);
    out->hum_ok = env_fresh_locked(&s_hum, now);
    out->co2 = s_co2.value;
    out->temp_x10 = s_temp.value;
    out->hum = s_hum.value;
    xSemaphoreGive(s_mu);
}

bool vital_model_core2_online(void)
{
    const int64_t now = esp_timer_get_time();
    xSemaphoreTake(s_mu, portMAX_DELAY);
    const bool online = fresh(s_core2_us, STICKC_STALE_MS, now);
    xSemaphoreGive(s_mu);
    return online;
}

void vital_model_pico_hr_trend(hr_trend_view_t *out)
{
    for (int i = 0; i < HR_TREND_SEC; i++) {
        out->ok[i] = false;
        out->y[i] = 0;
    }
    out->any = false;
    out->avg = 0;

    const int64_t now_sec = esp_timer_get_time() / 1000000;
    xSemaphoreTake(s_mu, portMAX_DELAY);
    int sum = 0;
    int n = 0;
    for (int i = 0; i < HR_TREND_SEC; i++) {
        const int64_t want = now_sec - (HR_TREND_SEC - 1 - i);
        if (want <= 0) {
            continue;
        }
        const int idx = (int)(want % HR_TREND_SEC);
        if (s_hr_trend_sec[idx] != want) {
            continue;
        }
        out->ok[i] = true;
        out->y[i] = s_hr_trend[idx];
        sum += s_hr_trend[idx];
        n++;
    }
    xSemaphoreGive(s_mu);
    if (n > 0) {
        out->any = true;
        out->avg = (sum + n / 2) / n;
    }
}

void vital_model_co2_trend(co2_trend_view_t *out)
{
    for (int i = 0; i < CO2_TREND_POINTS; i++) {
        out->ok[i] = false;
        out->y[i] = 0;
    }
    out->any = false;
    out->peak = 0;

    const int64_t now_st = esp_timer_get_time() / ((int64_t)CO2_TREND_BUCKET_S * 1000000);
    xSemaphoreTake(s_mu, portMAX_DELAY);
    for (int i = 0; i < CO2_TREND_POINTS; i++) {
        const int64_t want = now_st - (CO2_TREND_POINTS - 1 - i);
        if (want <= 0) {
            continue;
        }
        const int idx = (int)(want % CO2_TREND_POINTS);
        if (s_co2_trend_st[idx] != want) {
            continue;
        }
        out->ok[i] = true;
        out->y[i] = s_co2_trend[idx];
        if (s_co2_trend[idx] > out->peak) {
            out->peak = s_co2_trend[idx];
        }
    }
    xSemaphoreGive(s_mu);
    if (out->peak > 0) {
        out->any = true;
    }
}

bool vital_view_online(const vital_view_t *v)
{
    if (v == NULL) {
        return false;
    }
    return v->link == LINK_IDLE || v->link == LINK_OK || v->link == LINK_ALARM;
}

void vital_model_pico_view(vital_view_t *out)
{
    const int64_t now = esp_timer_get_time();
    xSemaphoreTake(s_mu, portMAX_DELAY);
    const bool sample_fresh = fresh(s_pico.sample_us, PICO_STALE_MS, now);
    const bool hr_fresh = sample_fresh && s_pico.hr_valid;
    const bool spo2_fresh = sample_fresh && s_pico.spo2_valid;
    fill_levels(out, s_pico.link_up, sample_fresh, hr_fresh, s_pico.hr, spo2_fresh, s_pico.spo2,
                s_pico_hr_bad, s_pico_spo2_bad);
    out->finger_on = sample_fresh && s_pico.finger;
    out->sample_us = s_pico.sample_us;
    out->interval_us = 0;
    out->hz = (out->link == LINK_OK || out->link == LINK_ALARM || out->link == LINK_IDLE)
                  ? s_pico.hz : 0;
    out->overflows = s_pico.overflows;
    out->bad_lines = s_pico.bad_lines;
    xSemaphoreGive(s_mu);
}

void vital_model_stick_view(vital_view_t *out)
{
    const int64_t now = esp_timer_get_time();
    xSemaphoreTake(s_mu, portMAX_DELAY);
    // 设备可达 = 在线心跳（type=52，3s 一帧）或读数帧 12s 内来过。网关心跳只能
    // 证明网关活着，不能证明 stickC 开着机，所以不拿它判 stickC 在线。
    const bool link_up = fresh(s_stick.alive_us, STICKC_ALIVE_MS, now);
    const bool hr_fresh = link_up && fresh(s_stick.hr_us, STICKC_STALE_MS, now);
    const bool spo2_fresh = link_up && fresh(s_stick.spo2_us, STICKC_STALE_MS, now);
    const bool sample_fresh = link_up && fresh(s_stick.sample_us, STICKC_STALE_MS, now);
    fill_levels(out, link_up, sample_fresh, hr_fresh, s_stick.hr, spo2_fresh, s_stick.spo2,
                s_stick_hr_bad, s_stick_spo2_bad);
    // 设备在线但 10s 内没有测量帧（没放手指 / 传感器没接）→ 在线待机，
    // 不是离线（旧口径把这种状态当 LINK_STALE，P1/P3 会显示「离线」，误导）。
    if (link_up && !sample_fresh)
        out->link = LINK_IDLE;
    // 无线没有手指检测字段，拿「这一拍有有效读数」当佩戴。
    out->finger_on = out->hr_show || out->spo2_show;
    out->sample_us = s_stick.sample_us;
    out->interval_us = s_stick.interval_us;
    out->hz = 0;
    out->overflows = 0;
    out->bad_lines = 0;
    xSemaphoreGive(s_mu);
}

bool vital_model_any_alarm(void)
{
    vital_view_t pico;
    vital_view_t stick;
    vital_model_pico_view(&pico);
    vital_model_stick_view(&stick);
    return pico.link == LINK_ALARM || stick.link == LINK_ALARM;
}

vital_alarm_t vital_model_worst_alarm(void)
{
    vital_view_t pico;
    vital_view_t stick;
    env_view_t env;
    vital_model_pico_view(&pico);
    vital_model_stick_view(&stick);
    vital_model_env_view(&env);

    // 血氧最低也最急，两路任一路低就先报它。
    if (pico.spo2_alarm || stick.spo2_alarm) {
        return VITAL_ALARM_SPO2_LOW;
    }
    // 心率过缓比过速危险，先单独挑出来。
    if ((pico.hr_alarm && pico.hr < HR_LOW) || (stick.hr_alarm && stick.hr < HR_LOW)) {
        return VITAL_ALARM_HR_LOW;
    }
    if (pico.hr_alarm || stick.hr_alarm) {
        return VITAL_ALARM_HR_HIGH;
    }
    // 环境数据要新鲜才算：10 秒没新帧时 co2_ok 为 false，别拿旧值报警。
    // 同样要连续满 3 次读数越限。
    xSemaphoreTake(s_mu, portMAX_DELAY);
    const bool co2_confirmed = s_co2_bad >= ALARM_CONFIRM_N;
    xSemaphoreGive(s_mu);
    if (env.co2_ok && env.co2 > CO2_HIGH && co2_confirmed) {
        return VITAL_ALARM_CO2_HIGH;
    }
    return VITAL_ALARM_NONE;
}
