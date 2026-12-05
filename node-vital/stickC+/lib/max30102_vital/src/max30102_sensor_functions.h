#ifndef MAX30102_SENSOR_FUNCTIONS_H
#define MAX30102_SENSOR_FUNCTIONS_H

// ============================================================================
//  MAX30102 心率 / 血氧驱动（cabin-vital 共用库）
//
//  从 firmware/node-vital/stickC+/src/UIv0 抽出并库化，UIv0 / UIv1 及后续
//  任何 env 共用这一份，不要在 src/UIv*/ 或 test/ 下再放副本（会撞重复定义）。
//
//  用法：
//      vitalBegin();          // setup：开 HAT 电 -> 扫总线 -> 初始化
//      vitalUpdate();         // loop：非阻塞取一个样本
//      VitalState s = vitalState();
//      vitalHeartRate() / vitalSpo2()
// ============================================================================

#include <Arduino.h>
#include <Wire.h>
#include "MAX30105.h"
#include "spo2_algorithm.h"

// ---- M5StickC Plus HAT 口 I2C 引脚（Grove 口 32/33 会在初始化时自动回退尝试）
#define I2C_SDA_PIN 0
#define I2C_SCL_PIN 26

// ---- 血氧算法窗口长度（25Hz 抽样下 = 4s）
// 不要叫 bufferLength：M5GFX 的 LGFX_Sprite::bufferLength() 同名，宏会把方法声明替换掉
#define MAX30102_BUFFER_LEN 100

// 界面状态机（UI 直接映射到状态栏，不要自己拼条件）
enum class VitalState : uint8_t
{
    SensorError = 0, // 传感器没插好 / 初始化失败
    NoFinger,        // 没放手指
    WeakSignal,      // 有手指但还没攒够有效波形（刚贴上 / 压得不好）
    Measuring,       // 心率 + 血氧都有效
};

// ---- 传感器对象与缓冲（保留原全局名，UIv0 代码不用改）
extern MAX30105 Sensor;
extern uint32_t irBuffer[MAX30102_BUFFER_LEN];
extern uint32_t redBuffer[MAX30102_BUFFER_LEN];

extern int32_t spo2;
extern int8_t validSPO2;
extern int beatAvg;
extern byte num_fail;
extern bool fingerPresent;

// ---- 生命周期
bool initMAX30102Sensor(); // 开电 + 扫 HAT/Grove 总线 + 配置传感器
void sensorLoop();         // 非阻塞采样（每个 loop 调一次即可）

// ---- 读数
int getAverageHeartRate(); // bpm（heartRateValid() 为 false 时无意义）
bool heartRateValid();
bool heartBeatEdge();      // 刚检测到一次心跳上升沿；调用后清除，供 LED 同步
int getCurrentSPO2();      // %（validSPO2 为 false 时无意义）

// ---- 汇总状态（推荐 UI 用这一个，别自己判断组合）
VitalState vitalState();
bool vitalSensorOk();
uint32_t vitalLastIr();    // 最近一次 IR 原始值（调试 / 手指检测阈值参考）
bool vitalTakeIr(uint32_t *out); // 取走本圈新读到的一颗 IR；没有新样本返回 false

#endif // MAX30102_SENSOR_FUNCTIONS_H
