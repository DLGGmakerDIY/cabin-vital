# examples/max30102

MAX32625PICO 用 **I2C** 驱动 MAX30102。驱动在 `lib/`，测试源码在 `test/`。

| 文件 | 职责 |
|------|------|
| `test/I2Cscan/main.cpp` | 扫总线、读芯片 ID、打红外 / 红光 FIFO 原始值。**2026-09-07 已实测。** |
| `test/heartrate/main.cpp` | 在 I2C 通了之后测脉搏 / 心率（本阶段不算 SpO2）。**09-07 已通；09-16 约 10s 出 BPM。** |
| `test/spo2/main.cpp` | 心率 + 血氧（SpO2）联合测试。**2026-09-16 已实测，约 6s 出数。** |
| `lib/i2c_scan/` | 扫 I2C 总线 |
| `lib/max30102/` | 读芯片 ID、配置、抽 FIFO（默认 25Hz，`configure()` 不擅自改速率） |
| `lib/heart_rate/` | 红外过零检波（来自 xiaozhi_tab5_doctor 的 `heart_rate_algorithm`） |
| `lib/hr_est/` | `HrEst`：按**实测收数速率**换算时间的心率估计（2026-11-23 从 `test/realtime_alldata/` 提上来，正式固件与 `vital_signs` 都用它） |
| `lib/fifo_rate/` | 把 FIFO 输出率从「4 点平均 25Hz」改成「不平均 100sps」；读溢出计数（同上，共用） |
| `lib/vital_signs/` | 心率（`HrEst`）+ Maxim SpO2 算法，两者解耦：血氧每 1 秒无条件重算 |

当前 `platformio.ini` 的 `src_dir` 指向 **test/spo2**。要测 I2C 通路改成 `test/I2Cscan`，只测心率改成 `test/heartrate`。

## 接线

| MAX30102 | PICO | 说明 |
|----------|------|------|
| VIN | 3.3V | 不要接 5V |
| GND | GND | 共地 |
| SDA | **P1_6** | Mbed `I2C_SDA`（I2C0） |
| SCL | **P1_7** | Mbed `I2C_SCL`（I2C0） |
| INT | **P4_4**（可选） | 板边紧挨 SCL（P1_7）。开漏、低有效；本程序仍轮询 FIFO，不接也能跑。不要接 P2_7（板载按键） |

MAXREFDES117 上的 MAX14595 自带 I2C 内部上拉（约 7.6kΩ），PICO 的 P1_6/P1_7 **没有**板上上拉。两板对插 **不必再外加 SDA/SCL 上拉**。INT 本程序不读，可先不接；若接 P4_4，开漏低有效，PICO 脚开内部上拉即可，也不必外加电阻。

I2Cscan 默认 `RUN_FIFO=1`（已过芯片 ID）。若只要扫总线，把 `test/I2Cscan/main.cpp` 改回 `RUN_FIFO=0`。

## 编译烧录

在 `firmware/pico/examples/max30102` 目录（不是 `test/I2Cscan`）编译：

```text
pio run
pio run -t upload
```

换测试：改 `platformio.ini` 里的 `src_dir`，例如 `test/I2Cscan`、`test/heartrate` 或 `test/spo2`。新测试建 `test/<名字>/`，把这一行改过去即可。

第一次（只做一次）：按住板上按键再插 USB，进 **MAINTENANCE** 盘再烧。烧完**不要按键**拔掉再插回电脑。

以后每次下载：USB 插着电脑，关掉串口监视器，直接 `pio run -t upload`。脚本会自动给 COM 口发 `BOOT`，板子自己进 MAINTENANCE 并写入新程序（Windows 和 Mac 通用）。也可以在串口里手动发一行 `BOOT` 再回车。

备用：按住板载按键约 1 秒（不要拔 USB）。本例主循环已接 `pico_boot`。

## 怎样算通了

串口监视器（115200）：

```text
pio device monitor -b 115200 --port COM3
```

### I2Cscan

**2026-09-07 已实测**（扫到 `0x57`、Part ID `0x15`，手按红外变大）。先应看到扫描行和芯片 ID（`RUN_FIFO=0`）：

```text
PICO MAX30102 I2C test, SDA=P1_6 SCL=P1_7 ADDR=0x57
SCAN,0x57
OK,PART=0x15,REV=0x03
ID ok, set RUN_FIFO=1 to read samples
```

`RUN_FIFO=1` 后再大约每 0.2 秒一行原始值：

```text
MAX30102,IR=123456,RED=98765,N=5,FINGER=1
```

| 现象 | 含义 |
|------|------|
| `SCAN,0x57` 且 `PART=0x15` | I2C 通、芯片对 |
| `IR`/`RED` 随手指按上明显变大，`FINGER=1` | 光电通路正常 |
| `SCAN,none` 或 `ERR,I2C no ACK` | 查 VIN/GND/SDA/SCL 是否接反、有无上拉 |
| 有 COM 口但无输出 | 换对 COM；先确认 [usb_cdc](../usb_cdc/) 能打字 |

`N` 是本拍从 FIFO 抽走的样本数；没戴手指时 `FINGER=0`、数值较小都正常。

### heartrate（脉搏）

**2026-09-16 已实测：** 指尖轻轻按住传感器窗口（红光亮），约 10 秒出 BPM。

```text
PICO MAX30102 HR test, SDA=P1_6 SCL=P1_7 ADDR=0x57
SCAN,0x57
OK,PART=0x15,REV=0x03
put finger on sensor, wait for BEAT=1
HR,BPM=0,VALID=0,IR=123456,N=2,FINGER=1,BEAT=0
HR,BPM=72,VALID=1,IR=124010,N=1,FINGER=1,BEAT=1
```

| 现象 | 含义 |
|------|------|
| `FINGER=1` 且红灯随脉搏闪 | 已按上，过零检到搏动 |
| `BEAT=1` 且 `BPM` 在 50–120 | 脉搏间隔换算心率 |
| `VALID=1` | 已攒够 4 次有效间隔，读数相对稳 |
| `FINGER=1` 但一直 `BPM=0` | 按实、别晃；IR 应明显高于 20000 |
| 拿开手指 | `FINGER=0`、`BPM=0`，算法复位 |

本阶段不算血氧。检出搏动时板载红灯会亮一下。

### spo2（心率 + 血氧）

**2026-09-16 已实测：** `src_dir` 改成 `test/spo2` 后编译烧录。指尖轻轻按住传感器窗口，约 6 秒出有效值。

```text
PICO MAX30102 HR+SpO2 test, SDA=P1_6 SCL=P1_7 ADDR=0x57
SCAN,0x57
OK,PART=0x15,REV=0x03
put finger on sensor, wait for BEAT=1
VITAL,HR=0,SPO2=0,HR_VALID=0,SPO2_VALID=0,IR=123456,N=2,FINGER=1,BEAT=0
VITAL,HR=72,SPO2=98,HR_VALID=1,SPO2_VALID=1,IR=124010,N=1,FINGER=1,BEAT=1
```

| 现象 | 含义 |
|------|------|
| `FINGER=1` 且红灯随脉搏闪 | 已按上 |
| `BEAT=1` 且 `HR` 在 50–120 | 检出脉搏 |
| `SPO2_VALID=1` 且 `SPO2` 在 95–100 | 血氧读数有效 |
| `SPO2` 一直 0 或异常低 | 手指按实、别晃；IR 应明显高于 20000；红灯稳定闪烁后再看 10 秒 |
| 拿开手指 | `FINGER=0`、`HR=0`、`SPO2=0`，算法复位 |
