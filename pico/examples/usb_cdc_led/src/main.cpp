// USB CDC 控灯：串口发 1 亮、发 0 灭。发 BOOT 进下载。
#include "mbed.h"
#include "USBSerial.h"
#include "pico_boot.h"

// LED1 = RGB 红（P2_4）。Maxim 板为低电平点亮。
DigitalOut led(LED1);
DigitalIn btn(BUTTON1, PullUp);
// false：构造时不阻塞。必须再 connect()，否则电脑看不见 COM 口。
USBSerial usb(false);

static void poll_usb(USBSerial &usb)
{
    static char buf[24];
    static int n = 0;

    while (usb.readable()) {
        const int c = usb.getc();
        if (c < 0) {
            break;
        }

        if (c == '1') {
            led = 0; // 亮
            usb.printf("LED,1\r\n");
            continue;
        }
        if (c == '0') {
            led = 1; // 灭
            usb.printf("LED,0\r\n");
            continue;
        }
        if (c == '\r') {
            continue;
        }
        if (c == '\n' || n >= (int)sizeof(buf) - 1) {
            buf[n] = '\0';
            if (pico_is_boot_cmd(buf)) {
                usb.printf("BOOT\r\n");
                pico_enter_maintenance(&usb);
            }
            n = 0;
            continue;
        }
        buf[n++] = (char)c;
    }
}

int main()
{
    led = 1; // 上电先灭
    usb.connect();
    while (true) {
        pico_boot_poll_button(btn);
        if (usb.connected()) {
            poll_usb(usb);
        }
        ThisThread::sleep_for(10ms);
    }
}
