#include "pico_boot.h"
#include "USBSerial.h"

// DAPLink 共享 RAM（见 DAPLink daplink_addr.h / settings.c）
static const uint32_t CFG_RAM = 0x20020000u;
static const uint32_t CFG_KEY = 0x6b766c64u; // 'kvld'

static bool eq_ignore_case(const char *a, const char *b)
{
    while (*a && *b) {
        char ca = (*a >= 'a' && *a <= 'z') ? (char)(*a - 32) : *a;
        char cb = (*b >= 'a' && *b <= 'z') ? (char)(*b - 32) : *b;
        if (ca != cb) {
            return false;
        }
        a++;
        b++;
    }
    return *a == 0 && *b == 0;
}

void pico_enter_maintenance(USBSerial *usb)
{
    if (usb) {
        usb->disconnect();
        // 断开后要给主机足够时间去识别"设备已拔出"，否则 DAPLink 重新枚举时
        // 主机可能还挂着旧的 USBSerial 实例，导致 MAINTENANCE 盘迟迟不出现。
        // 20ms 太短（实测常失败），给 150ms。
        wait_us(150000);
    }

    // DAPLink cfg_ram_t（packed，见 DAPLink source/daplink/settings/settings.c）：
    //   uint32 key;        // 偏移 0，'kvld' = 0x6B766C64
    //   uint16 size;       // 偏移 4，本结构有效字节数
    //   uint8  hold_in_bl; // 偏移 6，1=复位后留在 bootloader（出 MAINTENANCE 盘）
    // 写 size=7 是故意的：bootloader 的 config_init() 只 memcpy 前 size 字节，
    // 正好覆盖 key+size+hold_in_bl，其余字段（assert_file_name/disable_msd 等）
    // 不会被我们写脏。别"顺手"改成 sizeof，那样会把后续字段一起覆盖。
    volatile uint8_t *p = (volatile uint8_t *)CFG_RAM;
    p[0] = (uint8_t)(CFG_KEY);
    p[1] = (uint8_t)(CFG_KEY >> 8);
    p[2] = (uint8_t)(CFG_KEY >> 16);
    p[3] = (uint8_t)(CFG_KEY >> 24);
    p[4] = 7;  // size 低字节
    p[5] = 0;  // size 高字节
    p[6] = 1;  // hold_in_bl
    __DSB();
    __ISB();
    NVIC_SystemReset();
}

bool pico_is_boot_cmd(const char *line)
{
    if (!line || !line[0]) {
        return false;
    }
    return eq_ignore_case(line, "BOOT") ||
           eq_ignore_case(line, "MAINTENANCE") ||
           eq_ignore_case(line, "BOOTLOADER");
}

void pico_boot_poll_button(DigitalIn &btn)
{
    static Timer hold;
    static bool timing = false;

    if (btn.read() == 0) {
        if (!timing) {
            hold.reset();
            hold.start();
            timing = true;
        } else if (hold.elapsed_time() >= 800ms) {
            pico_enter_maintenance();
        }
    } else {
        timing = false;
        hold.stop();
    }
}

void pico_boot_poll_usb(USBSerial &usb)
{
    static char buf[24];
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
                // 绝不能在这里 usb.printf 回显：PC 端脚本发完 BOOT 会立刻关串口，
                // DTR 掉落后 USBSerial::write -> send() 会卡在 write_op.wait() 无限等。
                // 表现就是「收到了 BOOT 却从不进 MAINTENANCE，程序还卡死无输出」。
                n = 0;
                pico_enter_maintenance(&usb);
            }
            n = 0;
            continue;
        }
        buf[n++] = (char)c;
    }
}
