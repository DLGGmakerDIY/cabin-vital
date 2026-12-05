// PICO · 实时原始波形流（调试用）
//
// 把 MAX30102 FIFO 里的每一组 IR/RED 立刻经 USB CDC 发出去：一组一行，不聚合、不加延迟，
// 给 Tab5（test/tab5/USB/MAX30102drawUSB）或电脑串口画脉搏波形用。
// 正式固件 src/main.cpp 是「每秒一行体征」，那份不动；这份只做原始流。
//
// 协议（一行一组，'\n' 结尾；'#' 开头是说明行，接收端会忽略）：
//   IR:<红外> RED:<红光>                              每组样本
//   IR:<红外> RED:<红光> HR:<bpm> SPO2:<%> RX:<Hz> OVF:<n>   每秒往行尾挂一次
//     HR  —— 本侧按**实测收数速率**换算出来的心率（见 hr_est.h）
//     RX  —— 本侧实测的收数速率，单位 Hz（用来判断有没有在丢样）
//     OVF —— 芯片自报的 FIFO 溢出丢样次数（>0 就是真丢了）
//
// 接线：VIN→3.3V，GND 共地，SDA→P1_6，SCL→P1_7（丝印 I2C0）。
#include <stdio.h> // snprintf：组行不直接调 printf，省一次格式解析
#include <chrono>
#include "mbed.h"
#include "USBSerial.h"
#include "pico_boot.h"
#include "max30102.h"
#include "vital_signs.h"
#include "fifo_rate.h"
#include "hr_est.h"

// FIFO 输出率 = SPO2_SR(100sps) / 2^STREAM_SMP_AVE。
// 0 = 不平均 → 100Hz（默认，看波形用：一个心跳 100 个点）。
// 2 = 4 点平均 → 25Hz（和正式固件一致，噪声小，但波形发棱）。改这一个数就够。
#define STREAM_SMP_AVE 0
#define STREAM_FIFO_HZ (100 >> STREAM_SMP_AVE)

// 血氧算法 VitalSigns 按 25Hz 设计（100 点 = 4 秒）。抽 1/N 组喂它，等效采样率仍是 25Hz。
// 心率不跟它走：那份 HeartRate 把时间算成「样点数 ÷ 声明采样率」，一丢样就整体偏高，
// 换成 hr_est（按实测速率换算时间）。
#define VITAL_DECIM (STREAM_FIFO_HZ / Max30102::FIFO_HZ)

// 主循环轮询周期。100Hz 是 10ms 一组，2ms 转一圈余量足够，波形基本跟手。
// 睡法用 chrono（mbed 6 的 sleep_for 只认 chrono）：宏展开出来的整数不能直接当 `2ms` 用，
// 所以先做成一个 chrono 常量。
static constexpr int POLL_MS = 2;
static constexpr std::chrono::milliseconds POLL_TICK(POLL_MS);

I2C i2c(I2C_SDA, I2C_SCL);
DigitalOut led(LED1);
DigitalIn btn(BUTTON1, PullUp);
// false：构造时不阻塞。必须再 connect()，否则电脑看不见 COM 口。
USBSerial usb(false);
Max30102 sensor(i2c);
VitalSigns vital(Max30102::FIFO_HZ); // 只用来算血氧
HrEst      hr_est;                   // 心率：按实测收数速率换算时间
Timer      g_clk;                    // 给「实测收数速率」计时

static uint32_t ms_now()
{
    return (uint32_t)std::chrono::duration_cast<std::chrono::milliseconds>(
               g_clk.elapsed_time()).count();
}

// link 为假时不打印：USB 没接就只管采，别往没人收的口写。
static bool probe_chip_id(bool link)
{
    uint8_t part = 0;
    uint8_t rev = 0;

    if (!sensor.read_ids(&part, &rev)) {
        if (link) {
            usb.printf("ERR,I2C no ACK at 0x%02X\r\n", Max30102::ADDR7);
        }
        return false;
    }
    if (part != Max30102::PART_ID_EXPECT) {
        if (link) {
            usb.printf("ERR,PART=0x%02X, expect 0x%02X\r\n",
                       part, Max30102::PART_ID_EXPECT);
        }
        return false;
    }
    if (link) {
        usb.printf("#MAX30102 part=0x%02X rev=0x%02X, stream %dHz\r\n",
                   part, rev, STREAM_FIFO_HZ);
    }
    return true;
}

int main()
{
    i2c.frequency(100000);
    usb.connect();
    led = 1; // 灭
    g_clk.start();

    bool link_was_up = false;
    bool id_ok = false;
    bool fifo_ok = false;
    bool vital_dirty = false; // 算法缓冲里有没有东西（没手指时要清）
    int retry_ms = 0;
    int beat_led_ms = 0;
    int decim = 0;      // 抽样计数
    int vitals_cnt = 0; // 距上一行带体征的样本数
    int full_cnt = 0;   // FIFO 满的次数（满了就有样本被覆盖掉）
    uint32_t ir_buf[Max30102::FIFO_DEPTH];
    uint32_t red_buf[Max30102::FIFO_DEPTH];
    uint32_t last_ir = 0;
    char line[96];

    // 实测收数速率：每秒统计一次「真正从 FIFO 收到的样点个数 / 实际经过的毫秒」。
    // 它同时喂给 hr_est 当时间基准 —— 丢掉的样点会被这个数吸收，
    // 心率读数就不会再有「丢 10% 样点 → 高 10%」这种整体偏差。
    uint32_t rate_win_ms = ms_now();
    uint32_t rate_win_cnt = 0;
    uint32_t recv_cnt = 0;
    float recv_hz = 0.0f;
    uint8_t ovf_cnt = 0; // 芯片自报的 FIFO 溢出丢样次数

    while (true) {
        pico_boot_poll_button(btn);

        // 红灯随脉搏亮 100ms。放在循环开头按 POLL_MS 递减，
        // 免得"没样本就 continue"的那几圈把它一直点亮。
        if (beat_led_ms > 0) {
            beat_led_ms -= POLL_MS;
            if (beat_led_ms <= 0) {
                led = 1; // off
            }
        }

        // ---- 每秒实测一次收数速率 + 读一次 FIFO 溢出计数 ----
        {
            const uint32_t now = ms_now();
            if ((uint32_t)(now - rate_win_ms) >= 1000u) {
                const uint32_t dt = now - rate_win_ms;
                const float hz = (float)(recv_cnt - rate_win_cnt) * 1000.0f / (float)dt;
                recv_hz = (recv_hz <= 0.0f) ? hz : (recv_hz * 0.5f + hz * 0.5f);
                rate_win_ms = now;
                rate_win_cnt = recv_cnt;
                hr_est.set_rate_hz(recv_hz);

                uint8_t ovf = 0;
                if (fifo_ovf_read(i2c, &ovf)) {
                    ovf_cnt = ovf;
                }
            }
        }

        const bool link = usb.connected();
        if (link) {
            pico_boot_poll_usb(usb);
            if (!link_was_up) {
                usb.printf("#PICO realtime wave: IR/RED per sample @%dHz\r\n",
                           STREAM_FIFO_HZ);
                link_was_up = true;
            }
        } else {
            link_was_up = false;
        }

        // 分段等待，让每圈都能扫按键 / 回 BOOT。
        if (retry_ms > 0) {
            retry_ms -= POLL_MS;
            ThisThread::sleep_for(POLL_TICK);
            continue;
        }

        // 没连主机也照样采：插上时 FIFO 里就是刚采的数据，不是几十秒前的旧样本。
        if (!id_ok) {
            if (probe_chip_id(link)) {
                id_ok = true;
                fifo_ok = false;
            } else {
                retry_ms = 2000;
            }
            ThisThread::sleep_for(POLL_TICK);
            continue;
        }

        if (!fifo_ok) {
            // configure() 先按 25Hz 配好（复位/FIFO/量程/电流），再本地把平均清掉提速率。
            if (sensor.configure(Max30102::LED_PA_HR) &&
                fifo_rate_set(i2c, STREAM_SMP_AVE)) {
                fifo_ok = true;
                vital.reset();
                hr_est.reset();
                vital_dirty = false;
                ovf_cnt = 0;
                decim = 0;
                vitals_cnt = 0;
                rate_win_ms = ms_now();
                rate_win_cnt = recv_cnt;
                if (link) {
                    usb.printf("#stream on, %dHz\r\n", STREAM_FIFO_HZ);
                }
            } else {
                if (link) {
                    usb.printf("ERR,config failed\r\n");
                }
                id_ok = false;
                retry_ms = 2000;
            }
            ThisThread::sleep_for(POLL_TICK);
            continue;
        }

        const int n = sensor.drain_samples(ir_buf, red_buf, Max30102::FIFO_DEPTH);
        if (n < 0) {
            if (link) {
                usb.printf("ERR,I2C FIFO read\r\n");
            }
            id_ok = false;
            fifo_ok = false;
            vital_dirty = false;
            vital.reset();
            hr_est.reset();
            retry_ms = 500;
            ThisThread::sleep_for(POLL_TICK);
            continue;
        }
        if (n == 0) {
            // 没新样本，立刻再转一圈：不攒、不补点、不插值。
            ThisThread::sleep_for(POLL_TICK);
            continue;
        }
        recv_cnt += (uint32_t)n;

        if (n >= Max30102::FIFO_DEPTH - 1) {
            // 一次抽到将近满：中间没人收（USB 堵了），这一段波形已经缺了。
            // 真正的丢样计数看 OVF（芯片自己报的），这里只做个粗略告警。
            full_cnt++;
            if (link && full_cnt <= 8) {
                usb.printf("#WARN fifo nearly full, samples may be lost (#%d)\r\n", full_cnt);
            }
        }

        bool beat = false;
        for (int i = 0; i < n; i++) {
            const uint32_t ir = ir_buf[i];
            const uint32_t red = red_buf[i];
            last_ir = ir;
            const bool finger = Max30102::finger_on(ir);

            if (!finger) {
                // 手指拿开：算法缓冲清掉，别让旧值留着显示。
                if (vital_dirty) {
                    vital.reset();
                    hr_est.reset();
                    vital_dirty = false;
                }
                decim = 0;
            } else {
                vital_dirty = true;
                // 心率按满速喂：hr_est 用实测速率换算时间，喂多少 Hz 都不影响读数，
                // 100Hz 喂进去峰值定位反而更准（10ms 一个点 vs 40ms）。
                hr_est.feed(ir);

                if (++decim >= VITAL_DECIM) {
                    decim = 0;
                    if (vital.feed(ir, red)) {
                        beat = true;
                    }
                }
            }

            // 原始样本全发（没手指也发，就是一条贴近基线的平线，能看出通路是活的）。
            if (!link) {
                continue;
            }
            int len = snprintf(line, sizeof(line), "IR:%lu RED:%lu",
                               (unsigned long)ir, (unsigned long)red);
            if (len < 0) {
                continue;
            }
            if (++vitals_cnt >= STREAM_FIFO_HZ) {
                vitals_cnt = 0;
                if (finger && hr_est.valid()) {
                    len += snprintf(line + len, sizeof(line) - (size_t)len,
                                    " HR:%d", (int)(hr_est.bpm() + 0.5f));
                }
                if (finger && vital.valid_spo2()) {
                    len += snprintf(line + len, sizeof(line) - (size_t)len,
                                    " SPO2:%d", (int)(vital.spo2() + 0.5f));
                }
                // 诊断字段：本侧实测收数速率 + 芯片自报的 FIFO 溢出次数。
                // 和 Tab5 自己测的 rx 一对比就知道丢样发生在哪一段。
                len += snprintf(line + len, sizeof(line) - (size_t)len,
                                " RX:%d OVF:%u",
                                (int)(recv_hz + 0.5f), (unsigned)ovf_cnt);
            }
            if (len > 0) {
                usb.printf("%s\r\n", line);
            }
        }

        if (beat) {
            led = 0; // on
            beat_led_ms = 100;
        } else if (!Max30102::finger_on(last_ir)) {
            led = 1; // off
        }

        ThisThread::sleep_for(POLL_TICK);
    }
}
