#ifndef FIFO_RATE_H
#define FIFO_RATE_H

#include "mbed.h"

// 把 MAX30102 的 FIFO 输出率从「4 点平均 → 25Hz」改成「不平均 → 100sps 直接进 FIFO」。
// 25Hz 一个心跳只有 25 个点，画出来发棱、检波的时间分辨率也只有 40ms；
// 100Hz 才有 100 个点，波形看得清、峰值定位也准。
//
// 为什么不改共享驱动 max30102.cpp 的默认值：examples 里的 test/heartrate、test/spo2
// 和 25Hz 的算法时间基准（100 点 = 4 秒）绑在一起，驱动默认保持 25Hz 不动；
// 需要 100Hz 的调用方（正式固件、realtime_alldata）在 configure() 之后自己补一次。
//
// 用法（顺序不能反，configure() 会复位芯片、把 SMP_AVE 打回 4 点）：
//     sensor.configure(Max30102::LED_PA_HR) && fifo_rate_set(i2c, 0)
//
// smp_ave_shift：FIFO_CONFIG 里 SMP_AVE 字段的值，写的是「平均几个点」的指数
//                0 = 1 点（100Hz）、2 = 4 点（25Hz）。合法范围 0..4。
// 返回 false：I2C 不通、采样率不是 100sps、或写回读校验不过。
bool fifo_rate_set(I2C &i2c, int smp_ave_shift);

// 读 MAX30102 的 FIFO 溢出计数（寄存器 0x05）。
// 芯片每次因为 FIFO 满而丢掉一组样点就 +1 —— 这是「丢样」最直接的证据，
// 比自己在本侧猜可靠。复位（configure() 会做）之后从 0 开始累加。
//
// 为什么要看这个数：心率算法按「样点数 ÷ 采样率」算时间，丢样会让读数整体偏高。
// 见 hr_est.h 顶部的对照实验数据。
//
// 返回 false：I2C 不通。
bool fifo_ovf_read(I2C &i2c, uint8_t *out);

#endif
