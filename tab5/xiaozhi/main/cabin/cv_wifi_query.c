// 小智自己管 WiFi 和 SNTP。这里只读现状，给设置页和顶栏图标用，不再 esp_wifi_init。
#include "wifi_sta.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

#include "esp_netif.h"
#include "esp_wifi.h"

static char s_ssid[33];
static char s_ip[16];

static bool sta_ip(esp_netif_ip_info_t *out)
{
    esp_netif_t *netif = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
    if (netif == NULL) {
        return false;
    }
    if (esp_netif_get_ip_info(netif, out) != ESP_OK) {
        return false;
    }
    return out->ip.addr != 0;
}

bool cv_wifi_connected(void)
{
    wifi_ap_record_t ap;
    esp_netif_ip_info_t ip;
    if (esp_wifi_sta_get_ap_info(&ap) != ESP_OK) {
        return false;
    }
    return sta_ip(&ip);
}

bool cv_wifi_time_synced(void)
{
    time_t now = time(NULL);
    struct tm tm;
    localtime_r(&now, &tm);
    return tm.tm_year >= (2025 - 1900);
}

const char *cv_wifi_ssid(void)
{
    wifi_ap_record_t ap;
    s_ssid[0] = '\0';
    if (esp_wifi_sta_get_ap_info(&ap) != ESP_OK) {
        return s_ssid;
    }
    memcpy(s_ssid, ap.ssid, sizeof(s_ssid) - 1);
    s_ssid[sizeof(s_ssid) - 1] = '\0';
    return s_ssid;
}

const char *cv_wifi_ip(void)
{
    esp_netif_ip_info_t ip;
    s_ip[0] = '\0';
    if (!sta_ip(&ip)) {
        return s_ip;
    }
    snprintf(s_ip, sizeof(s_ip), IPSTR, IP2STR(&ip.ip));
    return s_ip;
}

void cv_wifi_start(void)
{
}
