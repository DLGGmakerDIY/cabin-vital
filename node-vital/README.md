# firmware/node-vital · 无线体征 Node（P1）

M5StickC + 18650C + 第二路 MAX30102。

- 本地读取 MAX30102，计算心率 / SpO2。
- 通过 ESP-NOW 把结果发给**外挂网关**（如 AtomS3R/Lite），网关经 Grove UART（Tab5 Port A 复用为 UART）上报到 Tab5。Tab5 主控 ESP32-P4 不能直接接收 ESP-NOW。
- 具体实现见 [`stickC+`](./stickC+)。

P0 不依赖本目录。
