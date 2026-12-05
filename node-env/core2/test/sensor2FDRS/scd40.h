#pragma once

#include <Arduino.h>
#include <Wire.h>

// Unit CO2（板载 Sensirion SCD40，I2C 地址 0x62）的驱动封装。
//
// 对外只暴露「自检 / 启动测量 / 取数」三件事，SCD4x 的命令码与寄存器细节
// 封在 .cpp 里（见 docs/07-工程结构.md：头文件只公开调用方需要的接口）。
// 底层用 Sensirion 官方库 sensirion/Sensirion I2C SCD4x，见 platformio.ini。

#define SCD40_I2C_ADDR 0x62

struct Scd40Reading {
  uint16_t co2_ppm;       // 二氧化碳浓度 ppm
  float    temp_c;        // 温度 ℃（芯片自发热，通常比环境高 1~3 ℃）
  float    humidity_rh;   // 相对湿度 %RH
};

// 绑定 I2C 总线。只存引用，不发命令、不阻塞。
void scd40_init(TwoWire &bus);

// 芯片自检，**阻塞约 10 s**。*statusOut != 0 表示芯片自报故障。
// 返回 Sensirion 错误码，0 = 通过；错误文字用 scd40_error_text() 取。
// 注意：SCD40 要求先停止周期测量才能执行自检。
int16_t scd40_selftest(uint16_t *statusOut);

// 读唯一序列号（有多个 Unit CO2 时可用来区分是哪一颗）。
// 同样要求处于空闲（非周期测量）状态。
int16_t scd40_read_serial(uint64_t *serialOut);

// 周期测量。周期固定约 5 s，启动后第一组有效数据要等约 5 s。
int16_t scd40_start_periodic();
int16_t scd40_stop_periodic();

// 轮询取数。有新数据 → 填 *out 并返回 true；还没到 / 出错 → false。
bool scd40_poll(Scd40Reading *out);

// 最近一次操作的错误码（0 = 无错）
int16_t scd40_last_error();
// 错误码 → 人话（来自 Sensirion Core 的 errorToString）
const char *scd40_error_text(int16_t err);
