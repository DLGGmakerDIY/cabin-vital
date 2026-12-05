//  FARM DATA RELAY SYSTEM
//
//  GATEWAY 2.000 - 接收端测试
//  通过 ESP-NOW 收到什么数据，就在串口打印什么数据
//
//  Developed by Timm Bogner (timmbogner@gmail.com) in Urbana, Illinois, USA.
//

#include <Arduino.h>
#include <ArduinoJson.h>
#include "fdrs_gateway_config.h"
#include <fdrs_gateway.h>

#define weMosLED 16      //WEMOS开发板 D0 16
#define ESP8266LED 2      //ESP8266 D4 2

#define HEARTBEAT_INTERVAL_MS 2000

void setup() {
    // 初始化LED
    pinMode(ESP8266LED, OUTPUT);
    digitalWrite(ESP8266LED, HIGH);  // 初始状态LED关闭

    beginFDRS();
    DBG("========== 接收端测试 ==========");
    DBG("通过 ESP-NOW 收到数据后将在串口打印");
}

void loop() {
    // 在loopFDRS()处理之前保存数据（因为loopFDRS会清除newData）
    static uint8_t saved_newData = event_clear;
    static uint8_t saved_ln = 0;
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
        // 接收到数据，点亮LED
        digitalWrite(ESP8266LED, LOW);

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

        // 处理完数据，熄灭LED
        digitalWrite(ESP8266LED, HIGH);
    }

    // 心跳：每 2 秒向 UART 发送一个 SystemPacket，让上游知道网关在线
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
}