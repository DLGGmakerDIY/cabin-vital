#include "i2c_scan.h"

I2cScanResult i2c_scan(TwoWire &bus)
{
  I2cScanResult r;
  r.count = 0;

  // 0x00~0x07 与 0x78~0x7F 是 I2C 保留地址，跳过。
  for (uint8_t addr = 0x08; addr <= 0x77; addr++) {
    bus.beginTransmission(addr);
    if (bus.endTransmission() == 0) {          // 0 = 收到 ACK
      if (r.count < I2C_SCAN_MAX) {
        r.addrs[r.count++] = addr;
      }
    }
  }
  return r;
}

bool i2c_scan_contains(const I2cScanResult &r, uint8_t addr)
{
  for (uint8_t i = 0; i < r.count; i++) {
    if (r.addrs[i] == addr) {
      return true;
    }
  }
  return false;
}
