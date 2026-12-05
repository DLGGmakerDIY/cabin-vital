//  FARM DATA RELAY SYSTEM
//
//  GATEWAY CONFIGURATION —— M5Stack AtomS3 Lite (ESP32-S3)
//
//  与 gateway/nodemcu/include/fdrs_gateway_config.h 同源，差异只在 ESP32 专有段：
//    * RXD2 / TXD2 必须显式给出（库的默认值是 S3 的 GPIO18/17，接不到 Grove）
//    * 板载 LED 不在本文件，见 src/main.cpp（WS2812 @ GPIO35）

//Addresses
#define UNIT_MAC           0x01  // The address of this gateway

#define ESPNOW_NEIGHBOR_1  0x00  // Address of ESP-NOW neighbor #1
#define ESPNOW_NEIGHBOR_2  0x02  // Address of ESP-NOW neighbor #2
#define LORA_NEIGHBOR_1    0x00  // Address of LoRa neighbor #1
#define LORA_NEIGHBOR_2    0x03  // Address of LoRa neighbor #2

// Interfaces
#define USE_ESPNOW
//#define USE_LORA
//#define USE_WIFI  // Will cause errors if used with ESP-NOW. Use a serial link instead!
//#define USE_ETHERNET

// Routing
// Options: sendESPNowNbr(1 or 2); sendESPNowPeers(); sendLoRaNbr(1 or 2); broadcastLoRa(); sendSerial(); sendMQTT();
#define ESPNOWG_ACT    sendSerial();     // ESP-NOW 收到的 → Grove UART 上行给 Tab5
#define LORAG_ACT      sendSerial();
#define SERIAL_ACT     sendESPNowNbr(2); sendESPNowPeers(); sendLoRaNbr(2); broadcastLoRa();
#define MQTT_ACT
#define INTERNAL_ACT   sendSerial();
#define ESPNOW1_ACT
#define ESPNOW2_ACT    sendSerial();
#define LORA1_ACT
#define LORA2_ACT      sendSerial();

// LoRa Configuration —— AtomS3 Lite 没有这些脚，本项目 USE_LORA 未开，留着只为减少与 nodemcu 的 diff
#define RADIOLIB_MODULE SX1276
#define LORA_SS    18
#define LORA_RST   14
#define LORA_DIO   26
#define LORA_BUSY  33
//#define USE_SX126X

#define LORA_TXPWR 17   // LoRa TX power in dBm (: +2dBm - +17dBm (for SX1276-7) +20dBm (for SX1278))

//#define CUSTOM_SPI
#define LORA_SPI_SCK  5
#define LORA_SPI_MISO 19
#define LORA_SPI_MOSI 27

#define FDRS_DEBUG     // Enable USB-Serial debugging（走 USB CDC，不占用 Grove 数据口）
//#define DBG_LEVEL 0    // 0 for minimal messaging, 1 for troubleshooting, 2 for development

// UART data interface pins (ESP32 only) —— 这一条是 ESP32 网关的关键差异
//
// AtomS3 Lite 的 HY2.0-4P Grove 口线序（M5 官方 pinmap）：
//   黑=GND  红=5V  黄=G2  白=G1
// Tab5 侧 Grove Port A：黄=G53(TX)  白=G54(RX)（protocol/uart_gateway.md §1）
// Grove 线是直连（黄对黄、白对白），所以：
//   Tab5 G53(TX) → 网关黄 G2 = RX   →  RXD2 = 2
//   网关白 G1 = TX → Tab5 G54(RX)   →  TXD2 = 1
// 参考实现 D:\DLGG\ref\oximeter\gateway 用的就是这一对值。
#define RXD2 2
#define TXD2 1

//#define USE_LR  // Use ESP-NOW LR mode (ESP32 only)

// I2C - OLED or RTC
// ⚠️ Grove 口已让给 UART，本项目不挂 I2C（USE_I2C / USE_OLED 都没开）。
// 真要加 I2C 设备，请走底部排针 G5/G6（6 个空闲脚：G5/G6/G7/G8/G38/G39）。
#define I2C_SDA 5
#define I2C_SCL 6

// OLED -- Displays console debugging messages on an SSD1306 I²C OLED
//#define USE_OLED
#define OLED_HEADER "FDRS"
#define OLED_PAGE_SECS 30
#define OLED_RST -1     // 本板不接 OLED 复位脚

// RTC - I2C
// #define USE_RTC_DS3231
// #define RTC_ADDR 0x57
// #define USE_RTC_DS1307
// #define RTC_ADDR 0x68

// WiFi and MQTT Credentials  -- These will override the global settings
//#define WIFI_SSID   "Your SSID"
//#define WIFI_PASS   "Your Password"

// Use Static IP Address for WiFi connections
// #define USE_STATIC_IPADDRESS
// #define HOST_IPADDRESS      "192.168.0.100"
// #define GW_IPADDRESS        "192.168.0.1"
// #define SUBNET_ADDRESS      "255.255.255.0"
// #define DNS1_IPADDRESS      "192.168.0.1"
// #define DNS2_IPADDRESS      "192.168.0.2"

// MQTT Settings
// #define MQTT_ADDR   "192.168.0.8"
// #define MQTT_PORT   1883 // Default MQTT port is 1883
// #define MQTT_AUTH   //Enable MQTT authentication
// #define MQTT_USER   "Your MQTT Username"
// #define MQTT_PASS   "Your MQTT Password"
// #define TOPIC_DATA    "fdrs/data"
// #define TOPIC_STATUS  "fdrs/status"
// #define TOPIC_COMMAND "fdrs/command"

// NTP Time settings for gateways
#define DST_RULE        USDST // Daylight saving time rules: Use USDST for United States DST rules, EUDST for European Union
#define TIME_SERVER       "0.us.pool.ntp.org"       // NTP time server to use. If FQDN at least one DNS server is required to resolve name
#define STD_OFFSET      (-6)                // Local standard time offset in hours from UTC - if unsure, check https://time.is
#define DST_OFFSET      (STD_OFFSET + 1)    // Local savings time offset in hours from UTC - if unsure, check https://time.is
#define TIME_FETCHNTP     60      // Time, in minutes, between fetching time from NTP server
#define TIME_PRINTTIME    15     // Time, in minutes, between printing local time to debug
#define TIME_SEND_INTERVAL 10    // Time, in minutes, between sending out time to remote devices.  0 will only send when time is updated
