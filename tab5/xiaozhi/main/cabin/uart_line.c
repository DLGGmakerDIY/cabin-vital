// Grove Port A 的 UART 取行（G53=TX / G54=RX，见 config.h）。
// 这里只做字节流到行的切分；协议解析在 fdrs_frame.c。
#include "uart_line.h"

#include <string.h>

#include "driver/uart.h"
#include "esp_err.h"
#include "esp_log.h"

#include "grove_config.h"

static const char *TAG = "grove_uart";

static char     s_line[GROVE_LINE_MAX];
static size_t   s_len;
static bool     s_dropping;   // 当前行已超长，丢弃到下一个换行
static unsigned s_overflow;

// 一次 poll 最多处理的字节数：115200 下最坏 ~11.5 KB/s，主循环 20 ms 一轮，
// 一轮最多来 230 B；给 512 足够，且能保证 poll 不会长时间占住主循环。
#define POLL_BYTE_BUDGET 512

void uart_line_init(void)
{
    const uart_config_t cfg = {
        .baud_rate = GROVE_UART_BAUD,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        // IDF >= 5.1 该字段叫 source_clk（老版本叫 clk_src）。IDF 5.4 两种都认。
        .source_clk = UART_SCLK_DEFAULT,
    };

    ESP_ERROR_CHECK(uart_driver_install(GROVE_UART_PORT, RX_RING_BUF, 0, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(GROVE_UART_PORT, &cfg));
    ESP_ERROR_CHECK(uart_set_pin(GROVE_UART_PORT,
                                 GROVE_UART_TX_GPIO, GROVE_UART_RX_GPIO,
                                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));

    ESP_LOGI(TAG, "Grove Port A 已切 UART：TX=G%d  RX=G%d  %d 8N1",
             GROVE_UART_TX_GPIO, GROVE_UART_RX_GPIO, GROVE_UART_BAUD);
}

bool uart_line_poll(char *out, size_t out_size)
{
    uint8_t c;

    for (int i = 0; i < POLL_BYTE_BUDGET; i++) {
        // 非阻塞读一个字节：这里一次只从驱动缓冲取走 1 B，
        // 所以中途 return 不会丢掉后面的数据（留在环形缓冲里，下次再取）。
        if (uart_read_bytes(GROVE_UART_PORT, &c, 1, 0) != 1) {
            return false;
        }

        if (c == '\r') {
            continue;   // 行尾可能是 \r\n，等 \n 收尾
        }

        if (c == '\n') {
            if (s_dropping) {
                s_dropping = false;
                s_len = 0;
                continue;
            }
            if (s_len == 0) {
                continue;   // 空行，跳过
            }
            s_line[s_len] = '\0';
            s_len = 0;

            if (out != NULL && out_size > 0) {
                strncpy(out, s_line, out_size - 1);
                out[out_size - 1] = '\0';
                return true;
            }
            continue;
        }

        if (s_dropping) {
            continue;
        }
        if (s_len >= GROVE_LINE_MAX - 1) {
            // 超长（多半是波特率不对或没接对线），整行丢弃，避免半行进入解析
            s_dropping = true;
            s_overflow++;
            s_len = 0;
            continue;
        }
        s_line[s_len++] = (char)c;
    }

    return false;
}

unsigned uart_line_overflow_count(void)
{
    return s_overflow;
}

size_t uart_line_buffered_len(void)
{
    size_t n = 0;
    if (uart_get_buffered_data_len(GROVE_UART_PORT, &n) != ESP_OK) {
        return 0;
    }
    return n;
}
