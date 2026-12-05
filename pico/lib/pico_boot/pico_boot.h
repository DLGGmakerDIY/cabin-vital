#ifndef PICO_BOOT_H
#define PICO_BOOT_H

#include "mbed.h"

class USBSerial;

// 软件进入工厂 MAINTENANCE：不必拔 USB、不必上电时按键。
void pico_enter_maintenance(USBSerial *usb = nullptr);

// 串口行是否为进引导命令（BOOT / MAINTENANCE / BOOTLOADER）。
bool pico_is_boot_cmd(const char *line);

// 每圈调用：按住板上按键约 1 秒则进 MAINTENANCE。
void pico_boot_poll_button(DigitalIn &btn);

// 每圈调用：收到 BOOT 则进 MAINTENANCE。
void pico_boot_poll_usb(USBSerial &usb);

#endif
