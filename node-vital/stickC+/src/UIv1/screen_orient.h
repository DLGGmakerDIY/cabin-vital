// screen_orient.h —— 屏向自适配（StickC Plus 板载 MPU6886）
//
// 与 Tab5（BMI270）/ Core2（MPU6886）同一套思路：只看一根轴的重力分量，
// 只区分「正放 / 倒放」两种姿态，在同一个横屏里把画面转 180°。
#ifndef SCREEN_ORIENT_H
#define SCREEN_ORIENT_H

#include <Arduino.h>

// 设计朝向 = 横屏 240x135（splash 与主界面都按这个尺寸画）
#define UI_ROT_DESIGN  1
// 倒放 = 同一横屏转 180°
#define UI_ROT_FLIPPED 3

// 初始化屏向跟随。必须在 M5.begin() 之后、splash 之前调用：
// 内部读一次加速度，若设备已经是倒放姿态，就直接以倒放朝向开机，
// 免得开机动画和主界面先倒着显示一次。
// IMU 打不开（M5Unified 0.1.6 只认 MPU6886/SH200Q，Plus2 的 BMI270 不在此列）时
// 屏向固定为 UI_ROT_DESIGN，不影响界面显示。
// @return true = IMU 可用、屏向会跟随；false = 没找到 IMU
bool screenOrientBegin(void);

// 轮询姿态。每 loop 调用一次即可，内部按 100ms 节流。
// @return true = 本次刚翻转了屏幕，调用方必须整帧重画界面
//         （屏上还是旧朝向的像素，只改 rotation 不会跟着变）
bool screenOrientPoll(void);

#endif // SCREEN_ORIENT_H
