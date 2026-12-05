#ifndef HR_EST_H
#define HR_EST_H

#include <stdint.h>

// 按**真实时间**计时的心率估计。为什么不用 lib/heart_rate 那份，见 hr_est.cpp 顶部。
//
// 接口刻意做得很小：喂样点 + 每秒告诉它一次「实际收到多少样点/秒」。
// 共用方：firmware/pico/src（正式固件）、test/realtime_alldata、vital_signs。
class HrEst
{
public:
    HrEst() { reset(); }

    void reset();

    // 每送出一个样点调一次。送数速率不限，内部按实测速率换算时间。
    void feed(uint32_t ir);

    // 主循环每秒调一次：实测的「实际收到多少样点/秒」。
    // 丢掉的样点会被这个数一并吸收，读数不再有系统性偏差。
    void set_rate_hz(float hz);

    float rate_hz() const { return rate_hz_; }

    // 最近几次搏动间隔的中值（bpm）。0 = 还测不出来。
    float bpm() const;

    // 攒够 3 个有效间隔，读数才算稳。
    bool valid() const { return count_ >= 3; }

    // 累计检出多少次搏动（诊断用）
    int beat_count() const { return beats_; }

    // 取走「本拍发生过上升沿」这个标志（点灯用）。一次边沿只返回一次 true。
    bool takeEdge();

private:
    static const int HIST = 5;
    static const int MA_LEN = 4; // 4 点滑动平均，压高频噪声（见 .cpp）

    // 实测收到的样点速率（Hz）。reset() 不会动它 —— 这是实测值，跨复位要留着。
    float   rate_hz_ = 25.0f;
    int32_t dc_;            // IR 直流慢跟随
    bool    dc_init_;
    int32_t ac_ma_[MA_LEN]; // AC 的滑动平均
    int     ac_ma_idx_;
    int32_t ac_ma_sum_;
    int32_t env_max_;       // AC 包络
    int32_t env_min_;
    bool    above_;         // 当前在阈值上方
    bool    beat_edge_;     // 本拍上升沿，等 takeEdge() 取走
    int64_t t_us_;          // 虚拟时间轴（微秒），按实测速率推进
    int64_t last_beat_us_;
    float   hist_[HIST];    // 最近几个搏动间隔换算出的 bpm
    int     count_;
    int     idx_;
    int     beats_;
};

#endif
