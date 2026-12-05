// P0：PICO 接 MAX30102，本地算心率/血氧，经 USB CDC 发给 Tab5。
// 协议见 protocol/usb_vital.md：PICO,HR=<bpm>,SPO2=<%>,OK=<0/1>,FINGER=<0/1>,HR_OK=<0/1>,SPO2_OK=<0/1>
//
// 五条约定，都是被现场坑出来的：
//   1. 采集不依赖 USB。能不能连上主机只决定「发不发」，不决定「采不采」。
//      原来一进主循环就先判 usb.connected()，连不上直接 continue —— 主机没开串口
//      （mbed 的 connected() 只看 DTR）时，configure() 永远不执行，MAX30102 的
//      LED 电流还是 0，灯不亮、一个样本都不采，看着就像程序根本没跑。
//   2. 每秒一行按 Timer 量出来的真实时间发。原来靠「主循环转一圈算 50ms」累加，
//      但一圈还要跑 I2C 事务和 printf 阻塞写，实际间隔 1.05~1.1 秒，不是 1 Hz。
//   3. 传感器故障/未接时也要发 OK=0 的行。一条不发的话，Tab5 那边只能落到「离线」，
//      和「USB 拔了」长得一模一样，排查时分不开。
//   4. ERR 行只在故障状态切换时打一次，而且只在有主机时打。
//   5. 采样率与算法链路对齐 stickC+（2026-11-23）：FIFO 提到 100Hz、心率用 HrEst
//      （首个样点即对齐直流、按实测速率换算时间）、血氧每 1 秒无条件重算一次。
//      之前是 25Hz + Maxim 原生 HeartRate（直流从 0 起、幅度窗吞拍）+ 血氧只在检到
//      搏动时算、还要攒 5 次有效 —— 贴手指要 8~10 秒才出数，比 stickC+ 慢一大截。
#include <stdio.h>
#include <chrono>
#include "mbed.h"
#include "USBSerial.h"
#include "pico_boot.h"
#include "max30102.h"
#include "vital_signs.h"
#include "hr_est.h"
#include "fifo_rate.h"

// 接线：VIN→3.3V，GND 共地，SDA→P1_6，SCL→P1_7（丝印 I2C0）。
I2C i2c(I2C_SDA, I2C_SCL);
DigitalOut led(LED1);
DigitalIn btn(BUTTON1, PullUp);
// false：构造时不阻塞。必须再 connect()，否则电脑看不见 COM 口。
USBSerial usb(false);
Max30102 sensor(i2c);
VitalSigns vital(Max30102::FIFO_HZ); // 血氧按 25Hz 有效速率算（下面 1/4 抽样后喂它）
HrEst      hr_est;                   // 心率：100Hz 满速喂，间隔按实测收数速率换算

// 上报周期。用 Timer 量真实时间，理由见文件头第 2 条。
static constexpr std::chrono::milliseconds REPORT_PERIOD(1000);

// 采样速率。configure() 默认是「100sps ÷ 4 点平均 = 25Hz」，启动时用 fifo_rate_set(0)
// 提到 100Hz —— 和 stickC+ 一致（那边 setFIFOAverage(1) 也是 100Hz）。
// 25Hz 一个心跳只有 25 个点，检波分辨率 40ms；100Hz 是 10ms，峰值定位准得多。
// 血氧算法仍按 25Hz 设计（100 点 = 4 秒），所以抽 1/4 喂 VitalSigns。
static const int  RAW_HZ      = 100;
static const int  ALGO_HZ     = Max30102::FIFO_HZ; // 25
static const int  VITAL_DECIM = RAW_HZ / ALGO_HZ;  // 4

// 主循环轮询周期。100Hz 是 10ms 一组，50ms 一圈约 5 组，FIFO 32 深够缓冲。
static constexpr int POLL_MS = 50;
static constexpr std::chrono::milliseconds POLL_TICK(POLL_MS);

// 实测收数速率的计时基准（Timer 比 chrono::steady_clock 在 mbed 6 上更省事）。
static Timer g_clk;
static uint32_t ms_now()
{
    return (uint32_t)std::chrono::duration_cast<std::chrono::milliseconds>(
               g_clk.elapsed_time()).count();
}


// 故障原因，只用来做「报过没报过」的比较。
enum {
    FAULT_NONE = 0,
    FAULT_NO_ACK,
    FAULT_PART,
    FAULT_CFG,
    FAULT_FIFO,
};

static int s_last_fault = -1; // -1 = 还没报过；恢复后回到 -1
static int s_last_finger = -1; // 上一行报出去的手指状态，-1 = 还没报过

// 上报一行。三个标志是三件事，别混：
//   FINGER=1  手指贴住了（红外直流过阈值），跟算没算出数无关；
//   HR_OK=1   心率已攒够 3 个搏动间隔（HrEst 判据，约 3 个心跳）；
//   SPO2_OK=1 血氧已算出至少 1 次有效值（4 秒窗口填满后每秒重算一次）。
// 心率、血氧**各自独立生效**：哪个先收敛就先报哪个，另一个填 0 等它。
// 老版本是「两个都齐才一起报」（AND），实测手指贴上去要空转 5 秒才跳出数，
// 明明心率早就稳了却被血氧拖着不发。
//
// OK 保留旧语义（两个都齐才 1），只为兼容只认四段的老接收端；
// 新接收端要看 HR_OK / SPO2_OK 才能分辨哪个字段是真的、哪个只是在等。
static void send_line(bool link, bool finger)
{
    if (!link) {
        return;
    }
    const bool hr_ok = finger && hr_est.valid();
    const bool spo2_ok = finger && vital.valid_spo2();
    // 协议规定未收敛的字段填 0，别把还在跳的数发出去。
    usb.printf("PICO,HR=%d,SPO2=%d,OK=%d,FINGER=%d,HR_OK=%d,SPO2_OK=%d\r\n",
               hr_ok ? (int)(hr_est.bpm() + 0.5f) : 0,
               spo2_ok ? (int)(vital.spo2() + 0.5f) : 0,
               (hr_ok && spo2_ok) ? 1 : 0,
               finger ? 1 : 0,
               hr_ok ? 1 : 0,
               spo2_ok ? 1 : 0);
}

static void report_fault(int f, uint8_t part = 0)
{
    if (f == s_last_fault) {
        return;
    }
    s_last_fault = f;
    // 没主机就不写。写不出去，还可能白等一次 USB 端点。
    if (!usb.connected()) {
        return;
    }
    switch (f) {
    case FAULT_NO_ACK:
        usb.printf("ERR,I2C no ACK at 0x%02X\r\n", Max30102::ADDR7);
        break;
    case FAULT_PART:
        usb.printf("ERR,PART=0x%02X, expect 0x%02X\r\n", part, Max30102::PART_ID_EXPECT);
        break;
    case FAULT_CFG:
        usb.printf("ERR,config failed\r\n");
        break;
    case FAULT_FIFO:
        usb.printf("ERR,I2C FIFO read\r\n");
        break;
    default:
        break;
    }
}

// 故障恢复后清掉，这样下次再坏还能报一条。
static void clear_fault()
{
    s_last_fault = -1;
}

// 读 Part ID / Rev ID。成功返回 FAULT_NONE，失败把原因带回去，由调用方决定怎么报。
static int probe_chip_id(uint8_t *bad_part)
{
    uint8_t part = 0;
    uint8_t rev = 0;

    if (!sensor.read_ids(&part, &rev)) {
        return FAULT_NO_ACK;
    }
    if (part != Max30102::PART_ID_EXPECT) {
        *bad_part = part;
        return FAULT_PART;
    }
    return FAULT_NONE;
}

int main()
{
    i2c.frequency(100000);
    usb.connect();
    led = 1; // 灭

    // 上电闪两下。后面 LED 只在检出脉搏时亮 100ms，没手指时一直灭着，
    // 没法拿来判断「程序到底跑没跑」。这两下就是启动标志。
    for (int i = 0; i < 2; i++) {
        led = 0; // on
        ThisThread::sleep_for(80ms);
        led = 1; // off
        ThisThread::sleep_for(120ms);
    }

    bool usb_was_up = false;
    bool id_ok = false;
    bool fifo_ok = false;
    int retry_ms = 0;
    int beat_led_ms = 0;
    int decim = 0;            // 血氧抽样计数（1/4 喂 VitalSigns）
    bool vital_dirty = false; // 血氧缓冲里有没有东西（离手时要清）
    uint32_t ir_buf[Max30102::FIFO_DEPTH];
    uint32_t red_buf[Max30102::FIFO_DEPTH];
    uint32_t last_ir = 0;

    // 实测收数速率：每秒统计「真正从 FIFO 收到的样点 / 实际经过的毫秒」，喂给 hr_est
    // 当时间基准。丢掉的样点被这个数吸收，心率读数不会整体偏高。
    uint32_t rate_win_ms = 0;
    uint32_t rate_win_cnt = 0;
    uint32_t recv_cnt = 0;
    float recv_hz = 0.0f; // 每秒更新一次，0 = 还没测出来

    Timer report_clk;
    g_clk.start();
    report_clk.start();
    rate_win_ms = ms_now();

    while (true) {
        pico_boot_poll_button(btn);

        // USB 只当输出开关：连不连都往下走，采集不能停。
        const bool link = usb.connected();
        if (link) {
            pico_boot_poll_usb(usb);
            if (!usb_was_up) {
            usb.printf("PICO vital monitor started\r\n");
            usb_was_up = true;
            clear_fault(); // 刚连上，把上一个故障重报一次
            s_last_finger = -1; // 重连后第一拍就把手指状态发出去
            report_clk.reset();
            }
        } else {
            usb_was_up = false;
        }

        // ---- 每秒实测一次收数速率 ----
        {
            const uint32_t now = ms_now();
            if ((uint32_t)(now - rate_win_ms) >= 1000u) {
                const uint32_t dt = now - rate_win_ms;
                const float hz = (float)(recv_cnt - rate_win_cnt) * 1000.0f / (float)dt;
                recv_hz = (recv_hz <= 0.0f) ? hz : (recv_hz * 0.5f + hz * 0.5f);
                rate_win_ms = now;
                rate_win_cnt = recv_cnt;
                hr_est.set_rate_hz(recv_hz);
            }
        }

        // FIFO 没跑起来时不给手指状态背书，否则 I2C 断开后 last_ir 冻在旧值，
        // 界面会一直挂着「已佩戴」但没有数。
        const bool finger_now = fifo_ok && Max30102::finger_on(last_ir);

        // 手指状态一变就立刻发一行，不等下一秒：
        // 贴上去到界面变成「已佩戴」不该有一秒的延迟。
        if (link && (int)finger_now != s_last_finger) {
            s_last_finger = (int)finger_now;
            send_line(true, finger_now);
            report_clk.reset();
        }

        // 每秒一行，放在所有 continue 之前：传感器没接、I2C 报错、FIFO 空的时候
        // 也要让 Tab5 收到 OK=0 / FINGER=0，它才会落到「离线」而不是一直挂着上一拍。
        if (report_clk.elapsed_time() >= REPORT_PERIOD) {
            report_clk.reset();
            s_last_finger = (int)finger_now;
            send_line(link, finger_now);
        }

        // 分段等待，让每圈都能扫按键。
        if (retry_ms > 0) {
            retry_ms -= POLL_MS;
            ThisThread::sleep_for(POLL_TICK);
            continue;
        }

        if (!id_ok) {
            uint8_t bad_part = 0;
            const int f = probe_chip_id(&bad_part);
            if (f == FAULT_NONE) {
                id_ok = true;
                fifo_ok = false;
                clear_fault();
            } else {
                report_fault(f, bad_part);
                retry_ms = 2000;
            }
            ThisThread::sleep_for(POLL_TICK);
            continue;
        }

        if (!fifo_ok) {
            // configure() 先按 25Hz 配好（复位 / FIFO / 量程 / 电流），再用
            // fifo_rate_set(0) 把 4 点平均清掉提到 100Hz —— 顺序不能反，configure 会复位芯片。
            if (sensor.configure(Max30102::LED_PA_HR) && fifo_rate_set(i2c, 0)) {
                fifo_ok = true;
                vital.reset();
                hr_est.reset();
                vital_dirty = false;
                decim = 0;
                // 先按已知速率起个头，第一秒的实测值出来后再覆盖。
                hr_est.set_rate_hz((float)RAW_HZ);
                recv_hz = 0.0f;
                rate_win_ms = ms_now();
                rate_win_cnt = recv_cnt;
            } else {
                report_fault(FAULT_CFG);
                id_ok = false;
                retry_ms = 2000;
            }
            ThisThread::sleep_for(POLL_TICK);
            continue;
        }

        const int n = sensor.drain_samples(ir_buf, red_buf, Max30102::FIFO_DEPTH);
        if (n < 0) {
            report_fault(FAULT_FIFO);
            id_ok = false;
            fifo_ok = false;
            vital.reset();
            hr_est.reset();
            vital_dirty = false;
            retry_ms = 500;
            ThisThread::sleep_for(POLL_TICK);
            continue;
        }
        recv_cnt += (uint32_t)n;

        bool beat = false;
        for (int i = 0; i < n; i++) {
            const uint32_t ir = ir_buf[i];
            const uint32_t red = red_buf[i];
            last_ir = ir;
            if (!Max30102::finger_on(ir)) {
                // 离手：算法缓冲清一次就够，不要每个样点都 reset。
                if (vital_dirty) {
                    vital.reset();
                    hr_est.reset();
                    vital_dirty = false;
                }
                decim = 0;
                continue;
            }
            vital_dirty = true;

            // 心率：100Hz 满速喂（10ms 一个点，峰值定得准）。
            hr_est.feed(ir);
            if (hr_est.takeEdge()) {
                beat = true;
            }

            // 血氧：抽 1/4 回 25Hz，维持 100 点（4 秒）窗口，内部每秒重算一次。
            if (++decim >= VITAL_DECIM) {
                decim = 0;
                vital.feed(ir, red); // 返回值是它内部那份 HrEst 的边沿，这里不用
            }
        }

        // 检出一次脉搏就闪红灯 100ms；没手指时熄灭。
        if (beat) {
            led = 0; // on
            beat_led_ms = 100;
        } else if (beat_led_ms > 0) {
            beat_led_ms -= POLL_MS;
            if (beat_led_ms <= 0) {
                led = 1; // off
            }
        } else if (!Max30102::finger_on(last_ir)) {
            led = 1; // off
        }

        ThisThread::sleep_for(POLL_TICK);
    }
}
