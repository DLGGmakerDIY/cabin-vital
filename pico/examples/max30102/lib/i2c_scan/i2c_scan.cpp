#include "i2c_scan.h"

static bool i2c_ack(I2C &i2c, int addr7)
{
    char dummy = 0;
    return i2c.write(addr7 << 1, &dummy, 0) == 0;
}

void i2c_scan(I2C &i2c, USBSerial &usb)
{
    int found = 0;
    usb.printf("SCAN");
    for (int a = 0x08; a <= 0x77; a++) {
        if (i2c_ack(i2c, a)) {
            usb.printf(",0x%02X", a);
            found++;
        }
    }
    if (found == 0) {
        usb.printf(",none");
    }
    usb.printf("\r\n");
}
