// USB CDC 冒烟：闪灯 + 定时上报 + 把电脑发来的一行原样回显。
#include "mbed.h"
#include "USBSerial.h"
#include "pico_boot.h"

// LED1 = RGB 红（P2_4）。Maxim 板一般为低电平点亮。
DigitalOut led(LED1);
DigitalIn btn(BUTTON1, PullUp);
// false：构造时不阻塞。必须再 connect()，否则电脑看不见 COM 口。
USBSerial usb(false);

static void drain_and_echo()
{
    static char buf[80];
    static int n = 0;

    while (usb.readable()) {
        const int c = usb.getc();
        if (c < 0) {
            break;
        }
        if (c == '\r') {
            continue;
        }
        if (c == '\n' || n >= (int)sizeof(buf) - 1) {
            buf[n] = '\0';
            if (pico_is_boot_cmd(buf)) {
                usb.printf("BOOT\r\n");
                pico_enter_maintenance(&usb);
            } else if (n > 0) {
                usb.printf("ECHO,%s\r\n", buf);
            }
            n = 0;
            continue;
        }
        buf[n++] = (char)c;
    }
}

int main()
{
    usb.connect();
    while (true) {
        led = !led;
        pico_boot_poll_button(btn);
        if (usb.connected()) {
            drain_and_echo();
            usb.printf("PICO,HR=0,SPO2=0,OK=0\r\n");
        }
        ThisThread::sleep_for(500ms);
    }
}
