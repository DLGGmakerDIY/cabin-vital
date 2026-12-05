// Grove Port A 收 FDRS 网关上行（心跳 + 读数），把 StickC+ 和 Core2 写入 vital_model。
// 帧格式见 protocol/uart_gateway.md。Core2 的二氧化碳、温度、湿度画在总览环境卡片上。
#include "grove_recv.h"

#include <inttypes.h>
#include <stdio.h>

#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "grove_config.h"
#include "fdrs_frame.h"
#include "fdrs_types.h"
#include "uart_line.h"
#include "vital_model.h"

static const char *TAG = "grove_recv";

static int64_t s_last_heartbeat_us;
static bool s_online;

static int round_to_int(double v)
{
    if (v >= 0) {
        return (int)(v + 0.5);
    }
    return (int)(v - 0.5);
}

// 26.5 ℃ 存成 265，界面再拆成一位小数。
static int round_to_deci(double v)
{
    if (v >= 0) {
        return (int)(v * 10.0 + 0.5);
    }
    return (int)(v * 10.0 - 0.5);
}

static void on_reading(const fdrs_reading_t *r, void *user)
{
    (void)user;
    const char *name = NULL;
    const char *unit = NULL;
    fdrs_describe_type(r->type, &name, &unit);
    if (name == NULL) {
        name = "未知";
        unit = "";
    }

    if (r->id == FDRS_ID_STICKC && r->type == FDRS_T_NODE_ALIVE) {
        ESP_LOGI(TAG, "读数 来源=stickC+ 在线心跳 电量=%d%%", round_to_int(r->value));
        vital_model_note_stick_alive();
        return;
    }
    if (r->id == FDRS_ID_STICKC && r->type == FDRS_T_HEART_RATE) {
        ESP_LOGI(TAG, "读数 来源=stickC+ 心率=%d %s", round_to_int(r->value), unit);
        vital_model_set_stick_hr(round_to_int(r->value));
        return;
    }
    if (r->id == FDRS_ID_STICKC && r->type == FDRS_T_SPO2) {
        ESP_LOGI(TAG, "读数 来源=stickC+ 血氧=%d %s", round_to_int(r->value), unit);
        vital_model_set_stick_spo2(round_to_int(r->value));
        return;
    }
    if (r->id == FDRS_ID_CORE2) {
        vital_model_note_core2();
        if (r->type == FDRS_T_CO2) {
            vital_model_set_core2_co2(round_to_int(r->value));
            ESP_LOGI(TAG, "读数 来源=Core2 %s=%.0f %s", name, r->value, unit);
        } else if (r->type == FDRS_T_TEMP) {
            vital_model_set_core2_temp_x10(round_to_deci(r->value));
            ESP_LOGI(TAG, "读数 来源=Core2 %s=%.1f %s", name, r->value, unit);
        } else if (r->type == FDRS_T_HUMIDITY) {
            vital_model_set_core2_hum(round_to_int(r->value));
            ESP_LOGI(TAG, "读数 来源=Core2 %s=%.0f %s", name, r->value, unit);
        } else {
            ESP_LOGI(TAG, "读数 来源=Core2 %s=%.3f %s（总览不显示这一项）", name, r->value, unit);
        }
        return;
    }

    ESP_LOGW(TAG, "读数 未使用 id=%d type=%d 值=%.3f", r->id, r->type, r->value);
}

static void on_heartbeat(void)
{
    s_last_heartbeat_us = esp_timer_get_time();
    if (!s_online) {
        s_online = true;
        vital_model_set_gateway(true);
        ESP_LOGI(TAG, "网关上线（收到心跳）");
    }
}

static void check_heartbeat_timeout(void)
{
    if (!s_online) {
        return;
    }
    const int64_t since_ms = (esp_timer_get_time() - s_last_heartbeat_us) / 1000;
    if (since_ms > HEARTBEAT_TIMEOUT_MS) {
        s_online = false;
        vital_model_set_gateway(false);
        ESP_LOGW(TAG, "网关离线：已 %" PRId64 " ms 没有心跳", since_ms);
    }
}

static void grove_task(void *arg)
{
    (void)arg;
    // 小智板级初始化已经把 PI4IO 的 EXT5V_EN（P2）拉高，这里再走 BSP 会把扩展器初始化第二遍。
    ESP_LOGI(TAG, "Grove 5V 沿用小智板级已打开的 EXT5V_EN");
    vTaskDelay(pdMS_TO_TICKS(100));

    ESP_LOGI(TAG, "Grove Port A 收 FDRS，%d 8N1，G%d=TX G%d=RX",
             GROVE_UART_BAUD, GROVE_UART_TX_GPIO, GROVE_UART_RX_GPIO);
    uart_line_init();

    static char s_buf[GROVE_LINE_MAX];
    int64_t last_stats_us = esp_timer_get_time();
    unsigned lines = 0;
    unsigned readings = 0;

    while (true) {
        for (int budget = LINES_PER_LOOP; budget > 0; budget--) {
            if (!uart_line_poll(s_buf, sizeof(s_buf))) {
                break;
            }
            lines++;
            switch (fdrs_frame_parse(s_buf, on_reading, NULL)) {
            case FDRS_FRAME_READING:
                readings++;
                break;
            case FDRS_FRAME_HEARTBEAT:
                on_heartbeat();
                break;
            case FDRS_FRAME_TIME:
                break;
            case FDRS_FRAME_BAD_JSON:
                ESP_LOGW(TAG, "JSON 解析失败: %s", s_buf);
                break;
            case FDRS_FRAME_UNKNOWN:
                ESP_LOGW(TAG, "未识别的 JSON 帧: %s", s_buf);
                break;
            case FDRS_FRAME_NONE:
            default:
                break;
            }
        }

        check_heartbeat_timeout();

        const int64_t now_us = esp_timer_get_time();
        if (now_us - last_stats_us >= (int64_t)STATS_INTERVAL_MS * 1000) {
            last_stats_us = now_us;
            ESP_LOGI(TAG, "统计 | 行=%u 读数帧=%u 网关=%s",
                     lines, readings, s_online ? "在线" : "离线");
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

void grove_recv_start(void)
{
    xTaskCreate(grove_task, "grove_recv", 4096, NULL, 4, NULL);
}
