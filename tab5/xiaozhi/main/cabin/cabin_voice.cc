// 体征越限的语音报警。
//
// 之前的 speaker_beep() 是空函数：想另起一路 codec 发方波，会和小智抢 I2S。
// 这里改走小智自己的音频通道——AudioService::PlaySound() 复用已经打开的
// ES8388，只是往解码队列推包，不存在抢 I2S 的问题。
//
// 设备端没有本地 TTS，所以话术是烧进固件的固定 ogg（assets/locales/<lang>/alarm_*.ogg），
// 由 gen_lang.py 生成 Lang::Sounds::OGG_ALARM_* 常量。
#include "cabin_voice.h"

#include <cstdint>
#include <string_view>

#include "application.h"
#include "assets/lang_config.h"
#include "device_state.h"
#include "esp_log.h"
#include "esp_timer.h"

static const char *TAG = "cabin_voice";

// 同一类告警 60 秒内只念一次。语音不像蜂鸣器可以一直响，
// 念太密反而吵，留出间隔还能让人先处理。
static const int64_t kRepeatCooldownUs = 60LL * 1000 * 1000;

// s_last_kind / s_last_play_us 只由轮询任务读写；s_inflight 两边都会碰，故加 volatile。
static volatile bool s_inflight = false;
static vital_alarm_t s_last_kind = VITAL_ALARM_NONE;
static int64_t s_last_play_us = 0;

static std::string_view sound_for(vital_alarm_t kind)
{
    switch (kind) {
    case VITAL_ALARM_SPO2_LOW:
        return Lang::Sounds::OGG_ALARM_SPO2_LOW;
    case VITAL_ALARM_HR_LOW:
        return Lang::Sounds::OGG_ALARM_HR_LOW;
    case VITAL_ALARM_HR_HIGH:
        return Lang::Sounds::OGG_ALARM_HR_HIGH;
    case VITAL_ALARM_CO2_HIGH:
        return Lang::Sounds::OGG_ALARM_CO2_HIGH;
    default:
        return {};
    }
}

extern "C" int cabin_voice_alarm(vital_alarm_t kind)
{
    if (kind == VITAL_ALARM_NONE) {
        // 恢复正常：清掉"上次是哪类"，下一轮越限不用等冷却。
        s_last_kind = VITAL_ALARM_NONE;
        return 0;
    }

    if (s_inflight) {
        return 0;
    }

    // 同类告警还在冷却窗口内，直接跳过（这是最常见的路径）。
    const int64_t now = esp_timer_get_time();
    if (kind == s_last_kind && s_last_play_us != 0 && (now - s_last_play_us) < kRepeatCooldownUs) {
        return 0;
    }

    auto &app = Application::GetInstance();
    // 用户正在跟小智对话时插播会把语音打断，这一轮让路，下轮轮询再试。
    if (app.GetDeviceState() != kDeviceStateIdle) {
        return 0;
    }

    if (sound_for(kind).empty()) {
        return 0;
    }

    s_last_kind = kind;
    s_last_play_us = now;
    s_inflight = true;

    // 投递到主任务再播：PlaySound 会碰 codec 和解码队列，和主任务同线程最稳。
    app.Schedule([kind]() {
        s_inflight = false;
        auto &app = Application::GetInstance();
        // 排队期间可能刚被唤醒，再核一次状态。
        if (app.GetDeviceState() != kDeviceStateIdle) {
            return;
        }
        ESP_LOGW(TAG, "语音报警 kind=%d", static_cast<int>(kind));
        app.PlaySound(sound_for(kind));
    });

    return 1;
}
