// MAX30102 I2C 冒烟：先扫总线、读芯片 ID，再配传感器、打 FIFO 原始值。
#include "mbed.h"
#include "USBSerial.h"
#include "pico_boot.h"
#include "i2c_scan.h"
#include "max30102.h"

// 接线：VIN→3.3V，GND 共地，SDA→P1_6，SCL→P1_7（丝印 I2C0）。
// 若改用 I2C1：把下面改成 I2C i2c(P3_4, P3_5)。
I2C i2c(I2C_SDA, I2C_SCL);
DigitalOut led(LED1);
DigitalIn btn(BUTTON1, PullUp);
// false：构造时不阻塞。必须再 connect()，否则电脑看不见 COM 口。
USBSerial usb(false);
Max30102 sensor(i2c);

// 0 = 只扫总线 + 读芯片 ID（先过这一关）；1 = 再配置并读 FIFO。
static const int RUN_FIFO = 1;

static bool probe_chip_id()
{
    uint8_t part = 0;
    uint8_t rev = 0;

    if (!sensor.read_ids(&part, &rev)) {
        usb.printf("ERR,I2C no ACK at 0x%02X\r\n", Max30102::ADDR7);
        return false;
    }
    if (part != Max30102::PART_ID_EXPECT) {
        usb.printf("ERR,PART=0x%02X, expect 0x%02X\r\n",
                   part, Max30102::PART_ID_EXPECT);
        return false;
    }
    usb.printf("OK,PART=0x%02X,REV=0x%02X\r\n", part, rev);
    return true;
}

int main()
{
    i2c.frequency(100000);
    usb.connect();

    bool usb_was_up = false;
    bool id_ok = false;
    bool fifo_ok = false;
    uint32_t ir = 0;
    uint32_t red = 0;

    while (true) {
        led = !led;
        pico_boot_poll_button(btn);

        if (!usb.connected()) {
            usb_was_up = false;
            ThisThread::sleep_for(200ms);
            continue;
        }

        pico_boot_poll_usb(usb);

        if (!usb_was_up) {
            usb.printf("PICO MAX30102 I2C test, SDA=P1_6 SCL=P1_7 ADDR=0x57\r\n");
            i2c_scan(i2c, usb);
            usb_was_up = true;
            id_ok = false;
            fifo_ok = false;
        }

        // 阶段 1：I2C 读芯片 ID。不通就不配传感器。
        if (!id_ok || !RUN_FIFO) {
            id_ok = probe_chip_id();
            if (!id_ok) {
                ThisThread::sleep_for(2000ms);
                i2c_scan(i2c, usb);
                continue;
            }
            if (!RUN_FIFO) {
                usb.printf("ID ok, set RUN_FIFO=1 to read samples\r\n");
            }
        }

        if (!RUN_FIFO) {
            ThisThread::sleep_for(2000ms);
            continue;
        }

        // 阶段 2：配置 + 读 FIFO。
        if (!fifo_ok) {
            if (!sensor.configure()) {
                usb.printf("ERR,config failed\r\n");
                id_ok = false;
                ThisThread::sleep_for(2000ms);
                continue;
            }
            fifo_ok = true;
            ThisThread::sleep_for(50ms);
            continue;
        }

        const int n = sensor.drain_fifo(&ir, &red);
        if (n < 0) {
            usb.printf("ERR,I2C FIFO read\r\n");
            id_ok = false;
            fifo_ok = false;
            ThisThread::sleep_for(500ms);
            continue;
        }

        usb.printf("MAX30102,IR=%lu,RED=%lu,N=%d,FINGER=%d\r\n",
                   (unsigned long)ir, (unsigned long)red, n,
                   Max30102::finger_on(ir) ? 1 : 0);
        ThisThread::sleep_for(200ms);
    }
}
