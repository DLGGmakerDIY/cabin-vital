#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// 越限报警入口。不依赖界面，200ms 轮询一次体征与环境，越限时让小智念一句预置话术
// （见 cabin_voice.cc）。同一类告警 60 秒内不重复。见 docs/10 §8。
void alarm_beep_start(void);

// 最近 60 秒内是否播报过，界面用来显示「语音已播报 · 60s 冷却」。
bool alarm_beep_cooling(void);

// 0–100，设置页「提示音量」滑条调用。当前实现只存值：语音走小智的输出音量，
// 这里不额外调幅，避免和对话音量各调一套。
void alarm_beep_set_volume(int percent);

// 智能预警页「报警」开关调这个。关掉后越限仍然判定、界面照样变红，只是不播语音。
// 默认开启（与设计稿一致）。
void alarm_beep_set_enabled(bool on);
bool alarm_beep_enabled(void);

#ifdef __cplusplus
}
#endif
