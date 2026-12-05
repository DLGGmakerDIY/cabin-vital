# AtomS3Lite · FDRS ESP-NOW 网关（ESP32-S3）

M5Stack **AtomS3 Lite** 当 FDRS 网关：ESP-NOW 收 Node（stickC+ / Core2）的数据，经 **Grove UART** 转发给 Tab5，同时在 USB 串口打印一份供调试。

参考实现：[`../nodemcu/`](../nodemcu/)（功能对齐）+ `D:\DLGG\ref\oximeter\gateway`（同板同平台，已编译通过）。FDRS 库与 nodemcu 共用，在 [`../lib/Farm-Data-Relay-System-2.0.1/`](../lib/)。

---

## 为什么要有这块板（NodeMCU 的问题）

NodeMCU（ESP8266）上 FDRS 的 `UART_IF = Serial`，而那是它**唯一的**串口/USB 口 —— 调试和喂 Tab5 **物理上二选一**。

ESP32 上 `UART_IF = Serial1`（库 `fdrs_gateway_serial.h:4-9`），USB 走 CDC：

| | NodeMCU（ESP8266） | **AtomS3 Lite（ESP32-S3）** |
|---|---|---|
| 喂 Tab5 的口 | `Serial`（=USB 口） | `Serial1` → **GPIO2(G2)=RX / GPIO1(G1)=TX** |
| 调试口 | 同一个口，冲突 | **USB CDC**，与数据口并存 |
| 调试日志混进数据流 | 会（协议 §6 坑 #2） | **不会**：日志走 USB，Grove 上只有 JSON |
| 下行动 Tab5→网关 | 库已具备 | 库已具备（`loopFDRS()` → `handleSerial()`，无需另写代码）|

---

## 功能（与 nodemcu 对齐）

| # | 功能 | 实现 |
|---|---|---|
| 1 | ESP-NOW 收 Node 数据（id=1 stickC+ 心率/血氧，id=2 Core2 CO2/温湿度） | FDRS 库 `beginFDRS()` / `loopFDRS()` |
| 2 | 数据经 Grove UART 上行给 Tab5，一行一条 JSON **数组**，115200 8N1 | `ESPNOWG_ACT sendSerial();` |
| 3 | 每 2 s 发心跳 `[{"cmd":1,"param":1}]`，Tab5 靠它判网关在线 | `src/main.cpp` `HEARTBEAT_INTERVAL_MS` |
| 4 | **收到数据板载灯闪一下** | GPIO35 WS2812，`neopixelWrite()` |
| 5 | 收到数据在 USB 串口打印来源与每条读数 | `src/main.cpp` |
| 6 | **下行动**：Tab5 → 网关（命令 / 数据均可被 FDRS 库处理） | 库 `loopFDRS()` → `handleSerial()` |
| 7 | USB 串口调试输出 | `FDRS_DEBUG` |

灯语：**蓝色低亮 = 已启动/在线**，**绿色闪 80 ms = 刚收到一包数据**。

---

## 接线（Tab5 Grove Port A ↔ AtomS3 Lite Grove）

Grove 线直连（黄对黄、白对白），**不用交叉**：

| 信号 | Tab5 Port A | Grove 线色 | AtomS3 Lite | 说明 |
|---|---|---|---|---|
| TX | G53 | 黄 | **G2** | Tab5 发 → 网关收，即 `RXD2 2` |
| RX | G54 | 白 | **G1** | 网关发 → Tab5 收，即 `TXD2 1` |
| GND | 黑 | 黑 | GND | 必须共地 |
| 5V | 红 | 红 | 5V | ⚠️ Tab5 Grove 红线是 **5V**，AtomS3 Lite 板载 LDO 可吃；信号仍是 3.3V |

- 数据口参数锁 **115200 / 8N1**。
- AtomS3 Lite 的 Grove 是 **PORT.CUSTOM**（官方 pinmap：黑 GND / 红 5V / 黄 G2 / 白 G1），不是固定 I2C；本项目把它当 UART 用，**不要在同一根线上再挂 I2C 设备**。

---

## 编译烧录

```bash
cd firmware/gateway/AtomS3Lite
pio run -t upload
pio device monitor        # USB 调试口，能同时看到日志和 getSerial() 那份 JSON 回显
```

> 约定的分工：**构建由你自己跑**（工具链/参数以你本地为准），这里只保证代码与配置正确。

---

## 两个必须钉住、别乱改的地方

### 1. `platform = espressif32@6.7.0`（不是随意写的）

ESP-NOW 的回调签名在 Arduino-ESP32 **两个大版本之间不兼容**：

| 平台版本 | 带的 Arduino 核心 | ESP-NOW 回调签名 |
|---|---|---|
| **espressif32@6.7.0** | 2.0.16（ESP-IDF 4.4） | 旧：`OnDataRecv(const uint8_t*, const uint8_t*, int)` |
| 核心 3.x / pioarduino | 3.x（ESP-IDF 5.x） | 新：`OnDataRecv(const esp_now_recv_info*, ...)` |

本仓共享库 `../lib/.../src/fdrs_gateway_espnow.h` 原先只有**新签名**，在 6.7.0 上会直接编译不过（`esp_now_recv_info` 未定义）。已按 `ESP_ARDUINO_VERSION_MAJOR` 做了**双分支自适应**，两个核心都能编。→ 换平台版本时不用再改库，但仍建议先跑一次编译确认。

（参考工程 `D:\DLGG\ref\oximeter\gateway` 是把库**改回旧签名**来适配 6.7.0 的；这边改成条件分叉，对核心 3.x 也安全。）

### 2. `board = m5stack-atoms3`

AtomS3 Lite 与 AtomS3 同为 ESP32-S3FN8 / 8 MB flash / **无 PSRAM**，PlatformIO 里共用 `m5stack-atoms3` 板型（已确认在 espressif32 6.7.0 中存在，走 `default_8MB.csv` 分区）。参考工程用的是 `esp32-s3-devkitc-1` + 手写 `-DESP32S3` 等 flags，功能等价，但用官方板型更不容易漏。

`build_flags` 里的 **`-DARDUINO_USB_CDC_ON_BOOT=1` 不能删**：不加它 `Serial` 会落在 UART0，USB 监视器什么也看不到（板型自带 `ARDUINO_USB_MODE=1`，但没带这一条）。

---

## 已知行为（正常，别当 bug）

- **USB 上会看到两份类 JSON**：库的 `sendSerial()` 在 `#ifndef ESP8266` 下会把同一帧**再回显给 `Serial`**（`fdrs_gateway_serial.h:232-235`）。所以 USB 监视器里既有 `[{"id":...}]` 数据帧，也有纯调试行。Grove 口上**只有** JSON，干净。
- **灯不亮但程序正常**：`neopixelWrite()` 走 RMT 驱动 WS2812；万一这块核心上 RMT 有问题，可退回参考工程的做法：`lib_deps` 加 `m5stack/M5Unified@0.2.11`，改用 `M5.begin(); M5.Led.setColor(0, 0x00FF00);`（代价是多拖进 M5GFX）。
- 首次上电先只验心跳，**不需要** Node、不需要 Core2。

---

## 待实测（上板后按顺序，每步都要"看到"）

- [ ] **0. 只收心跳**：烧本固件，Grove 接 Tab5，Tab5 跑 `grove_uart_recv`。USB 上应每 2 s 出现 `[HB]`，Tab5 上每 2 s 出现一行心跳 → 整条 UART 链路通。
- [ ] **1. 数据链路**：stickC+ 上电发体征 → USB 打印 `id=1 type=50/51`，Tab5 同步收到。
- [ ] **2. 灯语**：收数据时绿灯闪、其余时间蓝灯常亮。
- [ ] **3. 下行动**：从 Tab5 往网关发一行命令，网关 USB 日志应出现对应处理（本期 Tab5 端只是验证「发得出去、网关认」）。
- [ ] **4. 与 NodeMCU 对比**：确认「调试 + 数据并存」这一条真的成立（这是换板的唯一目的）。
- [ ] 5. 实测结果回填 `protocol/uart_gateway.md` §7 与 [TODO.md](../../../TODO.md)。

## 相关文档

- 上行报文唯一约定：[`protocol/uart_gateway.md`](../../../protocol/uart_gateway.md)
- 系统架构与通路：[`docs/06-系统架构.md`](../../../docs/06-系统架构.md)
- 网关选型：[`docs/05-硬件方案.md`](../../../docs/05-硬件方案.md)
- Tab5 接收端：[`firmware/tab5/examples/grove_uart_recv/`](../../tab5/examples/grove_uart_recv/)
