// PICO · 纯 I2C 扫描（MAX30102 / MAXREFDES117 硬件排障用）
//
// 只做两件事：扫总线 + 读 MAX30102 芯片 ID。不配置传感器、不读 FIFO、不点亮传感器 LED。
// （板载 LED1 只用作程序存活指示——软件 PWM 呼吸灯，和传感器无关。）
// 目的：当「找不到芯片 / 灯不亮」时，把问题锁在 I2C 物理层，排除算法和配置干扰。
// 扫描每 2 秒重复一次，方便一边动线一边看串口，定位接触不良。
//
// 接线：VIN→PICO 3.3V（MAXREFDES117 不要接 5V），GND 共地，
//       SDA→P1_6，SCL→P1_7（丝印 I2C0）。两板对插不必外加 I2C 上拉。
#include "mbed.h"
#include "USBSerial.h"
#include "pico_boot.h"

// I2C_SDA/I2C_SCL 是 Mbed 的 P1_6/P1_7。若改用 I2C1：I2C i2c(P3_4, P3_5)。
I2C i2c(I2C_SDA, I2C_SCL);

// 板载红灯呼吸灯：LED1=P2_4，Maxim 板载 LED **低电平点亮**（led=0 亮 / led=1 灭）。
//
// 为什么不用 Mbed 的 PwmOut：
//   Maxim 的 pwmout_init() 在 P2_4 上有两条会直接断言停机的路径 ——
//   ① `{P0_4,PWM_4},{P2_4,PWM_4},{P4_4,PWM_4}` 三个脚共用 PWM_4，
//      而 "找空闲 PT 实例" 的循环里 `MBED_ASSERT(pwm.pin == pin)` 不检查边界；
//   ② `pwmout_period_us()` 里有 `MBED_ASSERT(us <= SystemCoreClock/32)`。
//   一旦断言，程序停在 main 之前：USB 不枚举 → 收不到 BOOT → 免按键下载失效，看着像"变砖"。
//
// 这里改用**软件 PWM**：只写 GPIO，零断言路径，呼吸效果一样。
//   载波 20kHz（50us 一拍），50 级 → 400Hz 有效刷新，肉眼无频闪；
//   每 20ms 调一级亮度，50 级 × 20ms = 1s 渐亮 + 1s 渐暗 = 2s 一呼一吸。
DigitalOut led(LED1);

static const int LED_TICK_US    = 50;  // 软件 PWM 载波周期
static const int LED_STEPS      = 50;  // 亮度级数（也是占空比分母）
static const int BREATH_STEP_MS = 20;  // 每级停留时间 → 1000ms 单向渐变

static volatile int led_duty = 0;      // 当前亮灯级数 0..LED_STEPS（低电平点亮）
static volatile int led_cnt  = 0;      // 载波计数器
static Ticker led_pwm_ticker;
static Ticker led_breath_ticker;

static void led_pwm_tick()
{
    if (++led_cnt >= LED_STEPS) {
        led_cnt = 0;
    }
    led = (led_cnt < led_duty) ? 0 : 1;   // 0=亮 → 占空比越大越亮
}

static void led_breath_tick()
{
    static int dir = 1;
    int d = led_duty + dir;
    if (d >= LED_STEPS) { d = LED_STEPS; dir = -1; }
    else if (d <= 0)    { d = 0;          dir =  1; }
    led_duty = d;
}

DigitalIn btn(BUTTON1, PullUp);
// false：构造时不阻塞；必须再 connect()，否则电脑看不见 COM 口。
USBSerial usb(false);

static const int ADDR7 = 0x57;        // MAX30102 7 位地址
static const uint8_t PART_EXPECT = 0x15; // MAX30102 Part ID
static const uint8_t REG_PART_ID = 0xFF;
static const uint8_t REG_REV_ID = 0xFE;

// 返回 0=成功；-1=总线无 ACK；-2=ACK 但 Part ID 不对
static int probe_id(uint8_t *part, uint8_t *rev)
{
    char r = 0;
    char id = 0;

    // 与驱动 read_reg 同款：先写寄存器地址（repeated start），再读一字节。
    r = (char)REG_PART_ID;
    if (i2c.write(ADDR7 << 1, &r, 1, true) != 0 ||
        i2c.read(ADDR7 << 1, &id, 1) != 0) {
        return -1;
    }
    *part = (uint8_t)id;

    r = (char)REG_REV_ID;
    if (i2c.write(ADDR7 << 1, &r, 1, true) != 0 ||
        i2c.read(ADDR7 << 1, &id, 1) != 0) {
        *rev = 0;
    } else {
        *rev = (uint8_t)id;
    }
    return (*part == PART_EXPECT) ? 0 : -2;
}

static int scan_bus()
{
    int found = 0;
    usb.printf("SCAN...");
    for (int a = 0x08; a <= 0x77; a++) {
        char dummy = 0;
        // 必须真实读 1 字节探地址。空写(length=0)在 Mbed 上会直接返回 0，
        // 导致每个地址都被误判成有设备 —— SCAN 打出 0x08..0x77 全是假象。
        if (i2c.read(a << 1, &dummy, 1) == 0) {
            found++;
            // 正常总线上最多几个设备。地址异常多时只报数量，避免刷屏。
            // 真出现 >16 个 ACK，多半是探测假象或总线干扰，标 SUSPECT 提醒。
            if (found <= 16) {
                usb.printf(",0x%02X", a);
            } else if (found == 17) {
                usb.printf(",...(>16)");
            }
        }
    }
    if (found == 0) {
        usb.printf(",none\r\n");
    } else if (found > 16) {
        usb.printf(" [SUSPECT %d ACK - bus noise or false ACK]\r\n", found);
    } else {
        usb.printf("\r\n");
    }
    return found;
}

int main()
{
    uint8_t part = 0;
    uint8_t rev = 0;

    // 先把 USB 拉起来：这是免按键下载的前提。灯/其它外设放在它之后初始化，
    // 万一以后哪里出问题，串口还活着、还能收 BOOT 重烧，不会变成"砖"。
    i2c.frequency(100000);
    usb.connect();

    // 呼吸灯启动：先灭，再挂两个 Ticker（载波 + 亮度渐变）。
    // 用 attach_us 而不是 PwmOut，全程只写 GPIO。
    led = 1;
    led_breath_ticker.attach_us(&led_breath_tick, BREATH_STEP_MS * 1000);
    led_pwm_ticker.attach_us(&led_pwm_tick, LED_TICK_US);

    bool link_was_up = false;
    while (true) {
        pico_boot_poll_button(btn);
        pico_boot_poll_usb(usb);

        // Mbed 的 usb.printf 走阻塞 send()：主机 DTR 没拉时 _terminal_connected=false，
        // 数据不进发送缓冲且 write_op.wait() 会永久卡住。所以必须先确认 connected() 再打印。
        // DTR 由监视器拉高：platformio.ini 里需设 monitor_dtr=1（pio monitor 默认 DTR=0）。
        if (!usb.connected()) {
            link_was_up = false;
            ThisThread::sleep_for(200ms);
            continue;
        }

        if (!link_was_up) {
            usb.printf("PICO pure I2C scan, SDA=P1_6 SCL=P1_7, expect 0x57\r\n");
            link_was_up = true;
        }

        const int found = scan_bus();

        const int r = probe_id(&part, &rev);
        if (r == 0) {
            usb.printf("OK,PART=0x%02X,REV=0x%02X\r\n", part, rev);
            usb.printf("i2c+chip alive. LED stays off in this test (no sensor config).\r\n");
        } else if (r == -1) {
            // 交叉验证提示：扫到别的设备说明 PICO 的 I2C 口是好的，问题在 MAX30102 模块。
            if (found > 0) {
                usb.printf("I2C BUS OK (%d device seen) but MAX30102 @0x57 absent -> module/wiring fault\r\n",
                           found);
            } else {
                usb.printf("ERR,bus EMPTY: check VIN=3.3V / GND common / SDA,SCL / pull-up\r\n");
            }
        } else {
            usb.printf("ERR,PART=0x%02X expect 0x%02X: wrong chip or bad read\r\n",
                       part, PART_EXPECT);
        }
        usb.printf("-- rescan in 2s, wiggle wires now --\r\n");
        ThisThread::sleep_for(2000ms);
    }
}
