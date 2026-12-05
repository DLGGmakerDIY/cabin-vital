# I2Cscan（纯 I2C 扫描，硬件排障用）

PICO（MAX32625PICO）扫 I2C 总线 + 读 MAX30102 芯片 ID。**只做这两件事**：
不配置传感器、不读 FIFO、不点灯。专门用来判断"找不到芯片 / LED 不亮"是不是卡在物理层。

原来那份会连 FIFO 一起测的程序在 `examples/max30102/test/I2Cscan/`（默认 `RUN_FIFO=1`）。
本目录是独立的纯扫描版，不动那份。

## 接线（MAXREFDES117）

| MAXREFDES117 | PICO | 说明 |
|---|---|---|
| VIN | **3.3V** | 不要接 5V。VIN 范围 2.0–5.5V，接 3.3V 正确 |
| GND | GND | 必须共地 |
| SDA | **P1_6** | Mbed `I2C_SDA`（I2C0） |
| SCL | **P1_7** | Mbed `I2C_SCL`（I2C0） |
| INT | 可不接 | 本程序不用中断 |

MAXREFDES117 板上 MAX14595 带内部上拉（约 7.6kΩ），PICO 侧不必外加 SDA/SCL 上拉。

## 编译烧录

在**顶层工程** `firmware/pico/`（不是 examples、也不是本目录）编译：

1. 打开 `firmware/pico/platformio.ini`，把 `[platformio]` 段的 `src_dir` 改成：

   ```ini
   [platformio]
   src_dir = test/I2Cscan
   ```

2. 编译 + 烧录（本例主循环已接 `pico_boot`，插着 USB 直接烧）：

   ```text
   pio run
   pio run -t upload
   ```

   第一烧或换板：按住板上按键再插 USB，进 MAINTENANCE 盘烧 `.bin`。

   > **`*** [upload] E:\firmware.bin: Invalid argument` 是假报错，别重烧。**
   > DAPLink 收完文件会立刻复位并卸载 MSD 卷，Python 的 `shutil.copyfile` 在最后那一刻
   > 拿到 `EINVAL(22)`，固件其实已经写进去了。三条都对就是成功：
   > ① 写完 `E:` 盘消失 ② 板子重新枚举出 COM ③ 串口打印的是新代码里的字符串。
   > （2026-11-18 实录：报 `[FAILED]`，但串口已经在输出本版新增的 `SCAN..,none` /
   > `ERR,bus EMPTY ... pull-up`，证明烧录确实成功。）

3. 看串口（115200）：

   ```text
   pio device monitor -b 115200
   ```

> 用完记得把 `src_dir` 改回去（正式固件 `src`，或实时波形 `test/realtime_alldata`）。

## 输出判读

每 2 秒扫一次，方便边动线边看：

```text
PICO pure I2C scan, SDA=P1_6 SCL=P1_7, expect 0x57
SCAN,0x57
OK,PART=0x15,REV=0x03
i2c+chip alive. LED stays off in this test (no sensor config).
-- rescan in 2s, wiggle wires now --
```

| 输出 | 含义 |
|---|---|
| `SCAN,0x57` + `OK,PART=0x15` | I2C 通、芯片对 → 物理层没问题。灯不亮是配置问题，回 `test/spo2` 验证 |
| `SCAN,none` | 总线上一个设备都没有 → 查 VIN/GND/SDA/SCL，重点量 VIN 焊盘有没有 3.3V |
| `SCAN,0x57` 但 `ERR,no ACK at 0x57` | 扫描能看到、读 ID 失败 → 接触不良或芯片异常，动线重扫 |
| `ERR,PART=0xXX expect 0x15` | 有器件但不是 MAX30102，或读错位 |
| `SCAN,0x08,...,0x77`（几乎全地址） | **假象**：旧版空写探测 length=0 恒返回 0。已改为读 1 字节探测，重烧后应只剩真实设备。以 `OK/ERR,PART` 那行为准 |
| 有 COM 口但无输出 | 见下方「看不到打印」 |

### 程序报 no ACK 之后：软件到此为止，剩下用万用表

I2Cscan 只能告诉你「0x57 不应答」，**它测不了电压**——电压必须用万用表量模块焊盘：

- 黑笔接 GND，红笔量 **SDA / SCL 焊盘**对地电压，两根都该 ≈3.3V（模块 MAX14595 上拉）。
  **可以带电、让程序跑着测**：I2C 拉低是微秒级脉冲，万用表读到的是空闲电平，不受影响。
- **两端都要量，才能定位断点**（上拉只在模块这侧）：
  | 模块侧 SDA/SCL | PICO 侧 P1_6/P1_7 | 结论 |
  |---|---|---|
  | ≈3.3V | ≈0V / 悬空 | 那根杜邦线断了或接反 → 换线 |
  | ≈3.3V | ≈3.3V | 导线和上拉都通 → 芯片/模块坏了 |
  | ≈0V | — | 模块上拉失效或模块没供电 → 查 VIN/GND |
  只量模块侧会漏判断线：线断了模块侧照样有上拉电压，但 PICO 侧收不到。
- **VIN 有 3.3V ≠ 芯片有电**：MAXREFDES117 板上 MAX1921 把 3.3V 转成 1.8V 给 MAX30102。
  MAX1921 若损坏，VIN 量着正常但芯片是死的、不会应答——这种只能换模块验证。
- 判断 I2C 口本身好坏：换一块带板载上拉的成品 I2C 模块接 P1_6/P1_7，能扫到地址就说明
  PICO 口是好的、问题在 MAXREFDES117。（无上拉的裸传感器需外加 4.7kΩ 上拉到 3.3V。）

注意：本测试**故意不点亮 LED**——MAX30102 的红灯/红外灯只有被配置进采样模式才亮。
所以"灯不亮"不能单独当故障。先把 I2C 打通，再看配置。

## 看不到打印怎么办

**头号原因：DTR 没产生 0→1「边沿」。** Mbed 的 USBCDC 靠收到主机的
`CDC_SET_CONTROL_LINE_STATE`（DTR 位从 0 变 1）才认"终端已连接"，没这个边沿时
`usb.printf` 会永久阻塞、一个字都不出。

关键区别：**边沿 ≠ 电平**。横幅里 `--- forcing DTR active` 只说明 PIO 把 DTR
设成了高电平，但 PIO 是在**打开串口之前**设的，Windows 驱动此时并不会发出
`CDC_SET_CONTROL_LINE_STATE` 控制传输——Mbed 收不到边沿，照样当没终端。
SSCOM 能看到，是因为它打开串口的动作本身产生了 DTR 边沿。这就是
"SSCOM 能看到、PIO 看不到"的根因，跟波特率、程序都无关。

已在顶层 `platformio.ini` 设 `monitor_dtr = 1` / `monitor_rts = 1`。按顺序验证：

1. **在项目根目录跑，且显式指定端口**：

   ```text
   cd D:/DLGG/test/cabin-vital/firmware/pico
   pio device monitor -p COM26 -b 115200
   ```

   不在根目录跑就读不到 DTR 配置；不指定 `-p` 可能选错 DAPLink 的另一个虚拟串口。

2. **看启动横幅有没有 `--- forcing DTR active` 这一行**。有 → 配置生效；
   没有 → 配置没读到（目录不对 / 用了别的 project dir），改用命令行强制：

   ```text
   pio device monitor -p COM26 -b 115200 --dtr 1 --rts 1
   ```

3. **横幅有 forcing 但仍无数据**（你现在的情况）：DTR 已是高电平但没有边沿。
   在监视器里按 **Ctrl+T 再按 Ctrl+D**（注意是 Ctrl+D 不是字母 D），
   miniterm 会把 DTR 取反并打印 `--- DTR inactive/active ---`；
   连按两次让它 高→低→高，制造出 0→1 边沿，Mbed 立刻放行输出。

4. **关掉串口监视器再重新打开**。`pio run -t upload` 时脚本要独占 COM 口发 BOOT，
   烧完监视器若还挂在旧口上就收不到数据。

5. **用自带的听串口工具**（最省事，脚本打开后自动拉低再拉高 DTR、强制产生边沿，
   不依赖任何监视器配置）：

   ```text
   python D:/DLGG/test/cabin-vital/tools/listen_pico.py COM26
   ```

   用这个之前要先关掉 PIO monitor（COM 口只能被一个程序独占）。

6. **看板载红灯**：现在是 **2 秒一呼一吸的呼吸灯**（1s 渐亮 + 1s 渐暗），
   由两个 `Ticker` 独立驱动，和串口/扫描状态无关。灯在稳定呼吸 = 程序在跑；
   灯常亮或不亮 = 程序没起来（重烧一次）。
   注意这是 **PICO 板载 LED1**（P2_4），不是 MAX30102 传感器上的红灯——后者本测试故意不点亮。

   **实现方式：软件 PWM，不要换回 `PwmOut`。**
   `PwmOut led(LED1)` 在 MAX32625PICO 上会让程序在 `main` 之前断言停机
   （Maxim 的 `pwmout_init` 里 PinMap 查找不检查边界、`pwmout_period_us` 里有
   `SystemCoreClock` 相关的 `MBED_ASSERT`，且 P0_4/P2_4/P4_4 共用 PWM_4），
   实测表现是 **USB 完全不枚举 + LED 常亮 = 看着像变砖**。
   现在改成 `DigitalOut` + 50µs 载波 Ticker 自造 PWM（400Hz、50 级亮度），
   每 20ms 调一级 → 2s 一个呼吸周期。只写 GPIO，没有任何断言路径，
   所以**免按键下载和呼吸灯可以共存**。
