#ifndef UI_V1_H
#define UI_V1_H

// ============================================================================
//  UIv1 —— cabin-vital stickC+ 体征界面（方案 A3：双卡片 + 底部状态栏）
//
//  设计稿与风格对齐表见同目录 README.md；
//  预览渲染脚本 design/render_ui_v3.py（坐标一一对应）。
//
//  用法：
//      uiBegin();                      // setup：建 sprite、预渲染图标
//      uiDraw(model);                  // 整帧重画（界面 1 建议 10Hz；界面 2 只在版式变化时）
//      uiWavePush(ir, draw);          // 界面 2：100Hz IR 里每 4 点落一列，只推写头
//      uiWaveService(model);          // 界面 2：心率数字变了只刷数字区
// ============================================================================

#include <Arduino.h>
#include "max30102_sensor_functions.h" // VitalState

struct UiModel
{
    VitalState state;   // 界面状态（状态栏 + 数值/图标的呈现方式）
    int hr;             // 心率 bpm（WeakSignal 时应传"上次有效值"以调暗显示）
    int spo2;           // 血氧 %（同上）
    int battery;        // 0~100，<0 未知
    bool charging;      // 是否充电中
    bool ledEspnow;     // LED 模式：false=心跳闪烁 / true=ESP-NOW 发送闪烁（状态栏右缘指示）
    uint8_t page;       // 0 双卡片（界面 1），1 心率曲线（界面 2，BtnB 切换）
};

void uiBegin();
void uiDraw(const UiModel &m);
void uiWavePush(uint32_t ir, bool draw); // draw=true 且当前正在显示曲线时，只把写头那一列送到屏幕
void uiWaveReset();                      // 离手 / 传感器断开：清掉曲线缓冲
void uiWaveService(const UiModel &m);    // 曲线页的局部刷新（数字、必要时整帧）

#endif // UI_V1_H
