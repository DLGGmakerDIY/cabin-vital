#ifndef HEART_RATE_H
#define HEART_RATE_H

#include <stdint.h>
#include <stdbool.h>

// 红外脉搏检测：SparkFun / Maxim 过零算法，
// 来自 xiaozhi_tab5_doctor 的 heart_rate_algorithm（本阶段不算 SpO2）。
class HeartRate {
public:
    explicit HeartRate(int sample_hz);

    void reset();

    // 喂一个红外样本。本拍检出一次搏动则返回 true。
    bool feed(uint32_t ir);

    // 最近若干次搏动间隔的平均心率；还没有间隔时为 0。
    float bpm() const;

    // 已攒够 4 个间隔，读数相对稳。
    bool valid() const;

    // 已攒够 2 个间隔，可给出初步心率（比 valid 更早出现）。
    bool ready() const;

    int beat_count() const { return beat_count_; }

private:
    static const int RATE_SIZE = 4;
    static const uint16_t FIR_COEFFS[12];

    bool check_for_beat(int32_t sample);
    int32_t average_dc(uint32_t x);
    int16_t low_pass_fir(int16_t din);
    static int32_t mul16(int16_t x, int16_t y);

    int sample_hz_;
    uint32_t sample_index_;
    uint32_t last_beat_index_;
    int beat_count_;
    int rate_count_;
    int rate_idx_;
    float rates_[RATE_SIZE];

    int16_t ir_ac_max_;
    int16_t ir_ac_min_;
    int16_t ir_ac_current_;
    int16_t ir_ac_previous_;
    int16_t ir_ac_min_cycle_;
    int16_t ir_ac_max_cycle_;
    int16_t positive_edge_;
    int16_t negative_edge_;
    int64_t ir_avg_reg_;
    int16_t cbuf_[32];
    uint8_t fir_offset_;
};

#endif
