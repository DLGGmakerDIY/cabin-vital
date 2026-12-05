/*
* Copyright 2024 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/


#ifndef __CUSTOM_H_
#define __CUSTOM_H_
#ifdef __cplusplus
extern "C" {
#endif

#include "gui_guider.h"

void custom_init(lv_ui *ui);

/* 小智侧实现：亮度走板级背光，切页时把状态/字幕收到当前页胶囊。 */
void cv_backlight_set(int percent);
/* 当前背光目标档位，0–100。没有背光时返回 -1。 */
int cv_backlight_get(void);
/* 语音/MCP 调亮度后同步 P7 滑条与百分比文字（内部自带 LVGL 加锁） */
void cv_brightness_ui_sync(int percent);
/* P7「提示音量」滑条：调 ES8388 输出音量，语音播报和对话共用这一路。 */
void cv_volume_set(int percent);
/* 当前输出音量，0–100。没有 codec 时返回 -1。 */
int cv_volume_get(void);
/* 语音/MCP 调音量后同步 P7 滑条与百分比文字（内部自带 LVGL 加锁） */
void cv_volume_ui_sync(int percent);
void cv_xiaozhi_on_page(int idx);

#ifdef __cplusplus
}
#endif
#endif /* EVENT_CB_H_ */
