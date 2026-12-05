#include "hr_est.h"

// 为什么不用 lib/heart_rate 的 HeartRate（Maxim 过零法）：
//
// 它把「两个搏动之间隔了多少个样点 ÷ 声明采样率」当作时间。
// 只要**实际送数速率**和声明值对不上（FIFO 溢出丢样、USB 堵住、时钟偏差），
// 读数就整体按 声明速率/实收速率 的比例偏 —— 血氧不受影响（它只看波形形状），
// 所以症状正是「血氧差不多、心率偏高」。
//
// PC 上原生跑对照实验（合成 PPG，真值 72bpm，声明 25Hz）：
//     实收 25.0Hz  → 72.4 (+0.6%)   ← 算法本身没问题
//     实收 22.6Hz  → 79.1 (+9.8%)   ← 丢 10% 样点
//     实收 21.4Hz  → 83.7 (+16.3%)  ← 丢 15%
//     实收 20.2Hz  → 89.0 (+23.6%)  ← 丢 20%
//
// 所以这里改成：主循环实测「实际收到多少样点/秒」，用它把样点间隔换算成时间。
// 丢掉的样点已经被实收速率吸收掉了，读数不再有系统性偏差。
//
// 峰值检测沿用之前验证过的那套（IR 去直流 → 自适应包络做阈值 + 迟滞 + 不应期），
// 合成功率对照：真值 72 → 71.6、真值 60 → 59.6。
//
// 另一点同样重要：贴手指那一瞬 IR 直流会阶跃（0 → 十几万）。Maxim 的 HeartRate
// 直流从 0 起、要十几个样点才追上，这段 AC 会被它「幅度窗 20<pp<1000」整段吞掉；
// 这里第一个样点就把 dc_ 对齐，所以第一拍就能参与计数 —— 出数比它快好几秒。

static const int32_t DC_SHIFT = 7;  // 直流慢跟随：128 个样点（100Hz 下约 1.3s）
static const int32_t ENV_SHIFT = 8; // 包络回落：256 个样点（约 2.6s）
static const int32_t AMP_MIN = 64;  // 峰峰值小于这个就当没脉搏

static const int64_t DT_MIN_US = 300000;  // 300ms → 最快 200bpm，再快当噪声
static const int64_t DT_MAX_US = 2000000; // 2s   → 最慢 30bpm
static const float RATE_MIN_HZ = 5.0f;
static const float RATE_MAX_HZ = 1000.0f;

void HrEst::reset()
{
    // rate_hz_ 是实测出来的，手指拿开时不清掉
    dc_ = 0;
    dc_init_ = false;
    for (int i = 0; i < MA_LEN; i++) {
        ac_ma_[i] = 0;
    }
    ac_ma_idx_ = 0;
    ac_ma_sum_ = 0;
    env_max_ = 0;
    env_min_ = 0;
    above_ = false;
    beat_edge_ = false;
    t_us_ = 0;
    last_beat_us_ = 0;
    for (int i = 0; i < HIST; i++) {
        hist_[i] = 0.0f;
    }
    count_ = 0;
    idx_ = 0;
    beats_ = 0;
}

void HrEst::set_rate_hz(float hz)
{
    if (hz < RATE_MIN_HZ || hz > RATE_MAX_HZ) {
        return; // 断流那一下给 0，别把好值冲掉
    }
    rate_hz_ = hz;
}

void HrEst::feed(uint32_t ir)
{
    // 虚拟时钟：每来一个样点推进「1 / 实收速率」秒。
    // 用实收速率而不是声明速率，丢样就被吸收掉了。
    t_us_ += (int64_t)(1000000.0f / rate_hz_ + 0.5f);

    if (!dc_init_) {
        dc_ = (int32_t)ir;
        env_max_ = env_min_ = 0;
        dc_init_ = true;
    }
    dc_ += ((int32_t)ir - dc_) >> DC_SHIFT;

    // 4 点滑动平均当低通（100Hz 下 25Hz 处正好零点，20Hz 以上压得很干净，
    // 而脉搏基波 1~2Hz 的增益 0.996，几乎没损失）。
    // 不加这一级的话，信号上叠 1% 直流量的噪声就会把阈值反复穿破，
    // 一个心跳被数成三四次 —— PC 上实测：真值 72 会读成 83。
    const int32_t ac_raw = (int32_t)ir - dc_;
    ac_ma_sum_ -= ac_ma_[ac_ma_idx_];
    ac_ma_[ac_ma_idx_] = ac_raw;
    ac_ma_sum_ += ac_raw;
    ac_ma_idx_ = (ac_ma_idx_ + 1) & (MA_LEN - 1);
    const int32_t ac = ac_ma_sum_ / MA_LEN;

    if (env_max_ == 0 && env_min_ == 0) {
        env_max_ = env_min_ = ac;
    }
    // 包络：立刻跟随，再慢慢收回（回落慢一点，免得两次搏动之间塌下去）
    env_max_ -= (env_max_ - ac) >> ENV_SHIFT;
    if (ac > env_max_) {
        env_max_ = ac;
    }
    env_min_ -= (env_min_ - ac) >> ENV_SHIFT;
    if (ac < env_min_) {
        env_min_ = ac;
    }

    const int32_t amp = env_max_ - env_min_;
    if (amp < AMP_MIN) {
        // 信号太平（手指没贴好 / 只剩噪声），别硬报心率
        above_ = false;
        count_ = 0;
        idx_ = 0;
        return;
    }

    const int32_t thr_hi = env_min_ + (amp * 3) / 5;
    const int32_t thr_lo = env_min_ + (amp * 2) / 5;

    if (!above_ && ac > thr_hi) {
        above_ = true;
        beats_++;
        beat_edge_ = true;
        const int64_t dt_us = t_us_ - last_beat_us_;
        if (last_beat_us_ != 0 && dt_us > DT_MIN_US && dt_us < DT_MAX_US) {
            hist_[idx_ % HIST] = 60000000.0f / (float)dt_us;
            idx_++;
            if (count_ < HIST) {
                count_++;
            }
        }
        last_beat_us_ = t_us_;
    } else if (above_ && ac < thr_lo) {
        above_ = false;
    }
}

float HrEst::bpm() const
{
    if (count_ == 0) {
        return 0.0f;
    }
    // 取中值：偶尔漏一拍或者多报一拍，中值不会被带跑（平均数会被）。
    float v[HIST];
    for (int i = 0; i < count_; i++) {
        v[i] = hist_[i];
    }
    for (int i = 1; i < count_; i++) {
        const float t = v[i];
        int j = i;
        while (j > 0 && t < v[j - 1]) {
            v[j] = v[j - 1];
            j--;
        }
        v[j] = t;
    }
    return v[count_ / 2];
}

bool HrEst::takeEdge()
{
    const bool edge = beat_edge_;
    beat_edge_ = false;
    return edge;
}
