#ifndef MAX30102_H
#define MAX30102_H

#include "mbed.h"

// MAX30102：先读芯片 ID，再配置，再抽 FIFO。寄存器见数据手册。
class Max30102 {
public:
    static const int ADDR7 = 0x57;
    static const uint8_t PART_ID_EXPECT = 0x15;
    // 手指贴上后红外直流分量通常远高于此值（与 LED 电流有关）
    static const uint32_t FINGER_IR_MIN = 20000;
    // configure() 默认：100sps、平均 4 点 → FIFO 25Hz。脉搏算法按这个速率计时。
    static const int FIFO_HZ = 25;
    static const int FIFO_DEPTH = 32;
    static const uint8_t LED_PA_DEFAULT = 0x24; // 约 7.2mA，I2C 冒烟够用
    static const uint8_t LED_PA_HR = 0x3F;      // 约 12.6mA，参考板心率测试用

    explicit Max30102(I2C &i2c);

    // 阶段 1：只读 Part ID / Rev ID，验证 I2C 和芯片型号。
    bool read_ids(uint8_t *part, uint8_t *rev);

    // 阶段 2：复位、配 FIFO / SpO2 / LED。led_pa 为红光/红外电流寄存器值。
    bool configure(uint8_t led_pa = LED_PA_DEFAULT);

    // 排空 FIFO，latest 写入 ir/red。返回组数，负值表示总线失败。
    int drain_fifo(uint32_t *ir, uint32_t *red);

    // 排空 FIFO，最多 max_n 组写入 ir/red（取最新的）。返回实际组数，负值总线失败。
    int drain_samples(uint32_t *ir, uint32_t *red, int max_n);

    static bool finger_on(uint32_t ir);

private:
    static const int ADDR = ADDR7 << 1;

    static const uint8_t REG_FIFO_WR_PTR = 0x04;
    static const uint8_t REG_OVF_COUNTER = 0x05;
    static const uint8_t REG_FIFO_RD_PTR = 0x06;
    static const uint8_t REG_FIFO_DATA = 0x07;
    static const uint8_t REG_FIFO_CONFIG = 0x08;
    static const uint8_t REG_MODE_CONFIG = 0x09;
    static const uint8_t REG_SPO2_CONFIG = 0x0A;
    static const uint8_t REG_LED1_PA = 0x0C; // 红光
    static const uint8_t REG_LED2_PA = 0x0D; // 红外
    static const uint8_t REG_REV_ID = 0xFE;
    static const uint8_t REG_PART_ID = 0xFF;

    I2C &_i2c;

    bool write_reg(uint8_t reg, uint8_t val);
    bool read_reg(uint8_t reg, uint8_t *val);
    bool read_n(uint8_t reg, char *buf, int n);
    bool bit_mask(uint8_t reg, uint8_t mask, uint8_t bits);
    bool clear_fifo();
    bool reset();
};

#endif
