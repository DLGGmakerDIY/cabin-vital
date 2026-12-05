#pragma once

// USB-A Host：打开 CDC，把 PICO 的体征行写进 vital_model。不碰界面。
void usb_vital_start(void);
