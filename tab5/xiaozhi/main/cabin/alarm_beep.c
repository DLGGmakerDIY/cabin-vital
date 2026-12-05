// 体征/环境越限的报警入口。
//
// 原来这里想驱动蜂鸣器发方波，但 Tab5 的喇叭只有 ES8388 一路、且被小智占着，
// 另起 codec 会抢 I2S，所以 speaker_beep() 一直是空函数（只判定不响）。
// 现在改成语音播报：走小智自己的音频通道念一句预置话术，见 cabin_voice.cc。
//
// 本文件只保留三件事：轮询判定、报警开关、播报时间戳（界面用来显示"已播报"）。
#include "alarm_beep.h"

#include <stdint.h>

#include "cabin_voice.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "vital_model.h"

static const char *TAG = "alarm_beep";

// 界面小字"已播报 · 60s 冷却"的显示窗口，与 cabin_voice 内的重复冷却保持一致。
static const uint32_t kRecentMs = 60 * 1000;

static volatile uint32_t s_last_alarm_ms;
static volatile bool s_enabled = true;   // 智能预警页「报警」开关，默认开
static int s_volume = 80;

void alarm_beep_set_volume(int percent)
{
    if (percent < 0) {
        percent = 0;
    }
    if (percent > 100) {
        percent = 100;
    }
    s_volume = percent;
}

void alarm_beep_set_enabled(bool on)
{
    s_enabled = on;
    ESP_LOGI(TAG, "报警开关: %s", on ? "开" : "关");
}

bool alarm_beep_enabled(void)
{
    return s_enabled;
}

bool alarm_beep_cooling(void)
{
    if (s_last_alarm_ms == 0) {
        return false;
    }
    const uint32_t now_ms = (uint32_t)(esp_timer_get_time() / 1000);
    return (now_ms - s_last_alarm_ms) < kRecentMs;
}

static void alarm_task(void *arg)
{
    (void)arg;
    while (true) {
        // 两路体征 + CO2 一起判，取最严重的一项决定说哪句。
        const vital_alarm_t kind = vital_model_worst_alarm();

        // 开关关掉时只封语音：判定、界面变红、告警卡片都照旧，
        // 别让用户以为"关声音 = 不报警"。
        if (!s_enabled) {
            cabin_voice_alarm(VITAL_ALARM_NONE);
        } else if (cabin_voice_alarm(kind)) {
            s_last_alarm_ms = (uint32_t)(esp_timer_get_time() / 1000);
        }

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

void alarm_beep_start(void)
{
    ESP_LOGW(TAG, "越限改由语音播报（cabin_voice），不走蜂鸣");
    xTaskCreate(alarm_task, "alarm_beep", 4096, NULL, 3, NULL);
}
