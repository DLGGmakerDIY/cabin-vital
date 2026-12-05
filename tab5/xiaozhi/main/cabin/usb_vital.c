// Tab5 USB-A Host：收 PICO 的 CDC 体征行，解析后写入 vital_model。
// 行格式见 protocol/usb_vital.md。PICO 的 usb.connected() 只看 DTR，打不开功能描述符时改发裸请求。
#include "usb_vital.h"

#include <stdio.h>
#include <string.h>

#include "esp_err.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

#include "usb/cdc_acm_host.h"
#include "usb/usb_host.h"
#include "vital_model.h"

static const char *TAG = "usb_vital";

#define PICO_VID 0x1F00
#define PICO_PID 0x2012
#define USB_LINE_MAX 128

static SemaphoreHandle_t s_disconnected;

static void on_line(const char *line)
{
    int hr = 0;
    int spo2 = 0;
    int ok = 0;
    int finger = 0;
    int hr_ok = 0;
    int spo2_ok = 0;

    // 六段格式：HR_OK / SPO2_OK 分别表示「心率收敛」「血氧收敛」，互不等待。
    // 心率通常比血氧早 1~2 秒出来，这时 HR 有数、SPO2 填 0，界面该先显示心率。
    // （主线 4fac79d 修复，2026-11-18；sscanf 对四段旧行会返回 4（匹配到 FINGER 后停），
    // 所以下面按返回值分流。）
    const int got = sscanf(line, "PICO,HR=%d,SPO2=%d,OK=%d,FINGER=%d,HR_OK=%d,SPO2_OK=%d",
                           &hr, &spo2, &ok, &finger, &hr_ok, &spo2_ok);
    if (got == 6) {
        ESP_LOGI(TAG, "体征 HR=%d(%d) SPO2=%d(%d) OK=%d FINGER=%d",
                 hr, hr_ok, spo2, spo2_ok, ok, finger);
        vital_model_set_pico_sample(hr, spo2, hr_ok != 0, spo2_ok != 0, finger);
        return;
    }

    // 四段格式：只有一个 OK 位，两个字段只能共用同一套有效性（老行为）。
    if (got == 4) {
        ESP_LOGI(TAG, "体征 HR=%d SPO2=%d OK=%d FINGER=%d", hr, spo2, ok, finger);
        vital_model_set_pico_sample(hr, spo2, ok != 0, ok != 0, finger);
        return;
    }
    // 三段格式：连 finger 都没有，只能拿 OK 当佩戴标志。
    if (got == 3) {
        ESP_LOGI(TAG, "体征 HR=%d SPO2=%d OK=%d（旧格式，无 FINGER）", hr, spo2, ok);
        vital_model_set_pico_sample(hr, spo2, ok != 0, ok != 0, ok != 0 ? 1 : 0);
        return;
    }

    int hr_v = 0;
    int spo2_v = 0;
    int hr_valid = 0;
    int spo2_valid = 0;
    int n = 0;
    int beat = 0;
    unsigned long ir = 0;
    if (sscanf(line,
               "VITAL,HR=%d,SPO2=%d,HR_VALID=%d,SPO2_VALID=%d,IR=%lu,N=%d,FINGER=%d,BEAT=%d",
               &hr_v, &spo2_v, &hr_valid, &spo2_valid, &ir, &n, &finger, &beat) == 8) {
        ESP_LOGI(TAG, "VITAL HR=%d(%d) SPO2=%d(%d) FINGER=%d",
                 hr_v, hr_valid, spo2_v, spo2_valid, finger);
        vital_model_set_pico_sample(hr_v, spo2_v, hr_valid != 0, spo2_valid != 0, finger);
        return;
    }

    if (strncmp(line, "LED,", 4) == 0) {
        return;
    }
    // 波形固件（pico/test/realtime_alldata）的说明行，协议里写着接收端忽略。
    if (line[0] == '#') {
        return;
    }
    // 正式固件插上时先打一行横幅，不是体征，也不算异常。
    if (strncmp(line, "PICO vital monitor started", 26) == 0) {
        return;
    }
    // PICO 的传感器故障行（ERR,I2C no ACK / ERR,config failed ...）。
    // 它不是体征帧，但也不是「解析失败」——协议层完全看得懂，不该算进异常行。
    if (strncmp(line, "ERR,", 4) == 0) {
        static int64_t s_last_err_log_us;
        const int64_t now = esp_timer_get_time();
        if (s_last_err_log_us == 0 || now - s_last_err_log_us > 5000000) {
            s_last_err_log_us = now;
            ESP_LOGW(TAG, "PICO 自报故障：%.64s", line);
        }
        return;
    }

    vital_model_note_pico_bad_line();
    // 这里原来是 ESP_LOGD，默认级别下一条都看不见。界面上只显示「离线」，
    // 收不到数时完全看不出 PICO 到底在发什么。改成限流的 WARN：3 秒最多一条。
    static int64_t s_last_bad_log_us;
    const int64_t now = esp_timer_get_time();
    if (s_last_bad_log_us == 0 || now - s_last_bad_log_us > 3000000) {
        s_last_bad_log_us = now;
        ESP_LOGW(TAG, "未识别行（已累计一条）：%.64s", line);
    }
}

static bool handle_rx(const uint8_t *data, size_t data_len, void *arg)
{
    (void)arg;
    static char s_line[USB_LINE_MAX];
    static size_t s_line_n;
    static bool s_drop;

    for (size_t i = 0; i < data_len; i++) {
        const char c = (char)data[i];
        if (c == '\r') {
            continue;
        }
        if (s_drop) {
            if (c == '\n') {
                s_drop = false;
            }
            continue;
        }
        if (c == '\n') {
            s_line[s_line_n] = '\0';
            if (s_line_n > 0) {
                on_line(s_line);
            }
            s_line_n = 0;
            continue;
        }
        if (s_line_n >= sizeof(s_line) - 1) {
            vital_model_note_pico_overflow();
            s_line_n = 0;
            s_drop = true;
            continue;
        }
        s_line[s_line_n++] = c;
    }
    return true;
}

static void handle_event(const cdc_acm_host_dev_event_data_t *event, void *user_ctx)
{
    (void)user_ctx;
    switch (event->type) {
    case CDC_ACM_HOST_ERROR:
        ESP_LOGE(TAG, "CDC 错误 %d", event->data.error);
        break;
    case CDC_ACM_HOST_DEVICE_DISCONNECTED:
        ESP_LOGW(TAG, "PICO 已拔出");
        ESP_ERROR_CHECK(cdc_acm_host_close(event->data.cdc_hdl));
        vital_model_set_pico_link(false);
        xSemaphoreGive(s_disconnected);
        break;
    case CDC_ACM_HOST_SERIAL_STATE:
        ESP_LOGI(TAG, "串口状态 0x%04X", event->data.serial_state.val);
        break;
    default:
        break;
    }
}

static void on_new_usb_dev(usb_device_handle_t usb_dev)
{
    const usb_device_desc_t *desc = NULL;
    if (usb_host_get_device_descriptor(usb_dev, &desc) == ESP_OK && desc != NULL) {
        ESP_LOGI(TAG, "USB 已枚举 VID=0x%04X PID=0x%04X class=0x%02X",
                 desc->idVendor, desc->idProduct, desc->bDeviceClass);
    } else {
        ESP_LOGI(TAG, "USB 已枚举（读描述符失败）");
    }
}

static void assert_dtr_rts(cdc_acm_dev_hdl_t cdc)
{
    const cdc_acm_line_coding_t lc = {
        .dwDTERate = 115200,
        .bCharFormat = 0,
        .bParityType = 0,
        .bDataBits = 8,
    };
    esp_err_t err = cdc_acm_host_line_coding_set(cdc, &lc);
    if (err != ESP_OK) {
        uint8_t raw[7];
        memcpy(raw, &lc, sizeof(raw));
        err = cdc_acm_host_send_custom_request(cdc, 0x21, USB_CDC_REQ_SET_LINE_CODING,
                                               0, 0, sizeof(raw), raw);
        ESP_LOGW(TAG, "SET_LINE_CODING: %s", esp_err_to_name(err));
    }

    err = cdc_acm_host_set_control_line_state(cdc, true, true);
    if (err != ESP_OK) {
        ESP_LOGW(TAG, "DTR/RTS API 失败: %s，改发自定义请求", esp_err_to_name(err));
        err = cdc_acm_host_send_custom_request(cdc, 0x21, USB_CDC_REQ_SET_CONTROL_LINE_STATE,
                                               0x0003, 0, 0, NULL);
        if (err != ESP_OK) {
            ESP_LOGW(TAG, "自定义 DTR/RTS 失败: %s（PICO 会一直不发数据）", esp_err_to_name(err));
        } else {
            ESP_LOGI(TAG, "已用自定义请求拉高 DTR/RTS");
        }
    } else {
        ESP_LOGI(TAG, "已拉高 DTR/RTS");
    }
    vTaskDelay(pdMS_TO_TICKS(100));
}

static esp_err_t try_open(cdc_acm_dev_hdl_t *out, const cdc_acm_host_device_config_t *cfg,
                          uint16_t vid, uint16_t pid)
{
    ESP_LOGI(TAG, "尝试打开 CDC VID=0x%04X PID=0x%04X", vid, pid);
    return cdc_acm_host_open(vid, pid, 0, cfg, out);
}

static void usb_lib_task(void *arg)
{
    (void)arg;
    while (true) {
        uint32_t event_flags;
        usb_host_lib_handle_events(portMAX_DELAY, &event_flags);
        if (event_flags & USB_HOST_LIB_EVENT_FLAGS_NO_CLIENTS) {
            usb_host_device_free_all();
        }
    }
}

static void cdc_host_task(void *arg)
{
    (void)arg;

    // USB5V_EN 已由小智板级拉高。这里只装 Host 协议栈，不再碰 PI4IO。
    ESP_LOGI(TAG, "启动 USB-A Host（5V 已由小智打开）");
    const usb_host_config_t host_config = {
        .skip_phy_setup = false,
        .intr_flags = ESP_INTR_FLAG_LOWMED,
    };
    ESP_ERROR_CHECK(usb_host_install(&host_config));
    if (xTaskCreate(usb_lib_task, "usb_lib", 4096, NULL, 10, NULL) != pdTRUE) {
        ESP_LOGE(TAG, "USB Host 库任务创建失败");
        return;
    }

    const cdc_acm_host_driver_config_t drv_cfg = {
        .driver_task_stack_size = 4096,
        .driver_task_priority = 10,
        .xCoreID = 0,
        .new_dev_cb = on_new_usb_dev,
    };
    ESP_ERROR_CHECK(cdc_acm_host_install(&drv_cfg));
    ESP_LOGI(TAG, "等待 PICO 插入侧面 USB-A");

    const cdc_acm_host_device_config_t dev_config = {
        .connection_timeout_ms = 5000,
        .out_buffer_size = 512,
        .in_buffer_size = 512,
        .user_arg = NULL,
        .event_cb = handle_event,
        .data_cb = handle_rx,
    };

    while (true) {
        cdc_acm_dev_hdl_t cdc = NULL;
        esp_err_t err = try_open(&cdc, &dev_config, PICO_VID, PICO_PID);
        if (err != ESP_OK) {
            err = try_open(&cdc, &dev_config, CDC_HOST_ANY_VID, CDC_HOST_ANY_PID);
        }
        if (err != ESP_OK) {
            ESP_LOGW(TAG, "未发现 CDC 设备，1 秒后重试");
            vital_model_set_pico_link(false);
            vTaskDelay(pdMS_TO_TICKS(1000));
            continue;
        }

        ESP_LOGI(TAG, "已打开 CDC，开始接收 PICO 数据");
        cdc_acm_host_desc_print(cdc);
        assert_dtr_rts(cdc);
        vital_model_set_pico_link(true);

        xSemaphoreTake(s_disconnected, portMAX_DELAY);
        ESP_LOGI(TAG, "等待重新插入 PICO");
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

void usb_vital_start(void)
{
    s_disconnected = xSemaphoreCreateBinary();
    xTaskCreate(cdc_host_task, "cdc_host", 8192, NULL, 5, NULL);
}
