#ifndef I2C_SCAN_H
#define I2C_SCAN_H

#include "mbed.h"
#include "USBSerial.h"

// 扫 0x08–0x77，打一行 SCAN,0x57 或 SCAN,none。
void i2c_scan(I2C &i2c, USBSerial &usb);

#endif
