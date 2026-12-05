// 屏向自适配：用板上 BMI270 判断「哪条长边朝下」，只区分正放 / 倒放两种姿态。
#pragma once

#include "esp_err.h"
#include "lvgl.h"
#include "driver/i2c_master.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 按 IMU 姿态决定屏幕朝向，并起一个后台任务持续跟随
 *
 * 只看 X。界面上沿始终朝上、正对着人：
 * X > 0.8 g 用 90°（设计朝向），X < -0.8 g 用 270°（设备转 180° 后仍朝上）。
 * 同一侧只设置一次。|X| ≤ 0.8（平放、斜靠、短边朝下）不改。
 *
 * 调用时机：显示与触摸初始化完成之后（xiaozhi 在 m5stack_tab5.cc 构造函数里）。
 * IMU 打不开时屏向保持调用前的朝向，不影响界面显示。
 * 相关日志由 screen_orient.c 里 CV_ORIENT_DEBUG 控制，默认关闭。
 *
 * 与主线 cabin_vital 版的差异：xiaozhi 不带 esp-bsp，
 * LVGL 锁用 esp_lvgl_port；I2C 总线由板级私有创建，需从参数传入。
 *
 * @param disp    esp_lvgl_port 创建的显示对象（lv_display_get_default()）
 * @param i2c_bus 板级 I2C 主总线句柄（m5stack_tab5.cc 的 i2c_bus_）
 * @return ESP_OK 成功；其他为 IMU 初始化失败（屏向不跟随）
 */
esp_err_t screen_orient_init(lv_display_t *disp, i2c_master_bus_handle_t i2c_bus);

#ifdef __cplusplus
}
#endif
