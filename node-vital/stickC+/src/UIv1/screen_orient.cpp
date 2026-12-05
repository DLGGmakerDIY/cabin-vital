// screen_orient.cpp —— 屏向自适配（StickC Plus 板载 MPU6886 / M5.Imu）
//
// 人看着屏幕时，界面上沿要朝上、正对着人，不能朝地。
// 界面是按横屏（rotation 1，240x135）画的。横屏拿在手里时长边水平，重力落在
// 「竖屏 X 轴」上，所以只看 X：
//   X >  0.80 g → rotation 1（设计朝向，界面上沿对着人）
//   X < -0.80 g → rotation 3（设备在屏幕平面里转了 180°，画面也跟着转 180°）
//   两者对调则两个姿态都会倒着看。
// 轴与符号的依据：M5StickC / StickC Plus 上验证过的 Orient 库
//   (gist.github.com/stephancom/e1d567e4c4aba3f5c8f4cdc3851b758c)
//   whatLandscape() => accX > 0 ? 1 : 3，用的也是 MPU6886 原始轴。
// |X| <= 0.80（平放、斜靠、短边朝下）不改朝向；同一侧只设置一次，门限附近不来回翻。

#include <M5Unified.h>

#include "screen_orient.h"

namespace {

// X 轴正方向 = 设计朝向。上板后若「明明正放，画面却是倒的」，把它改成 -1.0f。
constexpr float kOrientSign = 1.0f;
// 越过 ±0.80 g 才算这条长边朝下。平放、斜靠、短边朝下都到不了。
constexpr float kTripG = 0.80f;
// 一阶低通，压手抖
constexpr float kLpf = 0.30f;
// 连续 4 次（约 0.4s）才翻一次
constexpr int kConfirm = 4;
// 采样周期
constexpr uint32_t kPeriodMs = 100;
// 界面逻辑尺寸（横屏）。旋转后若变成别的尺寸说明走到了竖屏，直接放弃这次翻转。
constexpr int kUiW = 240;
constexpr int kUiH = 135;

enum
{
    SIDE_NONE = 0,
    SIDE_POS, // 已经响应过 X >  0.80
    SIDE_NEG, // 已经响应过 X < -0.80
};

bool s_imuOk = false;
int s_latched = SIDE_NONE;
float s_lpf = 0.0f;
bool s_lpfOk = false;
int s_cnt = 0;
uint32_t s_lastMs = 0;

// 换屏向：先等 SPI 空（dmaBusy 是死等忙标志，粘住会卡住），再改 rotation。
// 改完核对宽高，别让界面 240x135 落到竖屏。
bool applyRotation(uint8_t rot)
{
    if (M5.Display.getRotation() == rot)
        return false;

    for (int i = 0; i < 50 && M5.Display.dmaBusy(); ++i)
        delay(1);

    M5.Display.setRotation(rot);
    if ((int)M5.Display.width() != kUiW || (int)M5.Display.height() != kUiH)
    {
        Serial.printf("[IMU] rotation %u gives %dx%d, UI is %dx%d -> back to %u\n",
                      (unsigned)rot, (int)M5.Display.width(), (int)M5.Display.height(),
                      kUiW, kUiH, (unsigned)UI_ROT_DESIGN);
        M5.Display.setRotation(UI_ROT_DESIGN);
        return false;
    }
    return true;
}

} // namespace

bool screenOrientBegin(void)
{
    s_imuOk = M5.Imu.isEnabled();
    if (!s_imuOk)
    {
        // M5Unified 0.1.6 只认 MPU6886 / SH200Q；Plus2 的 BMI270 走不到这里
        Serial.println("[IMU] no MPU6886, screen stays at design rotation");
        M5.Display.setRotation(UI_ROT_DESIGN);
        return false;
    }

    // 开机先读一次：已经倒着放就直接以倒放朝向开机，
    // 免得 splash 和主界面先倒着显示 0.4 秒。
    float ax = 0.0f, ay = 0.0f, az = 0.0f;
    if (M5.Imu.getAccel(&ax, &ay, &az))
    {
        Serial.printf("[IMU] boot accel X=%+.2fg Y=%+.2fg Z=%+.2fg (|X|>%.2fg decides side)\n",
                      ax, ay, az, kTripG);
        const float up = ax * kOrientSign;
        s_lpf = up;
        s_lpfOk = true;
        if (up > kTripG)
        {
            s_latched = SIDE_POS;
            applyRotation(UI_ROT_DESIGN);
        }
        else if (up < -kTripG)
        {
            s_latched = SIDE_NEG;
            applyRotation(UI_ROT_FLIPPED);
            Serial.println("[IMU] booted upside down -> rotation 3");
        }
        else
        {
            // 平放 / 斜靠 / 竖着放：保持设计朝向，等运行中转成横屏再判
            applyRotation(UI_ROT_DESIGN);
        }
    }
    else
    {
        Serial.println("[IMU] boot accel read failed, keep design rotation, follow later");
        applyRotation(UI_ROT_DESIGN);
    }

    Serial.println("[IMU] MPU6886 ok, flips 180 deg when the other long edge faces down");
    s_lastMs = millis();
    return true;
}

bool screenOrientPoll(void)
{
    if (!s_imuOk)
        return false;

    const uint32_t now = millis();
    if (now - s_lastMs < kPeriodMs)
        return false;
    s_lastMs = now;

    float ax = 0.0f, ay = 0.0f, az = 0.0f;
    static int fail = 0; // 连续读失败计数：静默失败最坑，每 ~5s 报一条
    if (!M5.Imu.getAccel(&ax, &ay, &az))
    {
        if (++fail % 50 == 1)
            Serial.printf("[IMU] accel read failed %d times, screen stays\n", fail);
        s_cnt = 0;
        return false;
    }
    if (fail != 0)
    {
        Serial.printf("[IMU] accel back (failed %d times)\n", fail);
        fail = 0;
    }

    const float v = ax * kOrientSign;
    if (!s_lpfOk)
    {
        s_lpf = v;
        s_lpfOk = true;
    }
    else
    {
        s_lpf += kLpf * (v - s_lpf);
    }

    // 中间地带不触发，也不解除已经锁住的那一侧，避免在门限附近来回翻
    int side = SIDE_NONE;
    if (s_lpf > kTripG)
        side = SIDE_POS;
    else if (s_lpf < -kTripG)
        side = SIDE_NEG;

    if (side == SIDE_NONE || side == s_latched)
    {
        s_cnt = 0;
        return false;
    }
    if (++s_cnt < kConfirm)
        return false;
    s_cnt = 0;

    // 正侧：上沿朝上。负侧：设备已转 180°，画面也转 180°，上沿仍朝上。
    const uint8_t rot = (side == SIDE_POS) ? UI_ROT_DESIGN : UI_ROT_FLIPPED;
    s_latched = side; // 先锁住，即使下面这次翻转被尺寸校验否掉也不再反复试
    if (!applyRotation(rot))
        return false;

    Serial.printf("[IMU] X %+.2fg -> rotation %u (%s)\n", s_lpf, (unsigned)rot,
                  side == SIDE_POS ? "normal" : "upside down");
    // 屏上还是旧朝向的像素，必须由调用方整帧重画
    return true;
}
