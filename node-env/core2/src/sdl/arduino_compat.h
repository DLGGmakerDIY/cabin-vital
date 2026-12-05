#pragma once

/**
 * SDL 桌面模拟用的精简 Arduino 兼容层（native 环境无 Arduino 框架）
 */
#include <cstdio>
#include <cstdint>
#include <cstdarg>
#include <cstring>

#include <SDL.h>

#ifndef HIGH
#define HIGH 0x1
#endif
#ifndef LOW
#define LOW 0x0
#endif
#ifndef INPUT
#define INPUT 0x01
#endif
#ifndef OUTPUT
#define OUTPUT 0x02
#endif
#ifndef INPUT_PULLUP
#define INPUT_PULLUP 0x05
#endif

inline unsigned long millis() { return (unsigned long)SDL_GetTicks(); }
inline unsigned long micros() { return (unsigned long)(SDL_GetTicks() * 1000u); }
inline void delay(unsigned long ms) { SDL_Delay((Uint32)ms); }

inline void pinMode(uint8_t, uint8_t) {}
inline int digitalRead(uint8_t) { return HIGH; }
inline void digitalWrite(uint8_t, uint8_t) {}

/* 每条日志立即 flush：仿真程序常被直接结束，全缓冲的 stdout 会丢输出 */
struct SdSerial {
  void begin(unsigned long) {}
  void println() {
    std::printf("\n");
    std::fflush(stdout);
  }
  void println(const char *s) {
    std::printf("%s\n", s);
    std::fflush(stdout);
  }
  void print(const char *s) {
    std::printf("%s", s);
    std::fflush(stdout);
  }
  void printf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    std::vprintf(fmt, args);
    va_end(args);
    std::fflush(stdout);
  }
};

static SdSerial Serial;
