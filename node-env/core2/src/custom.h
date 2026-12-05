/**
 * GUI Guider 自定义钩子（generated/ 里的 .c 会 #include "custom.h"）
 *
 * 实现文件是 src 根目录的 custom.cpp（不是 Guider 模板里的 custom/custom.c）：
 *   - 放在 src 根目录：不在 Guider 的导出范围内，重新导出界面时不会被覆盖；
 *     platformio.ini 里用 build_src_filter 把 custom/ 排除了，
 *     免得两份 custom_init 撞在一起（链接期 duplicate symbol）。
 *   - 用 .cpp：电池（M5.Power）/ RTC（M5.Rtc）这些板级接口是 C++ 的，
 *     .c 按 C 编译用不了；下面这些声明都在 extern "C" 里，调用方不受影响。
 *
 * ⚠️ 加了新的中文文案 → 必须补 tools/font_charset.txt 并跑 tools/gen_guider_fonts.py，
 *    否则那两个字会渲染成空白。原因见 custom.cpp 文件头 / tools/README.md。
 */
#ifndef CUSTOM_H
#define CUSTOM_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#include "lvgl.h"
#include "generated/gui_guider.h"

/* 界面建好之后调一次（main.cpp 的 ui_ready() 里）。
   实机：初始化 Unit CO2（PORT.A）+ 用编译时间给板载 RTC 校时 + 刷一次电池/充电标志/时间；
   仿真：把副标题/底栏换成"仿真"字样，装演示数据。 */
void custom_init(lv_ui *ui);

/* 每个 loop 调一次（main.cpp 的 loop() 里），内部自己按毫秒节流：
   实机：200ms 问一次传感器有没有新帧，1s 刷一次电池/充电标志/时间；
   仿真：每几秒换一组演示数据 + 每 5s 跟一次主机时钟。 */
void custom_tick(uint32_t now_ms);

/* 实体按键 A/B/C 的收尾动作：0 = A，1 = B，2 = C。
   实机：A 打印诊断 / B 重启周期测量 / C 等到下一帧真值后刷新界面并上报；
   仿真：A 上一组演示数据 / B 下一组 / C 在当前演示数据上步进并清进度条。 */
void custom_button_pressed(int idx);

/* 实机：SCD40 是否已启动周期测量。仿真恒为 false。 */
bool custom_sensor_online(void);

#ifdef __cplusplus
}
#endif

#endif /* CUSTOM_H */
