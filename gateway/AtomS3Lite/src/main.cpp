//  FARM DATA RELAY SYSTEM
//
//  GATEWAY 2.000 —— M5Stack AtomS3 Lite (ESP32-S3)
//  ESP-NOW 收到 Node 的数据，经 Grove UART 转发给 Tab5，并在 USB 串口打印一份
//
//  与 firmware/gateway/nodemcu/src/main.cpp 功能对齐（同一份 FDRS 2.0.1 库），
//  差异全部来自「ESP8266 换 ESP32-S3」：
//
//    1. UART_IF 由 Serial 变 Serial1（库 fdrs_gateway_serial.h 的 #if defined(ESP32) 分支）
//       → USB 调试口和喂 Tab5 的数据口**不再抢同一个串口**，这是换板的核心收益
//       （protocol/uart_gateway.md §6 坑 #1 就是 NodeMCU 这一条）
//    2. 数据口引脚改 RXD2=2 / TXD2=1，见 include/fdrs_gateway_config.h
//    3. 板载灯是 GPIO35 上的单颗 WS2812，要用 neopixelWrite() 驱动，
//       不是 NodeMCU 那种 digitalWrite() 的普通 GPIO
//    4. 下行动（Tab5 → 网关）：FDRS 库的 loopFDRS() 已经调用 handleSerial()，
//       收到什么就按 handleCommands()/SERIAL_ACT 处理，**这里不需要另写代码**
//
//  参考实现：D:\DLGG\ref\oximeter\gateway（同板同平台，已编译通过）

#include <Arduino.h>
#include "fdrs_gateway_config.h"
#include <fdrs_gateway.h>

// ---------------------------------------------------------------------------
// 板载指示灯：AtomS3 Lite = GPIO35 单颗 WS2812C-2020
//   neopixelWrite() 由 Arduino 核心提供（核心 2.0.16 已有），不需要额外库
//   （参考工程用 M5Unified 的 M5.Led.setColor()，那是为了同时用它的按键 API；
//     我们只要闪灯，用核心自带函数就不用拖进 M5GFX 这一大坨）
// ---------------------------------------------------------------------------
#define LED_PIN       35
#define LED_FLASH_MS  80                  // 收到数据后绿灯亮多久

#define LED_IDLE_R   0                    // 待机色：蓝色低亮 = 网关已启动/在线
#define LED_IDLE_G   0
#define LED_IDLE_B   16

#define LED_RX_R     0                    // 收数据色：绿色
#define LED_RX_G     24
#define LED_RX_B     0

static uint32_t ledOffAt = 0;             // 非 0 表示绿灯还亮着，到点熄灭

static inline void ledSet(uint8_t r, uint8_t g, uint8_t b) {
    neopixelWrite(LED_PIN, r, g, b);
}

#define HEARTBEAT_INTERVAL_MS 2000        // 心跳周期，与 nodemcu 一致（协议 §5.1）

void setup() {
    Serial.begin(115200);                 // USB CDC 调试口（库的 beginFDRS() 里还会再调一次，无害）
    delay(200);                           // 等 USB 主机把 CDC 枚举完，否则开头几行日志会丢

    beginFDRS();                          // 内含 UART_IF.begin(115200, 8N1, RXD2, TXD2)

    // 库里 esp_wifi_set_mac() 的返回值没有检查，这里用 WiFi.macAddress() 旁证：
    // 若不是 AA:BB:CC:DD:EE:01，节点发往该假地址的每一包都会 ACK 失败，永远收不到。
    DBG("本机 STA MAC = " + WiFi.macAddress() +
        "  （应为 AA:BB:CC:DD:EE:01）");

    ledSet(LED_IDLE_R, LED_IDLE_G, LED_IDLE_B);

    DBG("========== AtomS3 Lite 网关 ==========");
    DBG("ESP-NOW 收 Node 数据 → Grove UART 转发给 Tab5");
    DBG("数据口: RXD2=GPIO2 / TXD2=GPIO1, 115200 8N1");
    DBG("下行: 库内 handleSerial() 已启用，Tab5 可直接发命令");
}

void loop() {
    // loopFDRS() 处理完会把 newData 清掉，所以先存一份再调用
    static uint8_t     saved_newData = event_clear;
    static uint8_t     saved_ln      = 0;
    static DataReading saved_data[256];

    if (newData != event_clear) {
        saved_newData = newData;
        saved_ln = ln;
        for (int i = 0; i < ln && i < 256; i++) {
            saved_data[i] = theData[i];
        }
    }

    loopFDRS();

    if (saved_newData != event_clear && saved_ln > 0) {
        // 绿灯闪一下，表示这一轮收到了数据
        ledSet(LED_RX_R, LED_RX_G, LED_RX_B);
        ledOffAt = millis() + LED_FLASH_MS;

        // 打印数据来源接口
        String src;
        switch (saved_newData) {
            case event_espnowg:  src = "espnowg";  break;
            case event_espnow1:  src = "espnow1";  break;
            case event_espnow2:  src = "espnow2";  break;
            case event_serial:   src = "serial";   break;
            case event_mqtt:     src = "mqtt";     break;
            case event_lorag:    src = "lorag";    break;
            case event_lora1:    src = "lora1";    break;
            case event_lora2:    src = "lora2";    break;
            case event_internal: src = "internal"; break;
            default:             src = "unknown";  break;
        }
        DBG("\n==== 收到数据 (" + src + ") 共 " + String(saved_ln) + " 条 ====");

        // 打印接收到的每一条数据
        for (int i = 0; i < saved_ln; i++) {
            DBG("  id: " + String(saved_data[i].id) +
                " | type: " + String(saved_data[i].t) +
                " | data: " + String(saved_data[i].d));
        }
        DBG("============================================");

        saved_newData = event_clear;
        saved_ln = 0;
    }

    // 闪灯到点熄灭，回到「蓝 = 在线」
    if (ledOffAt != 0 && (int32_t)(millis() - ledOffAt) >= 0) {
        ledOffAt = 0;
        ledSet(LED_IDLE_R, LED_IDLE_G, LED_IDLE_B);
    }

    // 心跳：每 2 秒向 UART 发一个 SystemPacket，让 Tab5 判定网关在线
    // 帧格式 [{"cmd":1,"param":1}]，见 protocol/uart_gateway.md §5.1
    static unsigned long lastHeartbeat = 0;
    if (millis() - lastHeartbeat >= HEARTBEAT_INTERVAL_MS) {
        lastHeartbeat = millis();
        DynamicJsonDocument hb(128);
        hb[0]["cmd"] = cmd_ping;
        hb[0]["param"] = ping_reply;
        serializeJson(hb, UART_IF);
        UART_IF.println();
        DBG("[HB] gateway heartbeat sent");
    }

    delay(1);   // 让出 CPU，别把 loopTask 跑满
}
