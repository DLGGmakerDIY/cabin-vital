#pragma once

#include <stdbool.h>
#include <stddef.h>

// Grove UART 的取行能力：只负责"字节流 -> 完整行"，不懂 FDRS 协议。
// 引脚与波特率见 config.h。

void uart_line_init(void);

// 取回一条完整行（已去掉 \r\n），写入 out。
// 返回 false = 当前没有完整行可取（缓冲区空了）。
// 空行会被直接跳过，不计入返回。
bool uart_line_poll(char *out, size_t out_size);

// 因超过 GROVE_LINE_MAX 被整行丢弃的行数（正常应恒为 0）
unsigned uart_line_overflow_count(void);

// 驱动 RX 环形缓冲里还没读走的字节数。持续涨说明主循环跟不上，要查。
size_t uart_line_buffered_len(void);
