//  FARM DATA RELAY SYSTEM
//
//  Sensor Configuration —— Core2 舱内环境节点
//
//  身份：READING_ID = 2。协议约定 1 = stickC+（无线体征），2 = Core2（舱内环境），
//  见 protocol/uart_gateway.md §4.2 与 firmware/tab5/examples/espnow_recv/main/fdrs_types.h。

#include <fdrs_globals.h>

#define READING_ID    2    // 数据来源编号：网关原样透传，Tab5 靠它区分是哪块板发的
#define GTWY_MAC      0x01 // 最近的网关地址（= gateway/nodemcu 的 UNIT_MAC，见其 fdrs_gateway_config.h）

#define USE_ESPNOW
//#define USE_LORA
// #define DEEP_SLEEP  // 环境节点要持续测量 + 本地显示，不开深睡
//#define POWER_CTRL    14

// ---------------------------------------------------------------------------
// 上报的量类型
//
// 全部用 FDRS 标准类型（定义在库的 src/fdrs_datatypes.h:127-164），
// 不像 stickC+ 的心率/血氧那样需要自定义 50/51 —— 那些类型只在体征侧用。
//   CO2_T      = 11  ppm
//   TEMP_T     = 1   ℃
//   HUMIDITY_T = 3   %RH
// 宏由 <fdrs_node.h> → <fdrs_datatypes.h> 拉到，这里不重复定义，避免两处不一致。
// ---------------------------------------------------------------------------

#define FDRS_DEBUG     // 打开 USB 串口调试输出
//#define DBG_LEVEL 0

// I2C：Core2 的 Grove Port A 是 **G32/G33**（外部总线），Unit CO2 挂这里。
//
// ⚠️ 千万别写成 21/22 —— 那是 Core2 的内部总线（AXP192 0x34 / 触摸 0x38 /
//    RTC 0x51 / IMU 0x68 都在上面），Unit CO2 不在那条线上。
//
// 实测（M5Unified@0.1.6 的 M5Unified.cpp `_setup_i2c()`）：
//   内部 I2C = **I2C_NUM_1** + GPIO21/22，外部 Port A = **I2C_NUM_0** + GPIO32/33。
//   Arduino 的 `Wire` 就是 I2C_NUM_0，所以 main.cpp 里用全局 Wire 走 G32/G33 是对的，
//   不会和 M5 内部的 AXP/触摸/IMU 抢总线。**不要改用 Wire1**（那是 NUM_1，会撞内部总线）；
//   也不要再调 `M5.Ex_I2C.begin()`（同一个 NUM_0 会被重复安装驱动）。
#define I2C_SDA 32
#define I2C_SCL 33

// OLED：本节点用 Core2 自带 LCD，不挂外置 SSD1306
// #define USE_OLED
#define OLED_HEADER "FDRS"
#define OLED_PAGE_SECS 30
#define OLED_RST -1
