# nodemcu · FDRS ESP-NOW 网关测试

ESP8266 NodeMCU 作为 FDRS 网关，接收 stickC+ / Core2 等 Node 发来的 ESP-NOW 数据包，并通过串口打印，供调试验证。

## 文件

| 文件 | 职责 |
|------|------|
| `src/main.cpp` | 网关主程序：初始化 FDRS、接收 ESP-NOW、串口打印数据 |
| `include/fdrs_gateway_config.h` | FDRS 网关配置：地址、接口、路由 |
| `platformio.ini` | PlatformIO 项目配置，`[env:nodemcu]` |

## 编译烧录

```bash
cd firmware/gateway/nodemcu
pio run -t upload
pio device monitor
```

## 当前行为

- 收到 ESP-NOW 数据后，板载 LED（GPIO2）短暂点亮。
- 串口打印数据来源接口（`espnowg` / `serial` 等）和每条 `DataReading` 的 `id`、`type`、`data`。
- 通过 `ESPNOWG_ACT    sendSerial();` 配置，理论上也会把数据从串口转发给 Tab5；但本测试程序主要做接收验证。

## 注意

- NodeMCU 只有一组完整 UART（`Serial`），与 USB 调试串口复用。如果既要接 Tab5 Grove UART 又要 USB 调试，会冲突；正式挂 Tab5 时建议换 ESP32 网关（如 AtomS3R/Lite）。
- 本目录仅作为 ESP-NOW 接收功能验证，后续若要转发给 Tab5，需要再处理 UART 心跳和帧格式（参见 `protocol/uart_gateway_heartbeat.md` 规划）。
