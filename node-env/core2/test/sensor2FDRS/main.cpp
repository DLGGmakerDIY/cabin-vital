// M5Core2 舱内环境节点
//
//   Unit CO2（Sensirion SCD40，I2C 0x62）
//     └─ Core2 本地算好 CO2 / 温度 / 湿度
//          ├─ 本地 LCD 显示（ASCII，见 src/status_screen.cpp 的说明）
//          └─ FDRS Node（ESP-NOW）上报 → 网关 → Grove UART → Tab5
//
// 架构与链路见 docs/06-系统架构.md；上行报文格式约定见 protocol/uart_gateway.md。
//
// 分阶段跑，前一阶段不过就不往下走（docs/07-工程结构.md「先测通路，再测功能」）：
//   阶段 0  扫 I2C 总线：Port A（G32/G33）上必须看到 0x62
//   阶段 1  芯片自检 + 读序列号，确认是真 SCD40 且应答正常
//   阶段 2  启动周期测量（约 5 s 一组），取数 + ESP-NOW 上报
// 想从某个阶段直接开始，改下面的 RUN_FROM_STAGE（调试用，正式跑保持 0）。

#include <M5Unified.h>
#include <Wire.h>
#include <WiFi.h>
#include <esp_wifi.h>
#include <esp_system.h>

#include "fdrs_node_config.h"
#include <fdrs_node.h>

#include "i2c_scan.h"
#include "scd40.h"
#include "status_screen.h"

#define RUN_FROM_STAGE 0

enum Stage : uint8_t {
  ST_SCAN    = 0,
  ST_CHIP    = 1,
  ST_MEASURE = 2,
};

static Stage    gStage      = ST_SCAN;
static bool     gScanFirst  = true;
static uint32_t gLastScanMs = 0;
static bool     gMeasuring  = false;
static uint32_t gSentOk     = 0;
static uint32_t gSentFail   = 0;
static bool     gAckPending  = false;   // 上一包还在等 OnDataSent 回填
static uint32_t gAckOk       = 0;       // 网关确实应答了的包数
static uint32_t gAckBadStreak = 0;      // 连续没人应答的包数

static void stage_scan();
static void stage_chip();
static void stage_measure();

// ---------------------------------------------------------------------------
// 电源诊断
//
// ⚠️ AXP192 里跟"充电"有关的位有两个，含义完全不同（datasheet 9.11.5 / 9.11.6）：
//   REG 0x00 bit2 = **电池电流方向**（1 = 电流正流入电池）。M5Unified 0.1.6 的
//                   M5.Power.isCharging() 读的就是这一位（AXP192_Class.cpp:204），
//                   所以它返回"充电中"**不等于**正在充电，更不等于插着 USB。
//   REG 0x01 bit6 = 真正的 charging 指示；bit5 = 电池是否接上。
// 判断"有没有插 USB"只能看 REG 0x00 的 bit5(VBUS) / bit7(ACIN)。
// 本工程原来的问题就是被 isCharging() 误导：拔了 USB 也照样报"充电中"。
// ---------------------------------------------------------------------------
static void log_power(const char *tag)
{
#ifdef CONFIG_IDF_TARGET_ESP32
  const float vbat    = M5.Power.Axp192.getBatteryVoltage();
  const float vbus    = M5.Power.Axp192.getVBUSVoltage();
  const bool  vbus_in = M5.Power.Axp192.isVBUS();      // REG 0x00 bit5
  const bool  acin_in = M5.Power.Axp192.isACIN();      // REG 0x00 bit7
  const bool  bat_in  = M5.Power.Axp192.getBatState(); // REG 0x01 bit5
  const bool  dir_chg = M5.Power.Axp192.isCharging();  // REG 0x00 bit2，只是电流方向

  Serial.printf("[PWR%s] BAT=%.2fV(%s) VBUS=%.2fV(%s) ACIN=%d 电流方向=%s\n",
                tag, vbat, bat_in ? "在位" : "未检测到", vbus,
                vbus_in ? "插着" : "没插", acin_in ? 1 : 0, dir_chg ? "充" : "放");
  screen_set_power(vbat, vbus_in);
#else
  (void)tag;
#endif
}

static const char *reset_reason_text(esp_reset_reason_t r)
{
  switch (r) {
    case ESP_RST_POWERON:   return "POWERON";
    case ESP_RST_EXT:       return "EXT";
    case ESP_RST_SW:        return "SW";
    case ESP_RST_PANIC:     return "PANIC";
    case ESP_RST_INT_WDT:   return "INT_WDT";
    case ESP_RST_TASK_WDT:  return "TASK_WDT";
    case ESP_RST_WDT:       return "WDT";
    case ESP_RST_DEEPSLEEP: return "DEEPSLEEP";
    case ESP_RST_BROWNOUT:  return "BROWNOUT";
    case ESP_RST_SDIO:      return "SDIO";
    default:                return "UNKNOWN";
  }
}

void setup()
{
  auto cfg = M5.config();
  // 本节点不发声、不用麦。默认开着的扬声器功放走 AXP192 GPIO2，
  // 还占用 GPIO0/2/12，发射时多一截电流，更容易把电源拉塌。
  cfg.internal_spk = false;
  cfg.internal_mic = false;
  M5.begin(cfg);

  Serial.begin(115200);
  delay(300);   // 等 USB CDC 枚举完，否则开头几行日志会丢

  screen_begin();
  screen_set_stage("init");

  Serial.println();
  Serial.println(F("=== Core2 舱内环境节点（Unit CO2 / SCD40）==="));
  Serial.printf("FDRS  READING_ID=%d   GTWY_MAC=0x%02X\n", READING_ID, GTWY_MAC);

  // 复位原因：如果是 BROWNOUT，说明"每次发射就掉电重启"，那才是数据发不出来的根因
  //（电池没接好/老化，光靠 USB 5V 顶不住 WiFi 的电流尖峰）。串口日志反复出现这段横幅
  //  本身就是重启的证据 —— 正常跑起来只会打一次。
  const esp_reset_reason_t rr = esp_reset_reason();
  Serial.printf("复位原因: %s (%d)%s\n", reset_reason_text(rr), (int)rr,
                rr == ESP_RST_BROWNOUT ? "  ← 掉电复位，先查电池与供电" : "");
  if (rr == ESP_RST_BROWNOUT) {
    screen_set_note("last reset: BROWNOUT");
  }

  log_power(" init");

  // Port A 的 G32/G33 是**外部** I2C。别用默认引脚：
  // Core2 上默认 Wire 是 21/22 的内部总线（AXP192 / 触摸 / RTC / IMU）。
  Wire.begin(I2C_SDA, I2C_SCL, 100000);
  Wire.setTimeOut(50);   // 器件不在线时别死等，否则扫描很慢

  scd40_init(Wire);

  gStage = (Stage)RUN_FROM_STAGE;
  if (RUN_FROM_STAGE > 0) {
    Serial.println(F("[提示] RUN_FROM_STAGE > 0，已跳过阶段 0 的总线扫描"));
  }

  beginFDRS();   // 起 ESP-NOW、绑定 GTWY_MAC

  // 库的 beginFDRS() 失败时会静默 return（esp_now_init / esp_now_add_peer 的返回值它都不上报），
  // 原来那句"FDRS 已初始化"无条件打印，会把人带偏。这里查 peer 是否存在，才是真的判据。
  if (esp_now_is_peer_exist(gatewayAddress)) {
    Serial.printf("FDRS 就绪：网关 peer %02X:%02X:%02X:%02X:%02X:%02X 已注册\n",
                  gatewayAddress[0], gatewayAddress[1], gatewayAddress[2],
                  gatewayAddress[3], gatewayAddress[4], gatewayAddress[5]);
  } else {
    Serial.println(F("FDRS 初始化失败：网关 peer 没注册上，ESP-NOW 一包也发不出去"));
    screen_set_note("ESP-NOW peer FAILED");
  }

  uint8_t ch = 0;
  wifi_second_chan_t sec = WIFI_SECOND_CHAN_NONE;
  if (esp_wifi_get_channel(&ch, &sec) == ESP_OK) {
    Serial.printf("ESP-NOW 信道=%u（钉在 1；网关没连 AP 时也是 1。对不上则 Tab5 收不到）\n", ch);
    if (ch != 1) {
      screen_set_note("WiFi channel != 1");
    }
  } else {
    Serial.println(F("读不到当前 WiFi 信道，ESP-NOW 可能还没起来"));
  }

  // 供电吃紧的现场（电池没接好/老化）可以把发射功率压下来换稳定：
  // 网关就在旁边，用不着满功率。默认注释掉，排查时再打开。
  // esp_wifi_set_max_tx_power(52);   // 52 = 13 dBm
}

void loop()
{
  M5.update();

  // 电源现场每 10 s 打一次：看电池电压有没有掉、USB 有没有插着。
  // 电压一路往下掉（尤其 3.3 附近）就是 WiFi 发射把电源拉塌的前兆。
  static uint32_t lastPwrMs = 0;
  if (millis() - lastPwrMs >= 10000) {
    lastPwrMs = millis();
    log_power("");
  }

  switch (gStage) {
    case ST_SCAN:    stage_scan();    break;
    case ST_CHIP:    stage_chip();    break;
    case ST_MEASURE: stage_measure(); break;
  }

  screen_tick();
  loopFDRS();    // 维持 FDRS 后台（ESP-NOW 回包、时间同步）
}

// ---------------------------------------------------------------------------
// 阶段 0：扫总线，确认 0x62 在。
// 失败每秒重扫一次 —— 插好线就自动往下走，不用复位。
// ---------------------------------------------------------------------------
static void stage_scan()
{
  const uint32_t now = millis();
  if (!gScanFirst && now - gLastScanMs < 1000) {
    return;
  }
  gScanFirst  = false;
  gLastScanMs = now;

  I2cScanResult r = i2c_scan(Wire);
  const bool found = i2c_scan_contains(r, SCD40_I2C_ADDR);

  Serial.printf("[阶段 0] 扫 Port A(G%d/G%d)：%u 个器件 ->", I2C_SDA, I2C_SCL, (unsigned)r.count);
  for (uint8_t i = 0; i < r.count; i++) {
    Serial.printf(" 0x%02X", r.addrs[i]);
  }
  Serial.println();

  screen_set_scan(r.count, found);

  if (found) {
    Serial.println(F("[阶段 0] 通过：0x62 在线"));
    screen_set_stage("stage 1: chip test");
    screen_set_note("0x62 online");
    gStage = ST_CHIP;
  } else {
    Serial.println(F("[阶段 0] 未发现 0x62：查 Port A 接线（黄 G32 / 白 G33）、5V 供电、线序别插反"));
    screen_set_note("0x62 missing: check wiring/power");
  }
}

// ---------------------------------------------------------------------------
// 阶段 1：自检 + 序列号。
// 自检阻塞约 10 s；失败退回阶段 0 重扫重试。
// ---------------------------------------------------------------------------
static void stage_chip()
{
  // 自检与读序列号都要求芯片空闲，先把可能残留的周期测量停掉
  scd40_stop_periodic();

  Serial.println(F("[阶段 1] SCD40 自检中（约 10 s，这期间屏幕不动）…"));
  screen_set_note("self-test ~10 s ...");
  screen_refresh();   // 立刻画出来，别等 loop 回来

  uint16_t status = 0;
  int16_t  err = scd40_selftest(&status);
  if (err != 0) {
    Serial.printf("[阶段 1] 自检命令失败：%d（%s）。退回阶段 0 重试\n",
                  err, scd40_error_text(err));
    screen_set_note("self-test failed, retry");
    screen_refresh();
    gStage = ST_SCAN;
    return;
  }
  if (status != 0) {
    Serial.printf("[阶段 1] 芯片自报故障 status=0x%04X。这颗 Unit CO2 有问题\n", status);
    screen_set_note("sensor faulty, replace unit");
    screen_refresh();
    gStage = ST_SCAN;
    return;
  }
  Serial.println(F("[阶段 1] 自检通过"));

  uint64_t sn = 0;
  if (scd40_read_serial(&sn) == 0) {
    screen_set_serial(sn);
    Serial.printf("[阶段 1] 序列号 %04X%04X%04X\n",
                  (uint16_t)(sn >> 32), (uint16_t)(sn >> 16), (uint16_t)sn);
  } else {
    // 读不到序列号不影响测量，只记一笔
    Serial.printf("[阶段 1] 序列号读取失败：%d（%s），继续\n",
                  scd40_last_error(), scd40_error_text(scd40_last_error()));
  }

  Serial.println(F("[阶段 1] 通过：芯片正常"));
  screen_set_stage("stage 2: measuring");
  screen_set_note("starting periodic measure");
  gStage = ST_MEASURE;
}

// ---------------------------------------------------------------------------
// 阶段 2：周期测量 + 上报。
// SCD40 每约 5 s 出一组新数据；有新数据就攒三条读数发一次。
// sendFDRSAsync() 返回 true 只代表"已交给 ESP-NOW"，不代表网关收到了。
// 真正有没有人收，要看 OnDataSent 回填的 esp_now_ack_flag（MAC 层有没有 ACK）：
//   CRC_OK  = 目标 MAC 确实在，包被收到
//   CRC_BAD = 没人应答 —— 网关没开 / MAC 不是 AA:BB:CC:DD:EE:01 / 信道不一致
// ---------------------------------------------------------------------------
static void stage_measure()
{
  if (!gMeasuring) {
    const int16_t err = scd40_start_periodic();
    if (err != 0) {
      Serial.printf("[阶段 2] 启动周期测量失败：%d（%s）。退回阶段 0\n",
                    err, scd40_error_text(err));
      screen_set_note("start measure failed, retry");
      gStage = ST_SCAN;
      return;
    }
    gMeasuring = true;
    screen_set_link(gSentOk, gSentFail);
    Serial.println(F("[阶段 2] 周期测量已启动，等第一组数据（首次上电约 5 s）"));
    screen_set_note("waiting first reading ...");
    return;
  }

  // 上一包的 ACK 结果（发送回调是异步的，只能下一轮再看）
  if (gAckPending && esp_now_ack_flag != CRC_NULL) {
    gAckPending = false;
    if (esp_now_ack_flag == CRC_OK) {
      gAckOk++;
      gAckBadStreak = 0;
      screen_set_note("TX ok (gateway ack)");
    } else {
      gAckBadStreak++;
      Serial.printf("[阶段 2] 网关没有应答（连续 %u 包，累计应答 %u 包）：查网关是否上电、"
                    "GTWY_MAC 是否等于 AA:BB:CC:DD:EE:%02X\n",
                    (unsigned)gAckBadStreak, (unsigned)gAckOk, GTWY_MAC);
      if (gAckBadStreak >= 2) {
        screen_set_note("GW no ack: check gateway/MAC");
      }
    }
  }

  Scd40Reading r;
  if (!scd40_poll(&r)) {
    return;   // 还没到下一组，或这一组被芯片判为无效
  }

  screen_set_reading(r);
  Serial.printf("[阶段 2] CO2=%u ppm  温度=%.1f C  湿度=%.1f %%RH\n",
                (unsigned)r.co2_ppm, r.temp_c, r.humidity_rh);

  // 一条 FDRS 包里带三条读数，同一个 id=2，靠 type 区分：
  // CO2_T=11 / TEMP_T=1 / HUMIDITY_T=3（网关原样透传给 Tab5）
  loadFDRS((float)r.co2_ppm, CO2_T);
  loadFDRS(r.temp_c, TEMP_T);
  loadFDRS(r.humidity_rh, HUMIDITY_T);

  esp_now_ack_flag = CRC_NULL;   // 发之前清掉，等 OnDataSent 回填
  if (sendFDRSAsync()) {
    gSentOk++;
    gAckPending = true;
    screen_set_note("TX sent, waiting ack");
  } else {
    gSentFail++;
    // sendFDRSAsync() 现在会看 esp_now_send 的返回值：
    // false = 驱动拒收（peer 不在、信道非法、没初始化），包没有进射频
    screen_set_note("TX rejected: radio not ready");
  }
  screen_set_link(gSentOk, gSentFail);
}
