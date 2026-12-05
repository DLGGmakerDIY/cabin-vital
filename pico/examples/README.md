# 测试程序放哪

按「跑在什么上面」分，不要堆到根目录或 `src/` 里和正式固件搅在一起。

| 类型 | 目录 | 例子 |
|------|------|------|
| **烧到某块板上的冒烟程序** | `firmware/<板>/examples/` | PICO：USB CDC、I2C 扫描、MAX30102 原始值；Tab5：USB Host 收一行就显示 |
| **电脑上跑的脚本** | `tools/` | `listen_pico.py` 听串口 |
| **不烧板的解析/协议自测** | 根目录 `tests/`（需要时再建模） | 解析 `PICO,HR=72,...` 是否合法 |

写例子时按职责分文件：`main.cpp` 只做 USB / 灯 / 按键和阶段调度；芯片驱动、总线扫描各自成对 `.h` / `.cpp`。传感器先读芯片 ID，通了再配置、再读数。细则见 [docs/07-工程结构.md](../../../docs/07-工程结构.md)「源文件怎么拆」，样例 [max30102](./max30102/)。

P0 先用 **`firmware/pico/examples/`**。已有：

- [blink](./blink/)：板载 RGB 红灯闪烁 + USB 打 `BLINK`。**2026-09-04 点灯 / 串口已通；09-05 Mac 下载已通。**
- [usb_cdc](./usb_cdc/)：USB 虚拟串口 + 协议占位行（先插电脑测）。**2026-09-04 电脑串口已实测。** 下载方式已与 blink 对齐。
- [usb_cdc_led](./usb_cdc_led/)：USB 串口发 `1` 亮灯、发 `0` 灭灯。**2026-09-04 电脑串口助手已通；09-05 经 Tab5 转发已通。**
- [max30102](./max30102/)：驱动在 `lib/`，测试在 `test/`。`platformio.ini` 里改 `src_dir` 切换 `I2Cscan` / `heartrate` / `spo2`。**09-07 I2C/手按/心率已通；09-16 心率约 10s、血氧约 6s 已实测。**

各例子下载方式一致（Windows / Mac 通用）：第一次按住按键再插 USB 进 MAINTENANCE 盘；之后插着 USB 直接 `pio run -t upload`，脚本自动发 `BOOT` 进 MAINTENANCE，无需设盘符。**Mac 认 `/Volumes/MAINTENANCE`，2026-09-05 已实测。** **每个新程序都要接 `pico_boot`**：主循环扫按键长按、串口收 `BOOT`，见 [07-工程结构.md](../../../docs/07-工程结构.md)「PICO 程序必须能进下载」。

`firmware/pico/src/main.cpp` 是 P0 正式固件，已接 MAX30102 发真实 `PICO,HR=...,SPO2=...,OK=...`；日常快速验证 / 调 USB 仍可用 `examples/usb_cdc`。

不要写在：`docs/`、`hardware/`、`protocol/`（那些不是程序）。P1 的网关/节点测试同样放在对应 `firmware/*/examples/`，不要和 PICO 混目录。
