#include "status_screen.h"

#include <stdarg.h>
#include <stdio.h>
#include <M5Unified.h>

// Core2 本地屏。**只能用 ASCII**：M5Unified 自带的字体不含汉字，
// 往屏上写中文会显示成空白或乱码（中文界面在 Tab5 那边，见 docs/09）。
//
// 布局（320x240 横屏），行高 26 px：
//   y   0  Title
//   y  26  Stage
//   y  52  I2C scan
//   y  78  SCD40 serial
//   y 104  CO2（大字号，占 52 px）
//   y 156  Temp / RH
//   y 182  ESP-NOW TX
//   y 208  Note

#define LINE_H 26

static char         sStage[40]  = "boot";
static char         sNote[64]   = "";
static uint8_t      sScanCount  = 0;
static bool         sScanCo2    = false;
static bool         sScanDone   = false;
static uint64_t     sSerial     = 0;
static Scd40Reading sReading    = {0, 0.0f, 0.0f};
static bool         sHaveReading = false;
static uint32_t     sSentOk     = 0;
static uint32_t     sSentFail   = 0;
static bool         sLinkSeen   = false;
static float        sVbat       = 0.0f;
static bool         sVbusIn     = false;

static uint32_t sLastDrawMs = 0;

static void line(int row, uint16_t color, const char *fmt, ...)
{
  const int y = row * LINE_H;
  M5.Display.fillRect(0, y, M5.Display.width(), LINE_H, TFT_BLACK);
  M5.Display.setTextColor(color, TFT_BLACK);
  M5.Display.setCursor(4, y + 6);

  char buf[96];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(buf, sizeof(buf), fmt, ap);
  va_end(ap);
  M5.Display.print(buf);
}

void screen_begin()
{
  M5.Display.setRotation(1);        // 320x240 横屏
  M5.Display.fillScreen(TFT_BLACK);
  M5.Display.setTextSize(1);
  line(0, TFT_CYAN, "Core2 Env Node  (id=2)");
}

void screen_set_stage(const char *text)
{
  snprintf(sStage, sizeof(sStage), "%s", text ? text : "");
}

void screen_set_note(const char *text)
{
  snprintf(sNote, sizeof(sNote), "%s", text ? text : "");
}

void screen_set_scan(uint8_t devCount, bool co2Found)
{
  sScanCount = devCount;
  sScanCo2   = co2Found;
  sScanDone  = true;
}

void screen_set_serial(uint64_t serial)
{
  sSerial = serial;
}

void screen_set_reading(const Scd40Reading &r)
{
  sReading     = r;
  sHaveReading = true;
}

void screen_set_link(uint32_t sentOk, uint32_t sentFail)
{
  sSentOk   = sentOk;
  sSentFail = sentFail;
  sLinkSeen = true;
}

void screen_set_power(float vbat_v, bool vbus_in)
{
  sVbat   = vbat_v;
  sVbusIn = vbus_in;
}

void screen_tick()
{
  const uint32_t now = millis();
  if (now - sLastDrawMs < 250) {    // 4 Hz，屏幕不闪
    return;
  }
  screen_refresh();
}

void screen_refresh()
{
  sLastDrawMs = millis();

  line(1, TFT_WHITE, "Stage: %s", sStage);

  if (sScanDone) {
    line(2, sScanCo2 ? TFT_GREEN : TFT_RED,
         "I2C G32/G33: %u dev, 0x62 %s", (unsigned)sScanCount, sScanCo2 ? "OK" : "MISSING");
  } else {
    line(2, TFT_DARKGREY, "I2C G32/G33: not scanned");
  }

  if (sSerial) {
    line(3, TFT_WHITE, "SCD40 SN: %04X%04X%04X",
         (uint16_t)(sSerial >> 32), (uint16_t)(sSerial >> 16), (uint16_t)sSerial);
  } else {
    line(3, TFT_DARKGREY, "SCD40 SN: --");
  }

  // CO2 主读数（大字号）
  M5.Display.fillRect(0, 4 * LINE_H, M5.Display.width(), 52, TFT_BLACK);
  M5.Display.setTextSize(3);
  M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
  M5.Display.setCursor(4, 4 * LINE_H + 8);
  if (sHaveReading) {
    M5.Display.printf("CO2 %4u ppm", (unsigned)sReading.co2_ppm);
  } else {
    M5.Display.printf("CO2   -- ");
  }
  M5.Display.setTextSize(1);

  if (sHaveReading) {
    line(6, TFT_WHITE, "T %.1f C    RH %.1f %%", sReading.temp_c, sReading.humidity_rh);
  } else {
    line(6, TFT_DARKGREY, "T --.- C    RH --.- %");
  }

  // TX 计数与电源放同一行：电池电压 / VBUS 在位是判断"掉电重启"的关键现场信息
  if (sLinkSeen) {
    line(7, sSentFail ? TFT_YELLOW : TFT_GREEN, "TX %u/%u  BAT %.2fV  VBUS%d",
         sSentOk, sSentFail, sVbat, sVbusIn ? 1 : 0);
  } else {
    line(7, TFT_DARKGREY, "TX --  BAT %.2fV  VBUS%d", sVbat, sVbusIn ? 1 : 0);
  }

  line(8, TFT_ORANGE, "%s", sNote);
}
