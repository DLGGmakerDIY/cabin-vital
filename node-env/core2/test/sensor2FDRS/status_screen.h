#pragma once

#include <Arduino.h>
#include "scd40.h"

// Core2 自带 LCD（320x240，横屏）的状态屏。
//
// 只显示"跑到哪一步了 + 读到什么"，**不做告警判定**：
// 阈值判定与告警由 Tab5 统一负责（见 docs/06-系统架构.md，Node 只采集与上报）。

void screen_begin();

// 顶部阶段横幅，例如 "阶段 0 · 扫 I2C 总线"
void screen_set_stage(const char *text);
// 底部一行提示 / 诊断信息
void screen_set_note(const char *text);
// I2C 总线扫描结果
void screen_set_scan(uint8_t devCount, bool co2Found);
// 芯片序列号（0 = 还没读到）
void screen_set_serial(uint64_t serial);
// 最近一组读数
void screen_set_reading(const Scd40Reading &r);
// ESP-NOW 上报计数（成功 / 失败）
void screen_set_link(uint32_t sentOk, uint32_t sentFail);
// 电源状态：电池电压 / 是否插着 USB（VBUS 在位）。和 TX 计数同一行显示
void screen_set_power(float vbat_v, bool vbus_in);

// 真正刷新屏幕。内部限速约 4 Hz，可以在 loop 里随便调。
void screen_tick();

// 立即重画一次，忽略限速。用在"马上要阻塞几秒"之前
//（例如 SCD40 那 10 s 自检），否则那几秒里屏幕还停在上一次内容。
void screen_refresh();
