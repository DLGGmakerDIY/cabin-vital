// Tab5 连 WiFi。P4 芯片本身没有射频，WiFi 在板上那颗 ESP32-C6 里，
// P4 经 ESP-Hosted（SDIO slot1）调 esp_wifi_*，所以工程里要有
// espressif/esp_wifi_remote + espressif/esp_hosted 两个组件。
// 只做 STA：SSID/密码在 `idf.py menuconfig` → cabin-vital 里填，落在 sdkconfig（不入库）。
#pragma once

#include <stdbool.h>

// 起一个后台任务去连，不阻塞调用方（界面先亮，WiFi 后连）。
// SSID 没配置就直接返回，什么都不做 —— 顶栏图标保持灰色。
void cv_wifi_start(void);

// 已连上且拿到 IP。ui_bind.c 用它决定顶栏图标灰/绿、设置页那行文案。
bool cv_wifi_connected(void);

// 已同步到网络时间（SNTP）。设置页「NTP 时间同步」那行用它。
bool cv_wifi_time_synced(void);

// 当前 SSID / IP，没连上返回 "--"。
const char *cv_wifi_ssid(void);
const char *cv_wifi_ip(void);
