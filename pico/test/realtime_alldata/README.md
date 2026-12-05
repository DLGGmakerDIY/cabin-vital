# test/realtime_alldata · 实时原始波形流（调试用）

把 MAX30102 FIFO 里的每一组 IR/RED **立刻**经 USB CDC 发出去：一组一行、不聚合、不加延迟。
给 Tab5 的 [`test/tab5/USB/MAX30102drawUSB`](../../../../PIO/ESP32P4_PIO/test/tab5/USB/MAX30102drawUSB/)
（USB-A Host）或电脑串口助手画脉搏波形用。

和正式固件的区别：`firmware/pico/src/main.cpp` 每秒只发一行体征，原始波形全丢了；这份只做原始流。

## 编译 / 烧录

本目录**不是独立工程**，由 `firmware/pico/platformio.ini` 的 `[platformio] src_dir` 选中：

```text
cd firmware/pico
pio run
pio run -t upload
```

- 当前 `src_dir = test/realtime_alldata`，所以上面两条就是编译 / 烧这个程序。
- 要回到正式固件：把 `platformio.ini` 里 `src_dir` 改回 `src`。
- **每个 PICO 程序都必须能进下载**：这份已接 [`lib/pico_boot`](../../lib/pico_boot/)——
  串口发一行 `BOOT`，或按住板载按键约 0.8 秒，都能回到 MAINTENANCE。

## 输出格式

一行一组，`\n` 结尾；`#` 开头是说明行，接收端忽略：

```text
#MAX30102 part=0x15 rev=0x03, stream 100Hz
IR:48213 RED:39502
IR:48520 RED:39887
IR:48520 RED:39887 HR:72 SPO2:98 RX:100 OVF:0   // 每秒往行尾挂一次体征，有有效值才挂
ERR,I2C no ACK at 0x57             // 出错才出现，正常流里没有
```

- **没手指也照发**：就是一条贴近基线的平线，能一眼看出通路是活的。
- 采样率 = `SPO2_SR(100sps) / 2^SMP_AVE`。这里 `SMP_AVE=0` → **100Hz**，一个心跳 100 个点，
  波形才看得清。改 `main.cpp` 的 `STREAM_SMP_AVE` 即可（正式固件 2026-11-23 起也是 100Hz）。
- 体征算法 `VitalSigns` 按 25Hz 设计，所以每 4 组抽 1 组喂它，等效采样率还是 25Hz，
  波形流和心率/血氧互不影响。
- 行尾 `RX:` / `OVF:` 是**诊断字段**（每秒挂一次），不参与波形：
  - `RX:<n>` —— 本程序**实测**的收数速率（Hz），每秒统计一次，一秒窗口。
  - `OVF:<n>` —— MAX30102 芯片自报的 FIFO 溢出计数（寄存器 `0x05`），涨了就说明在丢样。
  接收端拿它和本机实测速率一比，就知道样点丢在 USB 链路还是 PICO 采集侧。

## 心率为什么不能按「声明的 25Hz」算时间

Maxim / SparkFun 那套过零法心率是 `搏动间隔的样点数 ÷ 声明采样率`。
只要采集侧丢样（FIFO 满、I2C 慢、USB 背压），实际速率低于声明值，读数就按
`真值 × 声明Hz ÷ 实收Hz` **整体抬高**。PC 对照实验（合成 PPG，原生编译 `vital_signs.cpp` /
`heart_rate.cpp`）：

| 实收速率 | 真值 72bpm 的读数 | 偏差 |
|---|---|---|
| 25.0 Hz | 72.4 | +0.6% |
| 22.6 Hz | 79.1 | +9.8% |
| 21.4 Hz | 83.7 | +16.3% |
| 20.2 Hz | 89.0 | +23.6% |

算法本身准（不丢样时偏差 ≤0.8%）。**血氧不受影响**（只看波形形状），
所以「血氧差不多、心率偏高」这个症状就是丢样。为此本程序改用 `hr_est.h` 里的 `HrEst`：
不按声明速率，按**每秒实测的收数速率**换算时间（`set_rate_hz(recv_hz)`），
PC 验证：不丢样偏差 ≤0.8%，丢 5%~40% 样点偏差 ≤2%。`lib/heart_rate/`（Maxim 过零法）仍留着给
`examples/max30102/test/heartrate` 用，但正式固件与 `VitalSigns` 内部都已换成 `HrEst`。

## 文件职责

| 文件 | 只做这件事 |
|------|------------|
| `main.cpp` | I2C / USB / 灯 / 按键、阶段调度（ID → 配置 → 抽 FIFO）、逐样本组行发送、每秒实测收数速率并读 FIFO 溢出 |

`fifo_rate`（改 FIFO 输出率 100sps / 读溢出计数）和 `hr_est`（按实测速率换算时间的心率估计）
**2026-11-23 已提到 `examples/max30102/lib/`**，正式固件 `src/main.cpp` 也用同一份；
本目录不再放副本（放了会重复定义）。`fifo_rate` 仍不改共享驱动的默认 25Hz ——
`examples` 里的 `test/heartrate`、`test/spo2` 和 25Hz 绑着，需要 100Hz 的调用方在
`configure()` 之后自己补一次 `fifo_rate_set(i2c, 0)`。

## 接线

| MAX30102 | PICO |
|----------|------|
| VIN | 3.3V |
| GND | GND |
| SDA | P1_6 |
| SCL | P1_7 |

红灯随脉搏闪 100ms。I2C / FIFO 出错会自动分段重试，重试期间仍每圈扫按键和 `BOOT`。

## 接收端

Tab5：`test/tab5/USB/MAX30102drawUSB`，USB-A 接上就画**一条脉搏波**（IR − DC），
IR / RED 只当数字显示。电脑：任意串口助手（**勾 DTR**），或仓库 [`tools/listen_pico.py`](../../../../tools/)。
