// 板载 RGB 闪红灯 + USB 串口。插上电脑即可看到 COM 口；发 BOOT 进下载。
#include "mbed.h"
#include "USBSerial.h"
#include "pico_boot.h"

// LED1 = RGB 红（P2_4）。Maxim 板一般为低电平点亮。
DigitalOut led(LED1);
DigitalIn btn(BUTTON1, PullUp);
// false：构造时不阻塞。必须再 connect()，否则不拉 D+，电脑看不见设备。
USBSerial usb(false);

int main()
{
    usb.connect();
    while (true) {
        pico_boot_poll_button(btn);
        if (usb.connected()) {
            pico_boot_poll_usb(usb);
            usb.printf("BLINK\r\n");
        }
        led = 0;//on
        ThisThread::sleep_for(300ms);
        led = 1;//off
        ThisThread::sleep_for(300ms);
    }
}
