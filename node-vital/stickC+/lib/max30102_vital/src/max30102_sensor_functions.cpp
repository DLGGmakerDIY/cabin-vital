#include "max30102_sensor_functions.h"

#include <M5Unified.h> // 仅用于 M5.Power.setExtPower(true) 给 HAT 口供电

// ============================================================================
//  全局对象 / 缓冲
// ============================================================================
MAX30105 Sensor;

uint32_t irBuffer[MAX30102_BUFFER_LEN];
uint32_t redBuffer[MAX30102_BUFFER_LEN];

int32_t spo2 = 0;
int8_t validSPO2 = 0;
static int32_t old_spo2 = 0;

int beatAvg = 0;
byte num_fail = 0;
bool fingerPresent = false;

static bool s_sensorOk = false;   // 初始化是否成功（true 才谈得上 NoFinger / Measuring）
static uint32_t s_lastIr = 0;     // 最近一次 IR 原始值
static uint32_t s_freshIr = 0;    // 尚未被 vitalTakeIr 取走的样本
static bool s_irFresh = false;

// ==========================================================================
// 心率估计：移植自 firmware/pico/examples/max30102/lib/hr_est（MAX32625PICO 实测验证过）
//
// 为什么不用 Maxim 算法的心率结果（spo2_algorithm 的过零法）：
//   它把「两个搏动之间隔了多少个样点 ÷ 声明采样率」当作时间。只要实际收数速率
//   和声明值对不上（FIFO 溢出丢样、主循环被堵），读数就整体按
//   声明速率/实收速率 的比例偏 —— 症状正是「血氧差不多、心率 100+/200+」。
//   pico 工程 PC 对照：丢 20% 样点 → 读数 +23.6%；丢一半 → 翻倍。
//
// 这里改成：IR 去直流 → 4 点滑动平均 → 自适应包络做阈值 + 迟滞 + 间隔上下限，
// 搏动间隔用真实时间戳（micros()）换算，丢样被真实时间自然吸收。
// pico 实测：真值 72 → 71.6、真值 60 → 59.6。
// ==========================================================================
namespace hr_est
{

static const int HIST = 5;          // 取最近 5 个间隔的中值
static const int MA_LEN = 4;        // 4 点滑动平均压高频噪声（不加这级一个心跳会被数成三四次）
static const int32_t DC_SHIFT = 7;  // 直流慢跟随：128 样点（100Hz 下约 1.3s）
static const int32_t ENV_SHIFT = 8; // 包络回落：256 样点（约 2.6s）
static const int32_t AMP_MIN = 64;  // 峰峰值小于这个当没脉搏
static const uint32_t DT_MIN_US = 300000; // 300ms → 最快 200bpm
static const uint32_t DT_MAX_US = 2000000; // 2s   → 最慢 30bpm

static int32_t dc_;
static bool dc_init_;
static int32_t ac_ma_[MA_LEN];
static int ac_ma_idx_;
static int32_t ac_ma_sum_;
static int32_t env_max_, env_min_;
static bool above_;
static uint32_t last_beat_us_;
static bool beat_edge_; // 本拍上升沿，给 LED 同步用，取走后清掉
static float hist_[HIST];
static int count_, idx_;

void reset()
{
    dc_ = 0;
    dc_init_ = false;
    ac_ma_idx_ = 0;
    ac_ma_sum_ = 0;
    for (int i = 0; i < MA_LEN; i++)
        ac_ma_[i] = 0;
    env_max_ = env_min_ = 0;
    above_ = false;
    last_beat_us_ = 0;
    beat_edge_ = false;
    for (int i = 0; i < HIST; i++)
        hist_[i] = 0.0f;
    count_ = 0;
    idx_ = 0;
}

void feed(uint32_t ir)
{
    if (!dc_init_)
    {
        dc_ = (int32_t)ir;
        env_max_ = env_min_ = 0;
        dc_init_ = true;
    }
    dc_ += ((int32_t)ir - dc_) >> DC_SHIFT;

    // 4 点滑动平均当低通：脉搏基波 1~2Hz 增益 ~0.996 没损失，
    // 没有这一级时信号上叠 1% 直流量噪声就会把阈值反复穿破，一个心跳数成三四次。
    const int32_t ac_raw = (int32_t)ir - dc_;
    ac_ma_sum_ -= ac_ma_[ac_ma_idx_];
    ac_ma_[ac_ma_idx_] = ac_raw;
    ac_ma_sum_ += ac_raw;
    ac_ma_idx_ = (ac_ma_idx_ + 1) & (MA_LEN - 1);
    const int32_t ac = ac_ma_sum_ / MA_LEN;

    if (env_max_ == 0 && env_min_ == 0)
    {
        env_max_ = env_min_ = ac;
    }
    // 包络：立刻跟随，再慢慢收回（回落慢一点，免得两次搏动之间塌下去）
    env_max_ -= (env_max_ - ac) >> ENV_SHIFT;
    if (ac > env_max_)
        env_max_ = ac;
    env_min_ -= (env_min_ - ac) >> ENV_SHIFT;
    if (ac < env_min_)
        env_min_ = ac;

    const int32_t amp = env_max_ - env_min_;
    if (amp < AMP_MIN)
    {
        // 信号太平（手指没贴好/只剩噪声），别硬报心率
        above_ = false;
        count_ = 0;
        idx_ = 0;
        return;
    }

    const int32_t thr_hi = env_min_ + (amp * 3) / 5;
    const int32_t thr_lo = env_min_ + (amp * 2) / 5;

    const uint32_t now_us = micros();
    if (!above_ && ac > thr_hi)
    {
        above_ = true;
        beat_edge_ = true; // 每一拍的上升沿，不管间隔是否纳入心率统计
        if (last_beat_us_ != 0)
        {
            const uint32_t dt_us = now_us - last_beat_us_; // 无符号减法天然抗 micros() 回绕
            if (dt_us > DT_MIN_US && dt_us < DT_MAX_US)
            {
                hist_[idx_ % HIST] = 60000000.0f / (float)dt_us;
                idx_++;
                if (count_ < HIST)
                    count_++;
            }
        }
        last_beat_us_ = now_us;
    }
    else if (above_ && ac < thr_lo)
    {
        above_ = false;
    }
}

float bpm()
{
    if (count_ == 0)
        return 0.0f;
    // 取中值：偶尔漏一拍或多报一拍，中值不会被带跑（平均数会被）
    float v[HIST];
    for (int i = 0; i < count_; i++)
        v[i] = hist_[i];
    for (int i = 1; i < count_; i++)
    {
        const float t = v[i];
        int j = i;
        while (j > 0 && t < v[j - 1])
        {
            v[j] = v[j - 1];
            j--;
        }
        v[j] = t;
    }
    return v[count_ / 2];
}

bool valid() { return count_ >= 3; } // 攒够 3 个有效间隔读数才算稳

bool takeEdge()
{
    bool edge = beat_edge_;
    beat_edge_ = false;
    return edge;
}

} // namespace hr_est

// 扫描当前 Wire 总线上的设备；找到 MAX30102(0x57) 返回 true
static bool scanI2CBus()
{
    bool found57 = false;
    for (uint8_t addr = 1; addr < 127; addr++)
    {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0)
        {
            Serial.printf("  -> device 0x%02X%s\n", addr,
                          (addr == 0x57) ? "  (MAX30102)" : "");
            if (addr == 0x57)
                found57 = true;
        }
    }
    return found57;
}

// 传感器配置，对齐 pico 实测验证过的组合：
// LED 电流 0x3F(约12.6mA，参考板心率测试值)、不做平均 → FIFO 100sps
// （峰值检测吃 10ms 分辨率的满速波形，血氧那边按 1/4 抽样回 25Hz）
// 411us 脉宽 + 4096 量程（18bit，Maxim 血氧算法标定工况）
static void configSensor()
{
    Sensor.setup(0x3F, 1, 2, 100, 411, 4096);
}

bool initMAX30102Sensor()
{
    s_sensorOk = false;

    // 启用外部电源输出（HAT 口供电）
    M5.Power.setExtPower(true);
    delay(50); // 给 HAT 上的传感器留出上电时间

    // MAX30102 I2C 地址固定 0x57；依次尝试 HAT 口与 Grove 口
    const uint8_t pinSets[][2] = {
        {I2C_SDA_PIN, I2C_SCL_PIN}, // HAT 口 (GPIO0/26)，默认
        {32, 33},                   // Grove 口，备用
    };

    bool busReady = false;
    for (const auto &pins : pinSets)
    {
        Wire.begin(pins[0], pins[1]);
        Wire.setTimeOut(50);
        Serial.printf("[I2C] scan SDA=%u SCL=%u :\n", pins[0], pins[1]);
        if (scanI2CBus())
        {
            busReady = true;
            break;
        }
        Serial.println("  -> 0x57 not found, try next bus");
    }

    if (!busReady)
    {
        Serial.println(F("MAX30102 (0x57) not found on HAT(GPIO0/26) nor Grove(GPIO32/33). Check wiring/power."));
        return false;
    }

    if (!Sensor.begin(Wire, I2C_SPEED_FAST))
    {
        Serial.println(F("MAX30102 detected but init failed. Please check wiring/power."));
        return false;
    }
    Serial.println(F("Place your index finger on the Sensor with steady pressure"));

    configSensor();
    s_sensorOk = true;
    return true;
}

// 非阻塞采样：每次调用排走 FIFO 里一个新样本。
// 100sps 下 FIFO 32 深，主循环几 ms 一圈，不会溢出。
//   - 心率：每个样本都喂 hr_est（真实时间戳换算间隔）
//   - 血氧：1/4 抽样回 25Hz，维持 100 点(4s)窗口，每 25 点重算一次（Maxim 算法只看波形形状，不怕丢样）
void sensorLoop()
{
    if (!s_sensorOk)
        return; // 没初始化成功就别碰 FIFO（Sensor 未 begin，读寄存器会卡 I2C 超时）

    static bool wasPresent = false; // 上一次采样是否贴着手指

    if (Sensor.available() == false)
    {
        Sensor.check(); // 检查 FIFO 有没有新数据，非阻塞
        return;
    }

    uint32_t ir = Sensor.getIR();
    uint32_t red = Sensor.getRed();
    Sensor.nextSample();
    s_lastIr = ir;

    // 手指检测，阈值同 pico 驱动（FINGER_IR_MIN）
    if (ir < 20000UL)
    {
        num_fail++;
        fingerPresent = false;
        validSPO2 = 0;
        spo2 = 0;
        beatAvg = 0;
        if (wasPresent)
        { // 拿开那一刻清一次算法状态，别让旧值留着
            hr_est::reset();
            wasPresent = false;
        }
        return;
    }

    // 刚贴上手指：从干净状态起测
    if (!wasPresent)
    {
        hr_est::reset();
        wasPresent = true;
    }

    num_fail = 0;
    fingerPresent = true;
    s_freshIr = ir;
    s_irFresh = true; // 每个新样本只保留到被取走；主循环要紧接着 vitalTakeIr

    // 心率：100Hz 满速喂，峰值定位准（10ms 一个点）
    hr_est::feed(ir);
    if (hr_est::valid())
        beatAvg = (int)(hr_est::bpm() + 0.5f);

    // 血氧：1/4 抽样 + 滚动窗口 + Maxim 算法
    static uint8_t decim = 0;
    static uint8_t winCnt = 0;
    if (++decim >= 4)
    {
        decim = 0;
        memmove(irBuffer, irBuffer + 1, (MAX30102_BUFFER_LEN - 1) * sizeof(uint32_t));
        memmove(redBuffer, redBuffer + 1, (MAX30102_BUFFER_LEN - 1) * sizeof(uint32_t));
        irBuffer[MAX30102_BUFFER_LEN - 1] = ir;
        redBuffer[MAX30102_BUFFER_LEN - 1] = red;
        if (++winCnt >= 25)
        {
            winCnt = 0;
            old_spo2 = spo2;
            int32_t hrDummy = 0;
            int8_t hrValidDummy = 0;
            maxim_heart_rate_and_oxygen_saturation(irBuffer, MAX30102_BUFFER_LEN, redBuffer,
                                                   &spo2, &validSPO2,
                                                   &hrDummy, &hrValidDummy);
            if (!validSPO2)
                spo2 = old_spo2; // 血氧无效时保持上次有效值
        }
    }
}

int getAverageHeartRate()
{
    return beatAvg;
}

bool heartRateValid()
{
    return fingerPresent && hr_est::valid();
}

bool heartBeatEdge()
{
    // 离手时算法已 reset，这里再取一次把残留边沿丢掉
    return hr_est::takeEdge();
}

int getCurrentSPO2()
{
    return spo2;
}

// ---- 汇总状态：UI 只需要这一个入口
bool vitalSensorOk()
{
    return s_sensorOk;
}

uint32_t vitalLastIr()
{
    return s_lastIr;
}

bool vitalTakeIr(uint32_t *out)
{
    if (!s_irFresh || out == nullptr)
        return false;
    s_irFresh = false;
    *out = s_freshIr;
    return true;
}

VitalState vitalState()
{
    if (!s_sensorOk)
        return VitalState::SensorError;
    if (!fingerPresent)
        return VitalState::NoFinger;
    if (!hr_est::valid() || !validSPO2 || spo2 <= 0)
        return VitalState::WeakSignal; // 刚贴上/压得不好，还在收敛
    return VitalState::Measuring;
}
