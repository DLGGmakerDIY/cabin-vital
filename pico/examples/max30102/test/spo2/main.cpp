// MAX30102 心率 + 血氧测试：I2C 通了之后，同时算 BPM 和 SpO2。
#include "mbed.h"
#include "USBSerial.h"
#include "pico_boot.h"
#include "i2c_scan.h"
#include "max30102.h"
#include "vital_signs.h"

// 接线：VIN→3.3V，GND 共地，SDA→P1_6，SCL→P1_7（丝印 I2C0）。
I2C i2c(I2C_SDA, I2C_SCL);
DigitalOut led(LED1);
DigitalIn btn(BUTTON1, PullUp);
USBSerial usb(false);
Max30102 sensor(i2c);
VitalSigns vital(Max30102::FIFO_HZ);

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

static void print_vitals(uint32_t ir, int n, bool finger, bool beat)
{
    const int bpm_i = (int)(vital.bpm() + 0.5f);
    const int spo2_i = (int)(vital.spo2() + 0.5f);
    usb.printf("VITAL,HR=%d,SPO2=%d,HR_VALID=%d,SPO2_VALID=%d,IR=%lu,N=%d,FINGER=%d,BEAT=%d\r\n",
               bpm_i, spo2_i,
               vital.valid_hr() ? 1 : 0,
               vital.valid_spo2() ? 1 : 0,
               (unsigned long)ir, n,
               finger ? 1 : 0, beat ? 1 : 0);
}

int main()
{
    i2c.frequency(100000);
    usb.connect();
    led = 1; // 灭

    bool usb_was_up = false;
    bool id_ok = false;
    bool fifo_ok = false;
    int quiet_loops = 0;
    int print_loops = 0;
    uint32_t ir_buf[Max30102::FIFO_DEPTH];
    uint32_t red_buf[Max30102::FIFO_DEPTH];
    uint32_t last_ir = 0;

    while (true) {
        pico_boot_poll_button(btn);

        if (!usb.connected()) {
            usb_was_up = false;
            ThisThread::sleep_for(20ms);
            continue;
        }

        pico_boot_poll_usb(usb);

        if (!usb_was_up) {
            usb.printf("PICO MAX30102 HR+SpO2 test, SDA=P1_6 SCL=P1_7 ADDR=0x57\r\n");
            i2c_scan(i2c, usb);
            usb_was_up = true;
            id_ok = false;
            fifo_ok = false;
            vital.reset();
        }

        if (!id_ok) {
            id_ok = probe_chip_id();
            if (!id_ok) {
                ThisThread::sleep_for(2000ms);
                i2c_scan(i2c, usb);
                continue;
            }
        }

        if (!fifo_ok) {
            if (!sensor.configure(Max30102::LED_PA_HR)) {
                usb.printf("ERR,config failed\r\n");
                id_ok = false;
                ThisThread::sleep_for(2000ms);
                continue;
            }
            fifo_ok = true;
            vital.reset();
            usb.printf("put finger on sensor, wait for BEAT=1\r\n");
            ThisThread::sleep_for(50ms);
            continue;
        }

        const int n = sensor.drain_samples(ir_buf, red_buf, Max30102::FIFO_DEPTH);
        if (n < 0) {
            usb.printf("ERR,I2C FIFO read\r\n");
            id_ok = false;
            fifo_ok = false;
            vital.reset();
            ThisThread::sleep_for(500ms);
            continue;
        }

        uint32_t ir = last_ir;
        bool beat = false;
        bool finger = Max30102::finger_on(ir);

        // 必须按时间顺序喂每一个样本，不能只拿最新值。
        for (int i = 0; i < n; i++) {
            ir = ir_buf[i];
            const uint32_t red = red_buf[i];
            finger = Max30102::finger_on(ir);
            if (!finger) {
                vital.reset();
                beat = false;
                continue;
            }
            if (vital.feed(ir, red)) {
                beat = true;
            }
        }
        if (n > 0) {
            last_ir = ir;
            finger = Max30102::finger_on(ir);
        }

        if (beat) {
            led = 0; // 亮一下表示检出脉搏
            quiet_loops = 0;
            print_vitals(ir, n, finger, true);
            print_loops = 0;
        } else {
            quiet_loops++;
            if (quiet_loops > 3) {
                led = 1;
            }
            print_loops++;
            // 约每 200ms 打一行；没手指时也打，方便看 IR。
            if (print_loops >= 10) {
                print_vitals(ir, n, finger, false);
                print_loops = 0;
            }
        }

        ThisThread::sleep_for(20ms);
    }
}
