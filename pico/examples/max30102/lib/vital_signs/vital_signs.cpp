#include "vital_signs.h"
#include <string.h>

// SpO2 查找表：ratio * 100 → SpO2%。
const uint8_t VitalSigns::uch_spo2_table[184] = {
    95, 95, 95, 96, 96, 96, 97, 97, 97, 97, 97, 98, 98, 98, 98, 98,
    99, 99, 99, 99, 99, 99, 99, 99, 100, 100, 100, 100, 100, 100, 100, 100,
    100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 99, 99, 99, 99,
    99, 99, 99, 99, 98, 98, 98, 98, 98, 98, 97, 97, 97, 97, 96, 96,
    96, 96, 95, 95, 95, 94, 94, 94, 93, 93, 93, 92, 92, 92, 91, 91,
    90, 90, 89, 89, 89, 88, 88, 87, 87, 86, 86, 85, 85, 84, 84, 83,
    82, 82, 81, 81, 80, 80, 79, 78, 78, 77, 76, 76, 75, 74, 74, 73,
    72, 72, 71, 70, 69, 69, 68, 67, 66, 66, 65, 64, 63, 62, 62, 61,
    60, 59, 58, 57, 56, 56, 55, 54, 53, 52, 51, 50, 49, 48, 47, 46,
    45, 44, 43, 42, 41, 40, 39, 38, 37, 36, 35, 34, 33, 31, 30, 29,
    28, 27, 26, 25, 23, 22, 21, 20, 19, 17, 16, 15, 14, 12, 11, 10,
    9, 7, 6, 5, 3, 2, 1
};

VitalSigns::VitalSigns(int sample_hz)
    : idx_(0), sample_hz_(sample_hz), spo2_tick_(0),
      spo2_idx_(0), spo2_count_(0)
{
    // 内部心率估计默认按 25Hz 换算时间；调用方如果按别的速率喂，用它自己的实测值覆盖。
    hr_.set_rate_hz((float)sample_hz);
    reset();
}

void VitalSigns::reset()
{
    hr_.reset();
    memset(ir_buffer_, 0, sizeof(ir_buffer_));
    memset(red_buffer_, 0, sizeof(red_buffer_));
    idx_ = 0;
    spo2_tick_ = 0;
    spo2_idx_ = 0;
    spo2_count_ = 0;
    memset(spo2_values_, 0, sizeof(spo2_values_));
}

bool VitalSigns::feed(uint32_t ir, uint32_t red)
{
    // 顺序存入环形缓冲，保证 IR/RED 时间对齐。
    ir_buffer_[idx_] = ir;
    red_buffer_[idx_] = red;
    idx_ = (idx_ + 1) % BUFFER_SIZE;

    // 心率：每个样点都喂（HrEst 内部按实测速率换算时间）。
    hr_.feed(ir);

    // 血氧：按样点数定时重算，1 秒一次。以前是「检到 beat 才算」——
    // 检波一卡（贴手指直流阶跃、手指压得太轻）血氧就永远等不到，出数看着就很慢。
    if (sample_hz_ > 0 && ++spo2_tick_ >= sample_hz_) {
        spo2_tick_ = 0;
        int32_t spo2_value = 0;
        int8_t spo2_valid = 0;
        maxim_heart_rate_and_oxygen_saturation(ir_buffer_, BUFFER_SIZE,
                                                red_buffer_,
                                                &spo2_value, &spo2_valid);
        if (spo2_valid && spo2_value > 50 && spo2_value <= 100) {
            spo2_values_[spo2_idx_ % SPO2_AVG_N] = (float)spo2_value;
            spo2_idx_++;
            if (spo2_count_ < SPO2_AVG_N) {
                spo2_count_++;
            }
        }
    }

    return hr_.takeEdge();
}

float VitalSigns::spo2() const
{
    if (spo2_count_ == 0) {
        return 0.0f;
    }
    float sum = 0.0f;
    for (int i = 0; i < spo2_count_; i++) {
        sum += spo2_values_[i];
    }
    return sum / (float)spo2_count_;
}

bool VitalSigns::valid_spo2() const
{
    return spo2_count_ >= SPO2_AVG_N;
}

bool VitalSigns::finger_on(uint32_t ir)
{
    // 与 Max30102::FINGER_IR_MIN 保持一致。
    return ir >= 20000;
}

void VitalSigns::maxim_heart_rate_and_oxygen_saturation(
    uint32_t *ir_buf, int32_t len, uint32_t *red_buf,
    int32_t *spo2, int8_t *spo2_valid)
{
    *spo2 = -999;
    *spo2_valid = 0;

    if (len <= 0 || len > BUFFER_SIZE) {
        return;
    }

    // 1) 算 IR 直流均值并去直流、取反，便于用峰值检测找谷值。
    uint32_t ir_mean = 0;
    for (int32_t k = 0; k < len; k++) {
        ir_mean += ir_buf[k];
    }
    ir_mean /= (uint32_t)len;

    int32_t x[BUFFER_SIZE];
    for (int32_t k = 0; k < len && k < BUFFER_SIZE; k++) {
        x[k] = -1 * ((int32_t)ir_buf[k] - (int32_t)ir_mean);
    }

    // 2) 4 点滑动平均。
    for (int32_t k = 0; k < BUFFER_SIZE - MA4_SIZE; k++) {
        x[k] = (x[k] + x[k + 1] + x[k + 2] + x[k + 3]) / 4;
    }

    // 3) 计算阈值。
    int32_t th1 = 0;
    for (int32_t k = 0; k < BUFFER_SIZE; k++) {
        th1 += x[k];
    }
    th1 /= BUFFER_SIZE;
    if (th1 < 30) {
        th1 = 30;
    }
    if (th1 > 60) {
        th1 = 60;
    }

    int32_t ir_valley_locs[15];
    for (int k = 0; k < 15; k++) {
        ir_valley_locs[k] = 0;
    }

    // 4) 找谷值（已取反的信号中的峰值）。
    int32_t npks = 0;
    maxim_find_peaks(ir_valley_locs, &npks, x, BUFFER_SIZE, th1, 4, 15);

    // 5) 心率由外部 HeartRate 负责，这里仍计算以兼容原算法，但不使用。
    int32_t peak_interval_sum = 0;
    if (npks >= 2) {
        for (int32_t k = 1; k < npks; k++) {
            peak_interval_sum += (ir_valley_locs[k] - ir_valley_locs[k - 1]);
        }
        peak_interval_sum /= (npks - 1);
        // int32_t heart_rate = (sample_hz_ * 60) / peak_interval_sum;
        // hr_valid = 1;
    }

    // 6) 用 IR/RED 的 AC/DC 比计算 SpO2。
    int32_t y[BUFFER_SIZE];
    for (int32_t k = 0; k < len && k < BUFFER_SIZE; k++) {
        x[k] = (int32_t)ir_buf[k];
        y[k] = (int32_t)red_buf[k];
    }

    int32_t ratio[5];
    for (int k = 0; k < 5; k++) {
        ratio[k] = 0;
    }
    int32_t i_ratio_count = 0;

    for (int32_t k = 0; k < npks - 1; k++) {
        if (ir_valley_locs[k + 1] - ir_valley_locs[k] > 3) {
            int32_t y_dc_max = -16777216;
            int32_t x_dc_max = -16777216;
            int32_t y_dc_max_idx = 0;
            int32_t x_dc_max_idx = 0;

            for (int32_t i = ir_valley_locs[k]; i < ir_valley_locs[k + 1]; i++) {
                if (x[i] > x_dc_max) {
                    x_dc_max = x[i];
                    x_dc_max_idx = i;
                }
                if (y[i] > y_dc_max) {
                    y_dc_max = y[i];
                    y_dc_max_idx = i;
                }
            }

            // 红光 AC
            int32_t y_ac = (y[ir_valley_locs[k + 1]] - y[ir_valley_locs[k]]) *
                           (y_dc_max_idx - ir_valley_locs[k]);
            y_ac = y[ir_valley_locs[k]] + y_ac /
                   (ir_valley_locs[k + 1] - ir_valley_locs[k]);
            y_ac = y[y_dc_max_idx] - y_ac;

            // 红外 AC
            int32_t x_ac = (x[ir_valley_locs[k + 1]] - x[ir_valley_locs[k]]) *
                           (x_dc_max_idx - ir_valley_locs[k]);
            x_ac = x[ir_valley_locs[k]] + x_ac /
                   (ir_valley_locs[k + 1] - ir_valley_locs[k]);
            x_ac = x[x_dc_max_idx] - x_ac;

            int32_t nume = (y_ac * x_dc_max) >> 7;
            int32_t denom = (x_ac * y_dc_max) >> 7;
            if (denom > 0 && i_ratio_count < 5 && nume != 0) {
                ratio[i_ratio_count] = (nume * 100) / denom;
                i_ratio_count++;
            }
        }
    }

    // 7) 取中值抗噪。
    int32_t ratio_average = 0;
    if (i_ratio_count > 0) {
        maxim_sort_ascend(ratio, i_ratio_count);
        int32_t middle_idx = i_ratio_count / 2;
        if (middle_idx > 1) {
            ratio_average = (ratio[middle_idx - 1] + ratio[middle_idx]) / 2;
        } else {
            ratio_average = ratio[middle_idx];
        }
    }

    // 8) 查表得 SpO2。
    if (ratio_average > 2 && ratio_average < 184) {
        *spo2 = (int32_t)uch_spo2_table[ratio_average];
        *spo2_valid = 1;
    }
}

void VitalSigns::maxim_find_peaks(int32_t *locs, int32_t *npks, int32_t *x,
                                   int32_t size, int32_t min_height,
                                   int32_t min_distance, int32_t max_num)
{
    maxim_peaks_above_min_height(locs, npks, x, size, min_height);
    maxim_remove_close_peaks(locs, npks, x, min_distance);
    *npks = (*npks < max_num) ? *npks : max_num;
}

void VitalSigns::maxim_peaks_above_min_height(int32_t *locs, int32_t *npks,
                                                 int32_t *x, int32_t size,
                                                 int32_t min_height)
{
    int32_t i = 1;
    int32_t width;
    *npks = 0;

    while (i < size - 1) {
        if (x[i] > min_height && x[i] > x[i - 1]) {
            width = 1;
            while (i + width < size && x[i] == x[i + width]) {
                width++;
            }
            if (x[i] > x[i + width] && (*npks) < 15) {
                locs[(*npks)++] = i;
                i += width + 1;
            } else {
                i += width;
            }
        } else {
            i++;
        }
    }
}

void VitalSigns::maxim_remove_close_peaks(int32_t *locs, int32_t *npks,
                                           int32_t *x, int32_t min_distance)
{
    int32_t i, j;
    int32_t old_npks;
    int32_t dist;

    maxim_sort_indices_descend(x, locs, *npks);

    for (i = -1; i < *npks; i++) {
        old_npks = *npks;
        *npks = i + 1;
        for (j = i + 1; j < old_npks; j++) {
            dist = locs[j] - (i == -1 ? -1 : locs[i]);
            if (dist > min_distance || dist < -min_distance) {
                locs[(*npks)++] = locs[j];
            }
        }
    }

    maxim_sort_ascend(locs, *npks);
}

void VitalSigns::maxim_sort_ascend(int32_t *x, int32_t size)
{
    int32_t i, j, temp;
    for (i = 1; i < size; i++) {
        temp = x[i];
        for (j = i; j > 0 && temp < x[j - 1]; j--) {
            x[j] = x[j - 1];
        }
        x[j] = temp;
    }
}

void VitalSigns::maxim_sort_indices_descend(int32_t *x, int32_t *indx,
                                             int32_t size)
{
    int32_t i, j, temp;
    for (i = 1; i < size; i++) {
        temp = indx[i];
        for (j = i; j > 0 && x[temp] > x[indx[j - 1]]; j--) {
            indx[j] = indx[j - 1];
        }
        indx[j] = temp;
    }
}
