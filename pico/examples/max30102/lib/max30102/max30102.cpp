#include "max30102.h"

Max30102::Max30102(I2C &i2c) : _i2c(i2c) {}

bool Max30102::write_reg(uint8_t reg, uint8_t val)
{
    char buf[2] = {(char)reg, (char)val};
    return _i2c.write(ADDR, buf, 2) == 0;
}

bool Max30102::read_reg(uint8_t reg, uint8_t *val)
{
    char r = (char)reg;
    char d = 0;
    if (_i2c.write(ADDR, &r, 1, true) != 0) {
        return false;
    }
    if (_i2c.read(ADDR, &d, 1) != 0) {
        return false;
    }
    *val = (uint8_t)d;
    return true;
}

bool Max30102::read_n(uint8_t reg, char *buf, int n)
{
    char r = (char)reg;
    if (_i2c.write(ADDR, &r, 1, true) != 0) {
        return false;
    }
    return _i2c.read(ADDR, buf, n) == 0;
}

bool Max30102::bit_mask(uint8_t reg, uint8_t mask, uint8_t bits)
{
    uint8_t v = 0;
    if (!read_reg(reg, &v)) {
        return false;
    }
    return write_reg(reg, (uint8_t)((v & mask) | bits));
}

bool Max30102::clear_fifo()
{
    return write_reg(REG_FIFO_WR_PTR, 0) &&
           write_reg(REG_FIFO_RD_PTR, 0) &&
           write_reg(REG_OVF_COUNTER, 0);
}

bool Max30102::reset()
{
    if (!bit_mask(REG_MODE_CONFIG, 0xBF, 0x40)) {
        return false;
    }
    for (int i = 0; i < 100; i++) {
        uint8_t mode = 0;
        if (!read_reg(REG_MODE_CONFIG, &mode)) {
            return false;
        }
        if ((mode & 0x40) == 0) {
            return true;
        }
        ThisThread::sleep_for(1ms);
    }
    return false;
}

bool Max30102::read_ids(uint8_t *part, uint8_t *rev)
{
    return read_reg(REG_PART_ID, part) && read_reg(REG_REV_ID, rev);
}

bool Max30102::configure(uint8_t led_pa)
{
    if (!reset()) {
        return false;
    }
    // FIFO：4 点平均 + 写满回卷
    if (!bit_mask(REG_FIFO_CONFIG, (uint8_t)~0xE0, 0x40)) {
        return false;
    }
    if (!bit_mask(REG_FIFO_CONFIG, 0xEF, 0x10)) {
        return false;
    }
    // SpO2 模式（红光 + 红外）
    if (!bit_mask(REG_MODE_CONFIG, 0xF8, 0x03)) {
        return false;
    }
    // ADC 量程 4096nA、100sps、脉宽 411us（18bit）
    if (!bit_mask(REG_SPO2_CONFIG, 0x9F, 0x20)) {
        return false;
    }
    if (!bit_mask(REG_SPO2_CONFIG, 0xE3, 0x04)) {
        return false;
    }
    if (!bit_mask(REG_SPO2_CONFIG, 0xFC, 0x03)) {
        return false;
    }
    // LED 电流：寄存器每档约 0.2mA。心率测试用更大电流增强脉搏交流分量。
    if (!write_reg(REG_LED1_PA, led_pa) || !write_reg(REG_LED2_PA, led_pa)) {
        return false;
    }
    return clear_fifo();
}

int Max30102::drain_samples(uint32_t *ir, uint32_t *red, int max_n)
{
    uint8_t wr = 0;
    uint8_t rd = 0;
    if (!read_reg(REG_FIFO_WR_PTR, &wr) || !read_reg(REG_FIFO_RD_PTR, &rd)) {
        return -1;
    }
    wr &= 0x1F;
    rd &= 0x1F;
    int n = (int)((wr - rd) & 0x1F);
    if (n == 0) {
        return 0;
    }
    // 每组 6 字节：红光 3 + 红外 3
    char buf[6 * FIFO_DEPTH];
    if (!read_n(REG_FIFO_DATA, buf, n * 6)) {
        return -1;
    }
    uint32_t tmp_ir[FIFO_DEPTH];
    uint32_t tmp_red[FIFO_DEPTH];
    for (int i = 0; i < n; i++) {
        const char *p = buf + i * 6;
        tmp_red[i] = ((uint32_t)(p[0] & 0x03) << 16) |
                     ((uint32_t)(uint8_t)p[1] << 8) |
                     (uint8_t)p[2];
        tmp_ir[i] = ((uint32_t)(p[3] & 0x03) << 16) |
                    ((uint32_t)(uint8_t)p[4] << 8) |
                    (uint8_t)p[5];
    }
    if (ir && red && max_n > 0) {
        const int out_n = n < max_n ? n : max_n;
        const int start = n - out_n;
        for (int i = 0; i < out_n; i++) {
            ir[i] = tmp_ir[start + i];
            red[i] = tmp_red[start + i];
        }
    }
    return n;
}

int Max30102::drain_fifo(uint32_t *ir, uint32_t *red)
{
    uint32_t last_ir = 0;
    uint32_t last_red = 0;
    const int n = drain_samples(&last_ir, &last_red, 1);
    if (n > 0) {
        *ir = last_ir;
        *red = last_red;
    }
    return n;
}

bool Max30102::finger_on(uint32_t ir)
{
    return ir >= FINGER_IR_MIN;
}
