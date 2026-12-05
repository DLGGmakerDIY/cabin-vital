# firmware/node-env · 舱内环境 Node（P1）

M5Core2 + Unit CO2（Sensirion SCD40）。

- 本地读 CO2 / 温度 / 湿度，Core2 自带屏显示状态。
- 通过 ESP-NOW 把三条读数发给**外挂网关**，网关经 Grove UART（Tab5 Port A 复用为 UART）
  上报到 Tab5。Tab5 主控 ESP32-P4 没有射频，不能直接收 ESP-NOW。
- 具体实现见 [`core2`](./core2)。
- 类型约定：`CO2_T=11` / `TEMP_T=1` / `HUMIDITY_T=3`，`READING_ID=2`。
  报文的完整约定见 [`protocol/uart_gateway.md`](../../protocol/uart_gateway.md)。

P0 不依赖本目录。
