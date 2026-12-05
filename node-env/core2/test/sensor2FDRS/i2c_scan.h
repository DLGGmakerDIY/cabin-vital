#pragma once

#include <Arduino.h>
#include <Wire.h>

// 一条 I2C 总线的扫描结果。和具体芯片无关，所以单独成文件
// （见 docs/07-工程结构.md「总线扫描等独立能力单独成库」）。

#define I2C_SCAN_MAX 16

struct I2cScanResult {
  uint8_t count;                  // 应答的地址个数（最多 I2C_SCAN_MAX 个）
  uint8_t addrs[I2C_SCAN_MAX];    // 应答的 7 位地址，升序
};

// 逐个地址发一次空传输，有 ACK 就算在线。返回在线地址列表。
// 扫描期间会占用总线约 20~30 ms。
I2cScanResult i2c_scan(TwoWire &bus);

// 地址是否在扫描结果里
bool i2c_scan_contains(const I2cScanResult &r, uint8_t addr);
