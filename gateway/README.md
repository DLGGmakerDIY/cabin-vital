# firmware/gateway · ESP-NOW → UART 网关

AtomS3 Lite（ESP32-S3）或同级别 ESP32 板，ESP-NOW → UART，插 Tab5 Grove **Port A** 的 UART 复用脚。**当前程序已按 AtomS3 Lite 落地**（`AtomS3Lite/`），NodeMCU（`nodemcu/`）留作接收通路验证。P0 不依赖本目录。

为什么必须外挂网关：Tab5 主控 ESP32-P4 无射频，板上 C6 虽有射频但乐鑫 ESP-Hosted 目前**未支持** ESP-NOW RPC（`esp-hosted-mcu#19` 仍 Open），所以 P4 无法直接当 ESP-NOW 网关。

| 信号 | Tab5 Port A | 网关（AtomS3 Lite Grove） | 网关侧宏 |
|------|-------------|--------------------------|---------|
| TX   | 黄 G53      | **黄 G2**（RX）          | `RXD2 2` |
| RX   | 白 G54      | **白 G1**（TX）          | `TXD2 1` |
| GND  | 黑          | 黑 GND                   | — |
| 5V   | 红          | 红 5V（AtomS3 Lite 板载 LDO 可吃）| — |

Grove 线**直连不交叉**（黄对黄、白对白）。AtomS3 Lite 的 Grove 是 PORT.CUSTOM（黑GND/红5V/黄G2/白G1），不是固定 I2C。

注意：Port A 出厂默认是 I2C（SDA/SCL），程序里要把 G53/G54 配成 UART；不要和同一根线上的 I2C 设备共用。

## 已添加测试项目

- [`nodemcu/`](./nodemcu/)：ESP8266 NodeMCU 接收端测试，从 `D:\DLGG\test\PIO\ESP8266_PIO\test\com\espnow\FDRS\test\ESPNOW_re_test` 迁移而来，用于先验证 ESP-NOW 接收通路。
- [`AtomS3Lite/`](./AtomS3Lite/)：M5Stack AtomS3 Lite（ESP32-S3）正式网关，**功能与 nodemcu 对齐**（ESP-NOW 收 Node → Grove UART 转发 Tab5 + 2 s 心跳 + 收数据闪灯 + 下行动）。换来的是 `UART_IF = Serial1`：**USB 调试与喂 Tab5 不再抢同一个串口**，且调试日志不会混进 Grove 上的 JSON 流。引脚 `RXD2=G2 / TXD2=G1`，平台钉 `espressif32@6.7.0`（原因见其 README）。参考实现 `D:\DLGG\ref\oximeter\gateway`。

两个工程**共用**同一份 FDRS 库 [`lib/Farm-Data-Relay-System-2.0.1/`](./lib/)（`lib_extra_dirs = ../lib`）。注意：该库 `src/fdrs_gateway_espnow.h` 的 ESP-NOW 回调签名已按 `ESP_ARDUINO_VERSION_MAJOR` 做了 2.x/3.x 双分支，改动这里会影响所有 ESP32 消费方。
