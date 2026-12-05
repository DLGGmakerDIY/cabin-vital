#pragma once

#include "vital_model.h"

#ifdef __cplusplus
extern "C" {
#endif

// 用语音播报一次越限告警，替代哑掉的蜂鸣器。
//
// 内部把播放投递到小智主任务，复用已经打开的 ES8388（AudioService::PlaySound），
// 不新建 codec、不抢 I2S。策略：
//   - 设备在忙（聆听/说话/配网）时这一轮跳过，不打断用户对话；
//   - 同一类告警 60 秒内不重复，避免每轮轮询都念一遍；
//   - 告警类型变化（如心率低 → 血氧低）立刻播新的；
//   - 传 VITAL_ALARM_NONE 表示已恢复，下次越限立即播。
//
// 返回 1 表示这一轮已排入播放（界面据此显示"已播报"），0 表示让路或还在冷却。
// 可在任意任务调用，不阻塞、不持锁。
int cabin_voice_alarm(vital_alarm_t kind);

#ifdef __cplusplus
}
#endif
