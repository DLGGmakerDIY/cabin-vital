# firmware/pico · MAX32625PICO（P0）

firmware/pico/.pio/build/max32625pico/firmware.bin

PlatformIO + Mbed，板型 [max32625pico](https://docs.platformio.org/en/latest/boards/maxim32/max32625pico.html)。

## USB 能不能用 PIO 做？

能。芯片自带 Full-Speed USB Device；PIO 里用 Mbed 的 `USBSerial`，枚举成 **CDC 虚拟串口**，按 `protocol/usb_vital.md` 打出心率/血氧行。这就是插 Tab5 USB-A 时用的那路。

注意和出厂固件区分开：

| 固件 | USB 是什么 | 我们要不要 |
|------|------------|------------|
| 出厂 DAPLink | U 盘 + 调试 CDC + CMSIS-DAP | 只用来**烧录** |
| 本目录应用程序 | 自己的 CDC，打印 `PICO,HR=...` | **P0 要的** |

烧进应用程序后，DAPLink 盘会消失。**每个 PICO 程序都必须**用 [`lib/pico_boot`](./lib/pico_boot/) 接好两路进下载：串口一行 `BOOT`，或按住板载按键约 1 秒。不要漏掉，否则烧进去就再也下不了。细则见 [docs/07-工程结构.md](../../docs/07-工程结构.md)「PICO 程序必须能进下载」。

Mbed OS 6.10 以后，MAX32625 的 USB 在 ARMCC 上出过问题；PIO 默认 **GCC**，一般可用。若枚举失败，再钉旧版 Mbed 或查 [mbed-os#15237](https://github.com/ARMmbed/mbed-os/issues/15237)。

PIO 对本板**不支持调试**，靠 USB 打印和 LED。

## 踩坑：串口助手必须勾 DTR

本目录 CDC 程序都在 `usb.connected()` 为真时才打印、才收命令。Mbed 的 `USBSerial` 要主机拉高 **DTR** 才算 connected。

| | 说明 |
|--|------|
| 现象 | 设备管理器有 COM 口、灯在闪，串口助手里什么都没有 |
| 处理 | 助手里勾 **DTR**；有的软件还要再勾 **RTS** |
| 已测 | 2026-09-04，`blink` / `usb_cdc_led` 在 PC 串口助手上确认 |

`pio device monitor` 一般会自己拉 DTR，不必再勾。Tab5 做 Host 时固件里会拉 DTR，那边不用管这个勾选。

## 编译

在 `firmware/pico` 下：

```text
pio run
pio run -t upload
```

**编哪个程序看 `platformio.ini` 的 `[platformio] src_dir`**（PIO 的 `src_dir` 只能写在这里，不能按 env 分）：

| `src_dir` | 编出来的是什么 |
|-----------|----------------|
| `src` | P0 正式固件：每秒一行 `PICO,HR=..,SPO2=..,OK=..,FINGER=..,HR_OK=..,SPO2_OK=..` |
| `test/realtime_alldata` | 调试用实时原始波形流：每组 IR/RED 立刻发，给 Tab5 画脉搏波（**当前默认**） |

第一次（只做一次）：按住板上按键再插 USB，进 **MAINTENANCE** 盘。之后插着 USB 直接 `pio run -t upload` 即可：脚本自动给 COM 口发 `BOOT`，板子自己进 MAINTENANCE 并写入（**Windows / Mac 通用**，无需设 `upload_port`）。**2026-09-05 已在 Mac 上实测下载。**

## 正式固件 `src/main.cpp`

P0 正式固件已接 MAX30102 + `VitalSigns`，每秒经 USB CDC 发一行：

```text
PICO,HR=72,SPO2=98,OK=1,FINGER=1,HR_OK=1,SPO2_OK=1   // 两个都收敛
PICO,HR=71,SPO2=0,OK=0,FINGER=1,HR_OK=1,SPO2_OK=0    // 心率先稳，血氧还在攒（各报各的）
PICO,HR=0,SPO2=0,OK=0,FINGER=1,HR_OK=0,SPO2_OK=0     // 手指刚放上，都还没收敛
PICO,HR=0,SPO2=0,OK=0,FINGER=0,HR_OK=0,SPO2_OK=0     // 没戴
```

心率要攒 3 个搏动间隔、血氧要等 4 秒窗口填满后每秒重算一次（**首次有效就报**），
所以戴上去约 3~5 秒出数。链路已按 stickC+ 对齐（100Hz FIFO + `HrEst` + 血氧与搏动解耦，
2026-11-23 改）：老版本是 25Hz + Maxim 原生 `HeartRate` + 血氧「只在检到搏动时算、还要攒 5 次」，
实测心率约 10 秒、血氧约 6~8 秒才出数，比 stickC+ 慢一大截。字段含义见 `protocol/usb_vital.md`。

- I2C：SDA=P1_6，SCL=P1_7，MAX30102 地址 0x57。
- 红灯随脉搏闪烁。
- 若 I2C/FIFO 出错，自动回退重试；重试期间仍每 50ms 扫 `BOOT` 按键。

`platformio.ini` 已把 `examples/max30102/lib/` 加入 `lib_extra_dirs`，复用那里的 `max30102`、`heart_rate`、
`vital_signs`、`hr_est`、`fifo_rate` 库（后两个 2026-11-23 从 `test/realtime_alldata/` 提上来，正式固件也用）。

## 测试程序

板上短测试放 [examples/](./examples/README.md)，不要和 `src/` 正式程序混写。电脑听串口仍用仓库根目录的 `tools/`。源文件按职责拆（`main` 只调度，芯片 / 总线各自成文件；传感器先读芯片 ID），见 [docs/07-工程结构.md](../../docs/07-工程结构.md)。

另有一个**跨板联调**用的程序在 [test/realtime_alldata/](./test/realtime_alldata/)：不是独立 PIO 工程，靠上面那张 `src_dir` 表切进去，把 FIFO 里每组 IR/RED 以 100Hz 立刻发给 Tab5 画脉搏波。行尾每秒挂 `RX:<实测Hz> OVF:<FIFO溢出数>` 诊断字段，心率用 `hr_est.h` 的 `HrEst` 按**实测速率**换算时间（不受丢样影响）。见该目录的 [README.md](./test/realtime_alldata/README.md)。

**2026-09-04 已实测（Windows / PC 串口助手）：** `blink` 红灯闪、COM 口出 `BLINK`；`usb_cdc_led` 发 `1`/`0` 控灯。  
**2026-09-05 已实测：** Mac 插着 USB 下载；同一套 `usb_cdc_led` 经 Tab5 USB-A 转发控灯。  
**2026-09-07 已实测：** `max30102` 的 I2C 扫描、手按红外 FIFO、心率。  
**2026-09-16 已实测：** 心率约 10s 出 BPM；`test/spo2` 约 6s 出 SpO2；体征行经 Tab5 USB-A 日志和大屏显示。
