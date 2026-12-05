#pragma once

// Grove Port A（HY2.0-4P）复用为 UART 接 FDRS 网关。
//
// Port A 出厂默认是 I2C（黄=G53 SDA、白=G54 SCL），P4 可复用为 UART：
//   G53 = TX（Tab5 发出）
//   G54 = RX（Tab5 接收）
// 见 docs/05-硬件方案.md 与 docs/06-系统架构.md。
// 改成 UART 后不要在同一个 Grove 口上再挂 I2C 设备。
#define GROVE_UART_PORT     UART_NUM_1
#define GROVE_UART_TX_GPIO  53
#define GROVE_UART_RX_GPIO  54
#define GROVE_UART_BAUD     115200

// 踩过一次的坑，编译期拦住别再回去：
// esp_hosted 的「C6 复位脚」默认值就是 54（见 esp_hosted Kconfig：
// ESP_HOSTED_SDIO_GPIO_RESET_SLAVE default 54 if IDF_TARGET_ESP32P4）。
// 一旦落回 54，hosted 会把 G54 配成推挽输出并去复位 C6，
// Grove Port A 的 RX 完全收不到字节 —— 现象是「网关上线」永远不出现、
// 每 5 s 的统计行一直是「行=0 读数帧=0 网关=离线」，而且不报任何错。
// 正确做法：CONFIG_ESP32P4_TAB5_C6_BOARD=y，复位脚走 GPIO15（和 cabin_vital 一致）。
#include "sdkconfig.h"
#if defined(CONFIG_ESP_HOSTED_GPIO_SLAVE_RESET_SLAVE) && \
    (CONFIG_ESP_HOSTED_GPIO_SLAVE_RESET_SLAVE == GROVE_UART_RX_GPIO)
#error "C6 复位脚与 Grove UART RX 撞了同一个 GPIO：请在 menuconfig 里打开 CONFIG_ESP32P4_TAB5_C6_BOARD（复位脚 GPIO15）"
#endif

// 行缓冲：FDRS 一帧是一条 JSON 数组，实测几十字节；512 足够，超了整行丢弃并计数。
// 不叫 LINE_MAX：newlib 的 limits.h 已经定义了同名宏，-Werror 下会直接编不过。
#define GROVE_LINE_MAX      512
// 驱动 RX 环形缓冲。主循环 20 ms 一轮，115200 下最坏约 230 B/轮，2048 有充足余量。
#define RX_RING_BUF         2048

// 网关每 2 s 发一次心跳（firmware/gateway/nodemcu/src/main.cpp: HEARTBEAT_INTERVAL_MS）。
// 超 5 s 没心跳判定"网关离线"，给 2.5 倍余量。
#define HEARTBEAT_TIMEOUT_MS 5000
// 统计行打印周期
#define STATS_INTERVAL_MS    5000
// 一轮主循环最多处理多少条完整行，防止数据洪水把主循环按住不放
#define LINES_PER_LOOP       64
