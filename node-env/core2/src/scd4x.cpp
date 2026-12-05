/**
 * M5Stack Unit CO2（Sensirion SCD40）极简 I2C 驱动 —— 见 scd4x.h 的说明。
 *
 * 只用到 M5Unified 的底层 I2C（M5.Ex_I2C），不加任何 lib_deps。
 * 事务序列刻意对齐 M5GFX 自己的 transactionWrite / transactionWriteRead：
 *   写命令           ：START + addr/W + 2 字节 + STOP
 *   读命令返回值     ：START + addr/W + 2 字节 + 重复起始 + addr/R + n 字节 + STOP
 * 读最后一个字节时 last_nack = true（主机回 NACK，符合数据手册的时序图）。
 */
#include "scd4x.h"

#ifndef NATIVE_SDL /* 仿真（native_sdl）下没有 I2C，整份留空 */

#include <M5Unified.h>
#include <cstdio>

namespace
{
constexpr uint8_t kAddr = 0x62;   /* Unit CO2 固定 I2C 地址 */
constexpr uint32_t kFreq = 100000; /* SCD4x 上限 100kHz */

constexpr uint16_t CMD_START_PERIODIC   = 0x21B1; /* 周期测量（5s 一帧） */
constexpr uint16_t CMD_STOP_PERIODIC    = 0x3F86;
constexpr uint16_t CMD_READ_MEASUREMENT = 0xEC05; /* 读 9 字节：CO2/T/RH 各 2 字节 + CRC */
constexpr uint16_t CMD_DATA_READY       = 0xE4B8; /* 读 3 字节 */
constexpr uint16_t CMD_SERIAL_NUMBER    = 0x3682; /* 读 9 字节 */
constexpr uint16_t CMD_GET_TEMP_OFFSET  = 0x2318; /* 读 3 字节：温度偏移 */
constexpr uint16_t CMD_SET_TEMP_OFFSET  = 0x241D; /* 写 3 字节：温度偏移（需 idle 状态） */
constexpr uint16_t CMD_GET_ALTITUDE     = 0x2322; /* 读 3 字节：海拔，米 */
constexpr uint16_t CMD_SET_ALTITUDE     = 0x2427; /* 写 3 字节：海拔（需 idle） */
constexpr uint16_t CMD_GET_ASC          = 0x2313; /* 读 3 字节：自动基线 0/1 */
constexpr uint16_t CMD_SET_ASC          = 0x2416; /* 写 3 字节：自动基线（需 idle） */
constexpr uint16_t CMD_FRC              = 0x362F; /* 写目标 ppm，等 400ms，再读修正量 */
constexpr uint16_t CMD_PERSIST          = 0x3615; /* 把偏移/海拔/ASC 存进 EEPROM，800ms */
constexpr uint16_t CMD_FACTORY_RESET    = 0x3632; /* 清掉校准，1200ms，之后要 reinit */
constexpr uint16_t CMD_REINIT           = 0x3646; /* 重新装载 EEPROM，20ms */

uint32_t s_reads = 0;
uint32_t s_errors = 0;
bool s_online = false;

/* 这些读命令只能在 idle 下做。测着的时候去读会被 NACK，所以开机空闲时存一份。 */
float s_off_c = 0.0f;
uint16_t s_alt_m = 0;
bool s_asc = false;
bool s_has_off = false;
bool s_has_alt = false;
bool s_has_asc = false;

/* CRC-8：poly 0x31 / init 0xFF / 不反转、不异或（SCD4x 数据手册 §3.4） */
uint8_t crc8(const uint8_t *data, size_t len)
{
    uint8_t crc = 0xFF;
    for (size_t i = 0; i < len; ++i)
    {
        crc ^= data[i];
        for (int bit = 0; bit < 8; ++bit)
        {
            crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x31) : (uint8_t)(crc << 1);
        }
    }
    return crc;
}

/* 只发命令，不取返回数据 */
bool send_cmd(uint16_t cmd)
{
    const uint8_t buf[2] = {(uint8_t)(cmd >> 8), (uint8_t)(cmd & 0xFF)};
    const bool ok = M5.Ex_I2C.start(kAddr, false, kFreq) && M5.Ex_I2C.write(buf, 2);
    M5.Ex_I2C.stop();
    return ok;
}

/* 发「命令 + 1 个 16bit 参数」：2 字节命令 + 2 字节参数 + 1 字节 CRC */
bool send_cmd_arg(uint16_t cmd, uint16_t arg)
{
    uint8_t buf[5];
    buf[0] = (uint8_t)(cmd >> 8);
    buf[1] = (uint8_t)(cmd & 0xFF);
    buf[2] = (uint8_t)(arg >> 8);
    buf[3] = (uint8_t)(arg & 0xFF);
    buf[4] = crc8(buf + 2, 2);
    const bool ok = M5.Ex_I2C.start(kAddr, false, kFreq) && M5.Ex_I2C.write(buf, 5);
    M5.Ex_I2C.stop();
    return ok;
}

/* 调用时传感器必须已经停在 idle。
   出厂偏移大约 4 ℃，芯片自己会减掉，这是 SCD40 自己发热的补偿。
   以前开机若看到偏移还在出厂值附近，会再加 6 ℃ 写进 EEPROM。
   Unit CO2 挂在线外，并不贴着 Core2 的屏和主板，多出来的 6 ℃ 会把温度打低；
   湿度是按修正后的温度重算的，温度被减多了，相对湿度就会被抬到 90% 附近。
   这里只认「出厂值 + 6」那一档（约 9~11.5 ℃），减回 6 ℃，写一次就不再动。 */
void undo_extra_temp_offset(void)
{
    static bool done = false;
    float off = 0.0f;

    if (done)
    {
        return;
    }
    if (!scd4x_get_temperature_offset(&off))
    {
        printf("[CO2] 读温度偏移失败\n");
        return;
    }
    done = true;
    /* 3.0~5.5 ℃ 再加 6 ℃ 的落点，两侧留一点量化误差 */
    if (off < 8.5f || off > 12.0f)
    {
        printf("[CO2] 温度偏移 %.2f ℃，保持不动\n", (double)off);
        return;
    }
    const float want = off - 6.0f;
    const uint16_t raw = (uint16_t)(want * 65536.0f / 175.0f + 0.5f);
    if (send_cmd_arg(CMD_SET_TEMP_OFFSET, raw))
    {
        delay(1); /* 该命令执行时间 1ms */
        printf("[CO2] 温度偏移 %.2f → %.2f ℃（撤掉以前多加的 6 ℃）\n",
               (double)off, (double)want);
    }
    else
    {
        printf("[CO2] 温度偏移写回失败，仍是 %.2f ℃\n", (double)off);
    }
}

/* 发命令 + 重复起始 + 读 n 字节 */
bool read_cmd(uint16_t cmd, uint8_t *out, size_t len)
{
    const uint8_t buf[2] = {(uint8_t)(cmd >> 8), (uint8_t)(cmd & 0xFF)};
    const bool ok = M5.Ex_I2C.start(kAddr, false, kFreq) &&
                    M5.Ex_I2C.write(buf, 2) &&
                    M5.Ex_I2C.restart(kAddr, true, kFreq) &&
                    M5.Ex_I2C.read(out, len);
    M5.Ex_I2C.stop();
    return ok;
}

/* 命令已经发过、执行时间也等完了，只读回结果（FRC 是这种时序） */
bool read_result(uint8_t *out, size_t len)
{
    const bool ok = M5.Ex_I2C.start(kAddr, true, kFreq) && M5.Ex_I2C.read(out, len);
    M5.Ex_I2C.stop();
    return ok;
}

bool read_word(uint16_t cmd, uint16_t *out)
{
    uint8_t buf[3];
    if (!read_cmd(cmd, buf, sizeof(buf)))
    {
        ++s_errors;
        return false;
    }
    if (crc8(buf, 2) != buf[2])
    {
        ++s_errors;
        return false;
    }
    if (out != nullptr)
    {
        *out = (uint16_t)((buf[0] << 8) | buf[1]);
    }
    return true;
}

/* 调用时传感器必须已经停在 idle */
void refresh_cal_cache(void)
{
    float off = 0.0f;
    uint16_t word = 0;

    if (scd4x_get_temperature_offset(&off))
    {
        s_off_c = off;
        s_has_off = true;
    }
    if (read_word(CMD_GET_ALTITUDE, &word))
    {
        s_alt_m = word;
        s_has_alt = true;
    }
    if (read_word(CMD_GET_ASC, &word))
    {
        s_asc = (word != 0);
        s_has_asc = true;
    }
}

bool stop_to_idle(void)
{
    if (!send_cmd(CMD_STOP_PERIODIC))
    {
        s_online = false;
        return false;
    }
    delay(500); /* stop_periodic_measurement 的执行时间 ≤500ms */
    return true;
}

bool start_periodic(void)
{
    s_online = send_cmd(CMD_START_PERIODIC);
    return s_online;
}

/* 偏移、海拔、ASC 开关要靠它才保证掉电还在。只能在 idle 下发，会再写一次 EEPROM。 */
bool persist_settings(void)
{
    if (!send_cmd(CMD_PERSIST))
    {
        return false;
    }
    delay(800);
    return true;
}
} /* namespace */

bool scd4x_begin(void)
{
    /* 上电后约 1s 内不应答，这里重试最多 12 次 × 100ms。
       顺带发一次 stop_periodic_measurement，把传感器拉到"空闲"这个已知状态
       （它掉电复位后本来就是空闲，这条命令只是兜底）。 */
    bool ack = false;
    for (int i = 0; i < 12 && !ack; ++i)
    {
        ack = send_cmd(CMD_STOP_PERIODIC);
        if (!ack)
        {
            delay(100);
        }
    }

    s_online = ack;
    if (!ack)
    {
        return false; /* 多半是没插好 / 线反了 / Port 选错 */
    }

    delay(500); /* stop_periodic_measurement 的执行时间 ≤500ms */
    undo_extra_temp_offset();
    refresh_cal_cache();
    s_online = send_cmd(CMD_START_PERIODIC);
    return s_online; /* 第一帧约 5s 后才就绪 */
}

bool scd4x_is_online(void) { return s_online; }

bool scd4x_probe(void)
{
    /* 就一次尝试：不在线时 send_cmd 直接 NACK 失败，立刻返回，
       不会像 scd4x_begin() 那样空转 1.2s 把界面卡住。 */
    if (!send_cmd(CMD_STOP_PERIODIC))
    {
        s_online = false;
        return false;
    }
    delay(500); /* stop_periodic_measurement 的执行时间 ≤500ms */
    undo_extra_temp_offset();
    refresh_cal_cache();
    s_online = send_cmd(CMD_START_PERIODIC);
    return s_online;
}

bool scd4x_data_ready(void)
{
    uint8_t buf[3];
    if (!read_cmd(CMD_DATA_READY, buf, sizeof(buf)))
    {
        ++s_errors;
        return false;
    }
    if (crc8(buf, 2) != buf[2])
    {
        ++s_errors;
        return false;
    }
    /* 低 11 bit 非 0 = 有新数据 */
    return ((uint16_t)((buf[0] << 8) | buf[1]) & 0x07FF) != 0;
}

bool scd4x_read(scd4x_sample_t *out)
{
    if (out == nullptr)
    {
        return false;
    }

    uint8_t buf[9];
    if (!read_cmd(CMD_READ_MEASUREMENT, buf, sizeof(buf)))
    {
        ++s_errors;
        return false;
    }
    if (crc8(buf + 0, 2) != buf[2] || crc8(buf + 3, 2) != buf[5] || crc8(buf + 6, 2) != buf[8])
    {
        ++s_errors;
        return false;
    }

    const uint16_t co2_raw = (uint16_t)((buf[0] << 8) | buf[1]);
    const uint16_t t_raw = (uint16_t)((buf[3] << 8) | buf[4]);
    const uint16_t rh_raw = (uint16_t)((buf[6] << 8) | buf[7]);

    out->co2_ppm = co2_raw;
    out->temp_c = -45.0f + 175.0f * (float)t_raw / 65536.0f;
    out->rh_pct = 100.0f * (float)rh_raw / 65536.0f;

    ++s_reads;
    return true;
}

bool scd4x_restart_measurement(void)
{
    if (!send_cmd(CMD_STOP_PERIODIC))
    {
        s_online = false;
        return false;
    }
    delay(500);
    s_online = send_cmd(CMD_START_PERIODIC);
    return s_online;
}

bool scd4x_get_serial(uint16_t *w0, uint16_t *w1, uint16_t *w2)
{
    uint8_t buf[9];
    if (!read_cmd(CMD_SERIAL_NUMBER, buf, sizeof(buf)))
    {
        ++s_errors;
        return false;
    }
    if (crc8(buf + 0, 2) != buf[2] || crc8(buf + 3, 2) != buf[5] || crc8(buf + 6, 2) != buf[8])
    {
        ++s_errors;
        return false;
    }
    if (w0 != nullptr) { *w0 = (uint16_t)((buf[0] << 8) | buf[1]); }
    if (w1 != nullptr) { *w1 = (uint16_t)((buf[3] << 8) | buf[4]); }
    if (w2 != nullptr) { *w2 = (uint16_t)((buf[6] << 8) | buf[7]); }
    return true;
}

uint32_t scd4x_read_count(void) { return s_reads; }
uint32_t scd4x_error_count(void) { return s_errors; }

/* ---- 温度偏移（0x2318 读 / 0x241D 写）----
 * 参数编码：T_offset = 值 * 175 / 65536，即 0xFFFF 对应 175 ℃。
 * 数据手册给的范围是 0 ~ 175 ℃，工程上没必要超过 20 ℃，超了当手误挡掉。 */
bool scd4x_get_temperature_offset(float *out_c)
{
    uint8_t buf[3];
    if (!read_cmd(CMD_GET_TEMP_OFFSET, buf, sizeof(buf)))
    {
        ++s_errors;
        return false;
    }
    if (crc8(buf, 2) != buf[2])
    {
        ++s_errors;
        return false;
    }
    if (out_c != nullptr)
    {
        *out_c = 175.0f * (float)(uint16_t)((buf[0] << 8) | buf[1]) / 65536.0f;
    }
    return true;
}

bool scd4x_set_temperature_offset(float offset_c)
{
    if (offset_c < 0.0f)
    {
        offset_c = 0.0f;
    }
    if (offset_c > 20.0f)
    {
        offset_c = 20.0f;
    }
    const uint16_t raw = (uint16_t)(offset_c * 65536.0f / 175.0f + 0.5f);

    /* 这条命令只能在 idle 状态执行（周期测量中会被 NACK） */
    if (!send_cmd(CMD_STOP_PERIODIC))
    {
        s_online = false;
        return false;
    }
    delay(500); /* stop_periodic_measurement 的执行时间 ≤500ms */

    const bool ok = send_cmd_arg(CMD_SET_TEMP_OFFSET, raw);
    delay(1); /* 该命令执行时间 1ms */
    if (ok)
    {
        refresh_cal_cache();
    }

    s_online = send_cmd(CMD_START_PERIODIC);
    return ok && s_online; /* 重启后第一帧又要等 ~5s */
}

void scd4x_get_calibration(scd4x_cal_t *out)
{
    if (out == nullptr)
    {
        return;
    }
    out->temp_offset_c = s_off_c;
    out->altitude_m = s_alt_m;
    out->asc_enabled = s_asc;
    out->has_offset = s_has_off;
    out->has_altitude = s_has_alt;
    out->has_asc = s_has_asc;
}

bool scd4x_set_asc_enabled(bool on)
{
    if (!stop_to_idle())
    {
        return false;
    }
    const bool ok = send_cmd_arg(CMD_SET_ASC, on ? 1 : 0);
    delay(1);
    const bool saved = ok && persist_settings();
    refresh_cal_cache();
    const bool started = start_periodic();
    return saved && started;
}

bool scd4x_set_altitude(uint16_t altitude_m)
{
    if (altitude_m > 5000)
    {
        altitude_m = 5000;
    }
    if (!stop_to_idle())
    {
        return false;
    }
    const bool ok = send_cmd_arg(CMD_SET_ALTITUDE, altitude_m);
    delay(1);
    const bool saved = ok && persist_settings();
    refresh_cal_cache();
    const bool started = start_periodic();
    return saved && started;
}

/* 必须正在周期测量，而且已经连续测满约 3 分钟。停过测量就要重新计时。
   返回字 0xFFFF = 失败；否则修正量 ppm = 返回字 - 0x8000，芯片以后每帧都加上它。 */
bool scd4x_force_recalibrate(uint16_t target_ppm, int16_t *correction_ppm)
{
    uint8_t buf[3];

    if (target_ppm < 400 || target_ppm > 2000 || !s_online)
    {
        return false;
    }
    if (!send_cmd_arg(CMD_FRC, target_ppm))
    {
        ++s_errors;
        return false;
    }
    delay(400);

    if (!read_result(buf, sizeof(buf)) || crc8(buf, 2) != buf[2])
    {
        ++s_errors;
        return false;
    }
    const uint16_t raw = (uint16_t)((buf[0] << 8) | buf[1]);
    if (raw == 0xFFFF)
    {
        return false;
    }
    if (correction_ppm != nullptr)
    {
        *correction_ppm = (int16_t)(raw - 0x8000);
    }
    return true;
}

bool scd4x_factory_reset(void)
{
    if (!stop_to_idle())
    {
        return false;
    }
    if (!send_cmd(CMD_FACTORY_RESET))
    {
        start_periodic();
        return false;
    }
    delay(1200);
    if (!send_cmd(CMD_REINIT))
    {
        start_periodic();
        return false;
    }
    delay(20);
    refresh_cal_cache();
    return start_periodic();
}

#endif /* !NATIVE_SDL */
