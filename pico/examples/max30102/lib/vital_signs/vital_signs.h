#ifndef VITAL_SIGNS_H
#define VITAL_SIGNS_H

#include <stdint.h>
#include <stdbool.h>
#include "hr_est.h"

// MAX30102 体征计算：心率（BPM）+ 血氧（SpO2）。
// 血氧基于 Maxim 算法，按 25Hz 有效采样率设计（100 点 = 4 秒）。
//
// 两个指标刻意解耦（2026-11-23 改，对齐 stickC+ 的出数时间）：
//   心率 —— HrEst，按实测收数速率换算时间；调用方喂多少 Hz 都行（建议满速）。
//   血氧 —— 每 sample_hz 个样点（= 1 秒）无条件重算一次，**不再等搏动检出**。
//           以前是「只在检出 beat 时才算 + 攒 5 次有效才认」，贴手指要 8 秒才出数，
//           而且检波一卡血氧就永远不收敛。
class VitalSigns {
public:
    explicit VitalSigns(int sample_hz);

    void reset();

    // 喂入一组红外/红光样本。返回 true 表示本拍检出一次脉搏。
    bool feed(uint32_t ir, uint32_t red);

    // 每秒调一次：告诉内部心率估计「实际收到多少样点/秒」（丢样会被它吸收）。
    void set_rate_hz(float hz) { hr_.set_rate_hz(hz); }

    // 最近一次有效心率，无效时返回 0。
    float bpm() const { return hr_.bpm(); }

    // 最近一次有效血氧（%），无效时返回 0。
    float spo2() const;

    // 心率是否已攒够 3 个有效间隔（HrEst 的判据，比 Maxim 的 4 个早一拍）。
    bool valid_hr() const { return hr_.valid(); }

    // 血氧是否已有有效读数。
    bool valid_spo2() const;

    // 手指是否贴上（与 Max30102 使用同一阈值）。
    static bool finger_on(uint32_t ir);

private:
    static const int BUFFER_SIZE = 100; // 25Hz * 4s
    static const int MA4_SIZE = 4;
    // 血氧平均次数。1 = 第一次算出的有效值就报（stickC+ 就是这个行为）；
    // 调大会更稳但出数更慢（每多一次要多等 1 秒）。
    static const int SPO2_AVG_N = 1;
    static const uint8_t uch_spo2_table[184];

    HrEst hr_;
    uint32_t ir_buffer_[BUFFER_SIZE];
    uint32_t red_buffer_[BUFFER_SIZE];
    int idx_;
    int sample_hz_;
    int spo2_tick_; // 距上次算血氧过了多少个样点

    float spo2_values_[SPO2_AVG_N];
    int spo2_idx_;
    int spo2_count_;

    // Maxim 血氧算法，只取 spo2 / spo2_valid（心率由 HrEst 负责，这里那一路算出来也不用）。
    void maxim_heart_rate_and_oxygen_saturation(uint32_t *ir_buf, int32_t len,
                                                 uint32_t *red_buf,
                                                 int32_t *spo2,
                                                 int8_t *spo2_valid);

    static void maxim_find_peaks(int32_t *locs, int32_t *npks, int32_t *x,
                                  int32_t size, int32_t min_height,
                                  int32_t min_distance, int32_t max_num);
    static void maxim_peaks_above_min_height(int32_t *locs, int32_t *npks,
                                              int32_t *x, int32_t size,
                                              int32_t min_height);
    static void maxim_remove_close_peaks(int32_t *locs, int32_t *npks,
                                          int32_t *x, int32_t min_distance);
    static void maxim_sort_ascend(int32_t *x, int32_t size);
    static void maxim_sort_indices_descend(int32_t *x, int32_t *indx,
                                            int32_t size);
};

#endif
