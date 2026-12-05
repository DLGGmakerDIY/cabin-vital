#include "heart_rate.h"
#include <string.h>

const uint16_t HeartRate::FIR_COEFFS[12] = {
    172, 321, 579, 927, 1360, 1858, 2390, 2916, 3391, 3768, 4012, 4096
};

HeartRate::HeartRate(int sample_hz) : sample_hz_(sample_hz)
{
    reset();
}

void HeartRate::reset()
{
    sample_index_ = 0;
    last_beat_index_ = 0;
    beat_count_ = 0;
    rate_count_ = 0;
    rate_idx_ = 0;
    memset(rates_, 0, sizeof(rates_));

    ir_ac_max_ = 20;
    ir_ac_min_ = -20;
    ir_ac_current_ = 0;
    ir_ac_previous_ = 0;
    ir_ac_min_cycle_ = 0;
    ir_ac_max_cycle_ = 0;
    positive_edge_ = 0;
    negative_edge_ = 0;
    ir_avg_reg_ = 0;
    memset(cbuf_, 0, sizeof(cbuf_));
    fir_offset_ = 0;
}

bool HeartRate::feed(uint32_t ir)
{
    sample_index_++;
    if (!check_for_beat((int32_t)ir)) {
        return false;
    }

    beat_count_++;
    if (last_beat_index_ == 0) {
        last_beat_index_ = sample_index_;
        return true;
    }

    const uint32_t dt_samples = sample_index_ - last_beat_index_;
    last_beat_index_ = sample_index_;
    if (sample_hz_ <= 0 || dt_samples == 0) {
        return true;
    }

    const float dt_s = (float)dt_samples / (float)sample_hz_;
    // 0.3s～2.0s → 30～200 bpm；间隔异常多半是噪声，丢掉这次间隔。
    if (dt_s < 0.3f || dt_s > 2.0f) {
        return true;
    }

    const float bpm = 60.0f / dt_s;
    if (bpm < 40.0f || bpm > 180.0f) {
        return true;
    }

    rates_[rate_idx_ % RATE_SIZE] = bpm;
    rate_idx_++;
    if (rate_count_ < RATE_SIZE) {
        rate_count_++;
    }
    return true;
}

float HeartRate::bpm() const
{
    if (rate_count_ == 0) {
        return 0.0f;
    }
    float sum = 0.0f;
    for (int i = 0; i < rate_count_; i++) {
        sum += rates_[i];
    }
    return sum / (float)rate_count_;
}

bool HeartRate::valid() const
{
    return rate_count_ >= RATE_SIZE;
}

bool HeartRate::ready() const
{
    return rate_count_ >= 2;
}

int32_t HeartRate::average_dc(uint32_t x)
{
    // 18bit 样本左移 15 会超出 32 位，累加器用 64 位。
    ir_avg_reg_ += ((((int64_t)x << 15) - ir_avg_reg_) >> 4);
    return (int32_t)(ir_avg_reg_ >> 15);
}

int32_t HeartRate::mul16(int16_t x, int16_t y)
{
    return (int32_t)((int64_t)x * (int64_t)y);
}

int16_t HeartRate::low_pass_fir(int16_t din)
{
    cbuf_[fir_offset_] = din;

    int32_t z = mul16(FIR_COEFFS[11], cbuf_[(fir_offset_ - 11) & 0x1F]);
    for (uint8_t i = 0; i < 11; i++) {
        z += mul16(FIR_COEFFS[i],
                   (int16_t)(cbuf_[(fir_offset_ - i) & 0x1F] +
                             cbuf_[(fir_offset_ - 22 + i) & 0x1F]));
    }

    fir_offset_++;
    fir_offset_ %= 32;
    return (int16_t)(z >> 15);
}

bool HeartRate::check_for_beat(int32_t sample)
{
    bool beat = false;
    ir_ac_previous_ = ir_ac_current_;

    const int32_t dc = average_dc((uint32_t)sample);
    int32_t ac = sample - dc;
    if (ac > 32767) {
        ac = 32767;
    } else if (ac < -32768) {
        ac = -32768;
    }
    ir_ac_current_ = low_pass_fir((int16_t)ac);

    // 正向过零：上一拍交流从负到非负，且峰峰值落在脉搏幅度范围。
    if ((ir_ac_previous_ < 0) && (ir_ac_current_ >= 0)) {
        ir_ac_max_ = ir_ac_max_cycle_;
        ir_ac_min_ = ir_ac_min_cycle_;
        positive_edge_ = 1;
        negative_edge_ = 0;
        ir_ac_max_cycle_ = 0;
        const int16_t pp = (int16_t)(ir_ac_max_ - ir_ac_min_);
        if (pp > 20 && pp < 1000) {
            beat = true;
        }
    }

    if ((ir_ac_previous_ > 0) && (ir_ac_current_ <= 0)) {
        positive_edge_ = 0;
        negative_edge_ = 1;
        ir_ac_min_cycle_ = 0;
    }

    if (positive_edge_ && (ir_ac_current_ > ir_ac_previous_)) {
        ir_ac_max_cycle_ = ir_ac_current_;
    }
    if (negative_edge_ && (ir_ac_current_ < ir_ac_previous_)) {
        ir_ac_min_cycle_ = ir_ac_current_;
    }

    return beat;
}
