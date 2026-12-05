#pragma once

#include "gui_guider.h"

#ifdef __cplusplus
extern "C" {
#endif

// 把 vital_model 画到已建好的页上。调用时必须已持有 LVGL 锁
// （小智的显示锁，或 LVGL 定时器回调）。
void ui_bind_start(lv_ui *ui);

// 切到新建的页之后立刻刷一次，避免先闪出设计稿里的假文案。
void ui_bind_refresh(void);

#ifdef __cplusplus
}
#endif
