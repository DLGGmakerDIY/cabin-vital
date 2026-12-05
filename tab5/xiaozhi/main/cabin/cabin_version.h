/*
 * cabin_version.h — cabin-vital Tab5 / 小智融合固件版本号唯一来源
 *
 * 参照 node-vital/stickC+/src/UIv1/splash.h 的 UI_SPLASH_VERSION：
 * 发布新固件只改 CABIN_VER_STR 一处，P7「固件版本」行与串口 [BOOT] 行都读它。
 * 版本串用 "V主.次" 形式，与 stickC+ / Core2_env 的口径一致。
 */
#ifndef CABIN_VERSION_H
#define CABIN_VERSION_H

#define CABIN_VER_STR "V1.0"

#endif /* CABIN_VERSION_H */
