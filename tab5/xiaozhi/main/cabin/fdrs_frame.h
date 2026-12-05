#pragma once

#include <stdbool.h>
#include <stdint.h>

// 一行 UART 文本 -> FDRS 帧语义。不碰 UART、不碰日志，只做解析。
// 帧格式见 protocol/uart_gateway.md §2/§3/§5。

typedef enum {
    // 不是 JSON 帧：空行，或网关 FDRS_DEBUG 打的调试日志（必须跳过，见 protocol §6-2）
    FDRS_FRAME_NONE = 0,
    // 以 '[' 开头但解析失败：半行 / 被截断
    FDRS_FRAME_BAD_JSON,
    // 数据读数（数组里可能有多条）
    FDRS_FRAME_READING,
    // 网关心跳：cmd_ping + ping_reply
    FDRS_FRAME_HEARTBEAT,
    // 时间同步帧 cmd_time（本期忽略，但要能识别）
    FDRS_FRAME_TIME,
    // 是合法 JSON 数组，但内容不认识
    FDRS_FRAME_UNKNOWN,
} fdrs_frame_kind_t;

typedef struct {
    int    id;     // 数据来源节点编号；缺字段时为 -1
    int    type;   // 量类型
    double value;  // 数值（浮点，别按整数读）
} fdrs_reading_t;

// 每解析出一条读数回调一次。user 原样透传。
typedef void (*fdrs_reading_cb_t)(const fdrs_reading_t *r, void *user);

// 解析一行（不含行尾 \r\n）。READING 时对数组里**每条**读数调用 cb。
fdrs_frame_kind_t fdrs_frame_parse(const char *line, fdrs_reading_cb_t cb, void *user);
