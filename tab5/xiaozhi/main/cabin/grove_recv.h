#pragma once

// Grove Port A 收 FDRS 网关。StickC+ 的心率 / 血氧写进 vital_model；
// Core2 的环境帧只认、只打日志，这一期不画到 P4。
void grove_recv_start(void);
