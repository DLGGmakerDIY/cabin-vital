#pragma once

// FDRS 量类型与节点编号。完整约定见 protocol/uart_gateway.md §4。
//
// 标准类型取自 FDRS 库 fdrs_datatypes.h:127-164；50/51 是本项目的自定义类型，
// 首次出现在 node-vital/stickC+/include/fdrs_node_config.h，勿改数值。
#define FDRS_T_TEMP         1    // 温度 ℃
#define FDRS_T_HUMIDITY     3    // 相对湿度 %
#define FDRS_T_CO2          11   // 二氧化碳 ppm
#define FDRS_T_HEART_RATE   50   // 自定义：心率 bpm
#define FDRS_T_SPO2         51   // 自定义：脉搏血氧 %
#define FDRS_T_NODE_ALIVE   52   // 自定义：stickC 在线心跳（data = 电池电量 %），3s 一帧

// 数据来源节点编号（= Node 固件里的 READING_ID）
#define FDRS_ID_STICKC      1    // 无线体征
#define FDRS_ID_CORE2       2    // 舱内环境（本项目新分配，代码尚未启用）

// SystemPacket 命令字（fdrs_datatypes.h:33 cmd_t / :41 ping_t）
#define FDRS_CMD_PING       1
#define FDRS_PING_REPLY     1
#define FDRS_CMD_TIME       4

// type -> 显示名 + 单位。未知类型时 *name / *unit 置 NULL。
void fdrs_describe_type(int type, const char **name, const char **unit);
