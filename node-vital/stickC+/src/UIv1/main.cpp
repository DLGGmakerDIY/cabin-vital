// ============================================================================
//  node-vital stickC+ · UIv1（方案 A3：双卡片 + 状态栏，Tab5 同风格）
//
//  与 UIv0 的差别：
//    - 界面全部重画（见 ui_v1.cpp / design/ 预览与 README）
//    - MAX30102 驱动改为 lib/max30102_vital 共用库（不在本目录）
//    - 新增传感器状态机：测量中 / 未放手指 / 传感器未连接 / 信号弱
//
//  FDRS 上报逻辑沿用 UIv0（每秒打包心率/血氧，ESP-NOW 发往网关）。
//  按键：BtnA 切 LED（心跳 / ESP-NOW）；BtnB 在界面 1（双卡片）和界面 2（心率曲线）之间切换。
//  屏向：IMU（MPU6886）判定两条长边哪条朝下，倒着拿时把画面转 180°（screen_orient.cpp）。
//        与 Tab5 / Core2 同一套做法，只区分正放 / 倒放，不转竖屏。
// ============================================================================

#include <M5Unified.h>
#include "max30102_sensor_functions.h"
#include "ui_v1.h"
#include "splash.h"
#include "screen_orient.h"

#include "fdrs_node_config.h"
#include <fdrs_node.h>

// StickC Plus 红色 LED（GPIO10，低电平点亮）
#define LED_RED_PIN 10

// UI 刷新率：全帧重绘 240x135x16（约 63KB 拷贝），10Hz 足够且省 CPU
#define UI_PERIOD_MS 100
// 电池采样周期（电量读数本身就慢，且变化不快）
#define BAT_PERIOD_MS 10000
// 在线心跳周期：Tab5 以 12s（4 倍余量）没收到心跳判 stickC 离线
#define ALIVE_PERIOD_MS 3000

static UiModel s_ui;
static int s_lastHr = 0;     // WeakSignal 时显示的"上次有效值"
static int s_lastSpo2 = 0;

// ---- 电池：PMIC 读数 + 异常时按电压线性换算（逻辑与 UIv0 相同） ----
static void refreshBattery()
{
    int level = M5.Power.getBatteryLevel();
    bool charging = (M5.Power.isCharging() == m5::Power_Class::is_charging_t::is_charging);

    if (level < 0 || level > 100)
    {
        // 读数异常（负值/超界）时直接问 PMIC 要电池电压，按同一曲线换算
        float batV = M5.Power.Axp192.getBatteryVoltage();
        level = (int)((batV - 3.30f) * 100.0f / (4.15f - 3.30f) + 0.5f);
        Serial.printf("[BATT] pmic=%d getBatteryLevel abnormal, batV=%.2fV -> %d%%\n",
                      (int)M5.Power.getType(), batV, level);
    }
    if (level < 0) level = 0;
    if (level > 100) level = 100;
    s_ui.battery = level;
    s_ui.charging = charging;
}

void setup()
{
    Serial.begin(115200);
    delay(200);
    Serial.println();
    Serial.printf("[BOOT] node-vital stickC+ UIv1 %s booting...\n", UI_SPLASH_VERSION);

    auto cfg = M5.config();
    M5.begin(cfg);

    pinMode(LED_RED_PIN, OUTPUT);
    digitalWrite(LED_RED_PIN, HIGH); // 熄灭

    M5.Power.setExtPower(true); // HAT 供电（MAX30102 挂 HAT 口）

    M5.Display.setRotation(UI_ROT_DESIGN); // 横屏 240x135
    // ---- 屏向跟随：倒着拿时把画面转 180°。放在 splash 之前，
    //      这样开机动画也是正的（splash 自己不再改 rotation） ----
    screenOrientBegin();

    // ---- 开机动画（头像扫描 + DLGG / 创客DIY，按 A 可跳过），播完再交主界面 ----
    Serial.printf("[BOOT] splash ~%dms (A to skip)\n",
                  (int)(UI_SPLASH_MS + UI_SPLASH_HOLD_MS));
    Serial.printf("[BOOT] splash %s\n", splash::show() ? "skipped" : "done");

    // ---- 先画界面（A3 初始态：传感器未连接），即使传感器初始化失败也有提示 ----
    s_ui.state = VitalState::SensorError;
    s_ui.hr = s_ui.spo2 = 0;
    s_ui.battery = -1;
    uiBegin();
    refreshBattery();
    uiDraw(s_ui);
    Serial.println("[BOOT] UI ready");

    // ---- 初始化传感器（失败不进死循环，界面持续显示 SENSOR NOT FOUND） ----
    if (!initMAX30102Sensor())
    {
        Serial.println(F("MAX30102 initialization failed. Check HAT wiring / power."));
        s_ui.state = VitalState::SensorError;
        uiDraw(s_ui);
        // 不再 while(1)：保持 UI 状态机在 SensorError，用户插好后按 RST 重启
    }
    else
    {
        Serial.println("[BOOT] MAX30102 ok");
        s_ui.state = VitalState::NoFinger;
    }

    beginFDRS();
}

void loop()
{
    M5.update();

    // ---- 屏向：正放 / 倒放由 IMU 判定；刚翻转时屏上还是旧朝向的像素，整帧重画 ----
    if (screenOrientPoll())
        uiDraw(s_ui);

    // ---- 按键：A 只切 LED，B 只切界面 ----
    static bool ledSendMode = false;
    static unsigned long ledOffAt = 0;
    if (M5.BtnA.wasPressed())
    {
        ledSendMode = !ledSendMode;
        digitalWrite(LED_RED_PIN, HIGH);
        ledOffAt = 0;
        s_ui.ledEspnow = ledSendMode; // 状态栏右缘小图标随即跟随
        Serial.println(ledSendMode ? "[LED] mode=espnow" : "[LED] mode=heartbeat");
        if (s_ui.page == 1)
            uiDraw(s_ui); // 曲线页不按 10Hz 整帧刷，图标变化立刻重画一次
    }
    if (M5.BtnB.wasPressed())
    {
        s_ui.page = s_ui.page == 0 ? 1 : 0;
        Serial.println(s_ui.page ? "[UI] page=wave" : "[UI] page=cards");
        uiDraw(s_ui);
    }

    // FIFO 里可能堆了多颗样本，排空。曲线页每个新点只推写头那一列。
    for (int n = 0; n < 20; ++n)
    {
        sensorLoop();
        uint32_t ir;
        if (!vitalTakeIr(&ir))
            break;
        uiWavePush(ir, s_ui.page == 1);
    }

    if (ledOffAt && millis() >= ledOffAt)
    {
        digitalWrite(LED_RED_PIN, HIGH);
        ledOffAt = 0;
    }
    // 先把这一拍的边沿取走，发送模式下丢掉，避免切回心跳模式时补闪一拍
    bool beat = heartBeatEdge();
    if (!ledSendMode && beat)
    {
        digitalWrite(LED_RED_PIN, LOW);
        ledOffAt = millis() + 80;
    }

    // ---- UI 状态机（vitalState 只在驱动里拼条件，这里只管展示） ----
    VitalState st = vitalState();
    bool hrReady = heartRateValid();
    bool spo2Ready = (validSPO2 && spo2 > 0);

    if (hrReady)
        s_lastHr = getAverageHeartRate();
    if (spo2Ready)
        s_lastSpo2 = getCurrentSPO2();

    s_ui.state = st;
    // WeakSignal 传"上次有效值"（界面调暗显示）；无有效值传 0（界面显示 --）
    s_ui.hr = (st == VitalState::Measuring) ? getAverageHeartRate()
             : (st == VitalState::WeakSignal) ? s_lastHr : 0;
    s_ui.spo2 = (st == VitalState::Measuring) ? getCurrentSPO2()
                : (st == VitalState::WeakSignal) ? s_lastSpo2 : 0;

    static bool fingerWas = false;
    bool fingerNow = (st == VitalState::Measuring || st == VitalState::WeakSignal);
    if (fingerWas && !fingerNow)
    {
        uiWaveReset(); // 离手后不要留着上一段波形
        if (s_ui.page == 1)
            uiDraw(s_ui);
    }
    fingerWas = fingerNow;

    // ---- UI 节流刷新 ----
    static unsigned long lastUi = 0;
    static unsigned long lastBat = 0;
    unsigned long now = millis();
    if (now - lastBat >= BAT_PERIOD_MS)
    {
        lastBat = now;
        refreshBattery();
    }
    if (now - lastUi >= UI_PERIOD_MS)
    {
        lastUi = now;
        if (s_ui.page == 0)
            uiDraw(s_ui);          // 界面 1：整帧 10Hz
        else
            uiWaveService(s_ui);  // 界面 2：数字局部刷，版式变了才整帧
    }

    // ---- FDRS 上报：每秒一拍，有有效数据才发（沿用 UIv0） ----
    static unsigned long lastFDRSSend = 0;
    if (now - lastFDRSSend > 1000)
    {
        lastFDRSSend = now;
        if (hrReady || spo2Ready)
        {
            if (hrReady)
                loadFDRS((float)s_lastHr, HEART_RATE_T);
            if (spo2Ready)
                loadFDRS((float)s_lastSpo2, SPO2_T);
            if (sendFDRSAsync())
            {
                DBG("Vital data sent.");
                if (ledSendMode)
                {
                    digitalWrite(LED_RED_PIN, LOW);
                    ledOffAt = millis() + 40;
                }
            }
            else
            {
                DBG("Send failed.");
            }
        }
    }

    // ---- 在线心跳：没测量数据可发时每 3s 发一帧（NODE_ALIVE_T，data = 电池电量 %）----
    //      Tab5 靠这帧判「stickC 设备在线」，与「有没有在测量」解耦：设备开机、
    //      没放手指时也要在 Tab5 上显示在线。测量中的数据帧（type 50/51）本身就
    //      证明在线，所以同一拍里有数据就不发心跳。
    static unsigned long lastAliveSend = 0;
    if (now - lastAliveSend > ALIVE_PERIOD_MS)
    {
        lastAliveSend = now;
        if (!(hrReady || spo2Ready))
        {
            float batt = (s_ui.battery < 0) ? 0.0f : (float)s_ui.battery;
            loadFDRS(batt, NODE_ALIVE_T);
            sendFDRSAsync(); // 失败不打日志，下一拍心跳自然重试
        }
    }

    loopFDRS(); // 维持 FDRS 后台（ESP-NOW 回包、时间同步等）
}
