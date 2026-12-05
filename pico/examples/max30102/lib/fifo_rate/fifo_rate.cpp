#include "fifo_rate.h"
#include "max30102.h"

// 只用到这两个寄存器：FIFO 配置（平均点数）和 SpO2 配置（采样率，用来核对）。
// 地址直接取共享驱动的 ADDR7，避免两处硬编码 0x57。
static const uint8_t ADDR = Max30102::ADDR7 << 1;
static const uint8_t REG_FIFO_CONFIG = 0x08;
static const uint8_t REG_SPO2_CONFIG = 0x0A;
static const uint8_t REG_OVF_COUNTER = 0x05;

static bool write_reg(I2C &i2c, uint8_t reg, uint8_t val)
{
    char buf[2] = {(char)reg, (char)val};
    return i2c.write(ADDR, buf, 2) == 0;
}

static bool read_reg(I2C &i2c, uint8_t reg, uint8_t *val)
{
    char r = (char)reg;
    char d = 0;
    if (i2c.write(ADDR, &r, 1, true) != 0) {
        return false;
    }
    if (i2c.read(ADDR, &d, 1) != 0) {
        return false;
    }
    *val = (uint8_t)d;
    return true;
}

bool fifo_rate_set(I2C &i2c, int smp_ave_shift)
{
    if (smp_ave_shift < 0 || smp_ave_shift > 4) {
        return false;
    }

    // SMP_AVE 在 FIFO_CONFIG 的 bit7:5。低位保持原样：
    // bit4 FIFO_ROLLOVER_EN 是「写满回卷」，清掉它 FIFO 满了就停，波形会断。
    uint8_t cfg = 0;
    if (!read_reg(i2c, REG_FIFO_CONFIG, &cfg)) {
        return false;
    }
    const uint8_t want = (uint8_t)((cfg & 0x1F) | (uint8_t)(smp_ave_shift << 5));
    if (cfg != want && !write_reg(i2c, REG_FIFO_CONFIG, want)) {
        return false;
    }

    // 采样率 SPO2_SR 由驱动的 configure() 设成 100sps。FIFO 率 = 100sps / 2^SMP_AVE。
    // 万一有人改了驱动，这里先报错，别拿错速率当 100Hz 用。
    uint8_t spo2 = 0;
    if (!read_reg(i2c, REG_SPO2_CONFIG, &spo2)) {
        return false;
    }
    if (((spo2 >> 2) & 0x07) != 0x01) {
        return false;
    }

    // 回读确认真的写进去了
    uint8_t back = 0;
    if (!read_reg(i2c, REG_FIFO_CONFIG, &back)) {
        return false;
    }
    return ((back >> 5) & 0x07) == (uint8_t)smp_ave_shift;
}

bool fifo_ovf_read(I2C &i2c, uint8_t *out)
{
    if (out == nullptr) {
        return false;
    }
    return read_reg(i2c, REG_OVF_COUNTER, out);
}
