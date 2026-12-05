/*
 * splash.cpp  —  cabin-vital stickC+ 开机动画(展示作者)
 *
 * 设计原则: 全程"只增不减"的增量绘制, 所以直接画到屏幕也不会闪,
 *           不占用 sprite 内存。
 *
 * 布局(240x135) —— UI_SPLASH_EXTRA=0(默认, "清爽版"):
 *   左侧  头像 99x107 (RGB565 内嵌, 逐行扫描显示, 四周一圈外框)
 *   右侧  "DLGG"     ASCII 大字 2x (16x32)   y 31..63
 *         "创客DIY"  内嵌 32x32 汉字字模 + ASCII  y 71..103
 *         "Vital V1.1"    GLCD 6x8 小字, 居中对齐右列  y 110
 *
 * UI_SPLASH_EXTRA=1 时恢复旧版附加内容: 顶/底装饰线、右上角 "A=SKIP"、
 *   底部进度条、标定提示 "KEEP FLAT & STILL"。(工程名+版本两版都有。)
 *   注意: "KEEP FLAT & STILL" 是震动传感器 MVA-LF 的遗留文案, 噪声计下无意义,
 *   所以默认不打开 EXTRA。
 *   (代码保留成 #if 分支, 想回到旧版只改 splash.h 里的 UI_SPLASH_EXTRA。)
 *
 * 时间线(p = 已用时 / UI_SPLASH_MS, 默认 2400ms):
 *   0.10 ~ 0.52  头像逐行扫描 + 外框
 *   0.56 ~ 0.68  "DLGG" 打字机
 *   0.70 ~ 0.94  "创客DIY" 打字机(创 客 D I Y)
 *   0.94 ~       "Vital V1.1" 版本行出现
 *   画完        定格 UI_SPLASH_HOLD_MS 后交还测量页(期间按 A 可跳过)
 */
#include "splash.h"

#include <Arduino.h>
#include <M5Unified.h>
#include <string.h>

#include "splash_res.h"

namespace splash {
namespace {

constexpr uint16_t C_BG   = 0x0000;
constexpr uint16_t C_TXT  = 0xFFFF;
constexpr uint16_t C_FRM  = 0x39E7;   /* 头像外框 */
constexpr uint16_t C_DIM  = 0x8410;   /* 次要文字: 版本行(清爽版也用) */
#if UI_SPLASH_EXTRA
constexpr uint16_t C_ACC  = 0x07FF;   /* 青: 与主界面 Z 轴同色, 进度条用 */
constexpr uint16_t C_WARN = 0xFFE0;
#endif

/* ---------------- 布局 ---------------- */
constexpr int AV_X = 4;                       /* 头像左上角 */
constexpr int AV_Y = 14;                      /* (135-107)/2 = 14 -> 垂直居中 */
constexpr int AV_FRAME_X = AV_X - 1;          /* 头像外框 */
constexpr int AV_FRAME_Y = AV_Y - 1;
constexpr int AV_FRAME_W = AVATAR_W + 2;
constexpr int AV_FRAME_H = AVATAR_H + 2;

constexpr int COL_X = 110;                    /* 右侧文字列起点/宽度 */
constexpr int COL_W = 240 - 4 - COL_X;        /* 126 */

/* 右侧只有品牌两行, 让整块(72px 高)在 135px 屏幕里垂直居中: (135-72)/2 = 31 */
constexpr int BR1_Y = 31;                     /* "DLGG" 大字 */
constexpr int BR2_Y = 71;                     /* "创客DIY" */

/* 清爽版(EXTRA=0)也要显示"工程名 版本"一行,
 * 位置取品牌两行下方的空白处 (BR2 结束于 y=103, 屏幕高 135)。 */
#if !UI_SPLASH_EXTRA
constexpr int VER_Y = 110;
#endif

#if UI_SPLASH_EXTRA
constexpr int PROJ_Y = 98;                    /* 工程名/版本 */
constexpr int KEEP_Y = 110;                   /* 标定前提提示 */

/* ---------------- 进度条 ---------------- */
constexpr int BAR_X = 20;
constexpr int BAR_W = 200;
constexpr int BAR_Y = 126;
constexpr int BAR_H = 5;
#endif

/* ---------------- 时间线(p 的起止, 单位=占 UI_SPLASH_MS 的比例) ----------------
 * EXTRA=0(清爽版): 只有头像 + 品牌两行, 于是两行文字后移、拉长到动画末尾。
 * EXTRA=1(旧版)  : 后面还有 工程名/标定提示, 所以文字阶段提前结束。 */
#if UI_SPLASH_EXTRA
constexpr float T_AV0 = 0.10f, T_AV1 = 0.50f;   /* 头像扫描 */
constexpr float T_B10 = 0.54f, T_B11 = 0.62f;   /* "DLGG"   */
constexpr float T_B20 = 0.64f, T_B21 = 0.82f;   /* "创客DIY" */
constexpr float T_PROJ = 0.84f, T_KEEP = 0.90f;
#else
constexpr float T_AV0 = 0.10f, T_AV1 = 0.52f;   /* 头像扫描 */
constexpr float T_B10 = 0.56f, T_B11 = 0.68f;   /* "DLGG"   */
constexpr float T_B20 = 0.70f, T_B21 = 0.94f;   /* "创客DIY" */
#endif

/* ---------------- 文字小工具 ----------------
 * 小字: fonts::Font0 (GLCD 6x8, 和主界面一致)
 * 大字: fonts::AsciiFont8x16 (FixedBMPfont, 尺寸确定 8x16) 放大 2 倍 = 16x32
 * 汉字: 内嵌 32x32 字模(splash_res.cpp), 内置点阵字体不含汉字 */
void useSmallFont() {
  M5.Display.setFont(&fonts::Font0);
  M5.Display.setTextSize(1);
}

void useBigFont() {
  M5.Display.setFont(&fonts::AsciiFont8x16);
  M5.Display.setTextSize(2);
}

/* 在右侧文字列里水平居中一行小字 —— 清爽版(版本行)和旧版(工程名/标定提示)
 * 都要用, 所以不放进 #if UI_SPLASH_EXTRA。 */
void drawCenteredInCol(const char* s, int y, uint16_t col) {
  useSmallFont();
  M5.Display.setTextColor(col, C_BG);
  int x = COL_X + (COL_W - (int)M5.Display.textWidth(s)) / 2;
  if (x < COL_X) x = COL_X;
  M5.Display.drawString(s, x, y);
}

#if UI_SPLASH_EXTRA
void drawRight(const char* s, int x_right, int y, uint16_t col) {
  useSmallFont();
  M5.Display.setTextColor(col, C_BG);
  M5.Display.drawString(s, x_right - M5.Display.textWidth(s), y);
}
#endif

/* 画一个 32x32 汉字字模(1bpp, 行主序, 每行 4 字节 MSB 在左)
 * 先用底色清一遍单元格: drawPixel 只负责"点亮", 不清底,
 * 万一该位置有残留(重画/残留脏点)就会糊成乱码。 */
void drawGlyph(const uint8_t* g, int x, int y, uint16_t col) {
  M5.Display.fillRect(x, y, GLYPH_W, GLYPH_H, C_BG);
  for (int row = 0; row < GLYPH_H; ++row) {
    const uint32_t bits = ((uint32_t)g[row * 4 + 0] << 24) |
                          ((uint32_t)g[row * 4 + 1] << 16) |
                          ((uint32_t)g[row * 4 + 2] << 8)  |
                          ((uint32_t)g[row * 4 + 3]);
    for (int c = 0; c < GLYPH_W; ++c) {
      if (bits & (0x80000000u >> c)) M5.Display.drawPixel(x + c, y + row, col);
    }
  }
}

}  // namespace

bool show() {
#if !UI_SPLASH_ENABLE
  return false;
#else
  const uint32_t total = (UI_SPLASH_MS > 300u) ? (uint32_t)UI_SPLASH_MS : 300u;
  const char*    br1   = UI_SPLASH_BRAND1;      /* "DLGG" */
  const char*    br2   = UI_SPLASH_BRAND2;      /* "DIY"  */
  const int      br1_len = (int)strlen(br1);
  const int      br2_len = (int)strlen(br2);

  /* 屏幕初始化(横屏 16 位色, 播完后由 uiBegin() 接管)
   * rotation 不在这里改: 屏向由 screen_orient.{h,cpp} 统一管理(设计朝向 UI_ROT_DESIGN,
   * 倒着拿时 3)。开机时 setup() 已按 IMU 姿态设好, 这里再设一次会把倒放姿态冲掉。 */
  M5.Display.setColorDepth(16);
  M5.Display.fillScreen(C_BG);
  M5.Display.setBrightness(0);        /* 从全黑淡入 */
  /* 关键: pushImage(uint16_t*) 默认按"字节交换"(swap565)格式解读数组,
   * 我们的 kAvatar 是原生 RGB565, 必须打开 swap 才能颜色正确。
   * (与本工程 test/game/dice-game.ino 的注释一致: "need to be set true")
   * 对文字/sprite 无影响(spr.pushSprite 走自己的转换路径)。 */
  M5.Display.setSwapBytes(true);

  /* 品牌两行的排版(先量宽再居中) */
  useBigFont();
  const int br1_w = (int)M5.Display.textWidth(br1);   /* 每字符 16px, 2x */
  int br1_x = COL_X + (COL_W - br1_w) / 2;
  if (br1_x < COL_X) br1_x = COL_X;
  const int br2_cjk_w = 2 * GLYPH_W;                  /* 创客两个字 */
  const int br2_w = br2_cjk_w + br2_len * 16;         /* + ASCII 大字 */
  int br2_x = COL_X + (COL_W - br2_w) / 2;
  if (br2_x < COL_X) br2_x = COL_X;
  useSmallFont();

  const uint32_t t0 = millis();
  uint32_t t_last_text = 0;          /* 品牌文字全部画完的时刻(用于收尾保持) */

#if UI_SPLASH_EXTRA
  bool bg_done = false, hint_done = false, bar_done = false, proj_done = false;
  bool keep_done = false;
#else
  bool ver_done = false;             /* 清爽版: 版本行是否已画 */
#endif
  bool frame_done = false, text_done = false;
  int  av_n    = 0;                  /* 头像已显示行数 */
  int  br1_n   = 0;                  /* 第一行已画字符数 */
  int  br2_n   = 0;                  /* 第二行"已画项数": 0=创 1=客 >=2 为 ASCII 字符序号 */
  bool skipped = false;

  for (;;) {
    const uint32_t el = millis() - t0;
    float p = (float)el / (float)total;
    if (p > 1.0f) p = 1.0f;          /* 推进阶段封顶; 收尾由下面的"保持"决定 */

#if UI_SPLASH_SKIP_BTN_A
    M5.update();
    if (M5.BtnA.wasPressed()) { skipped = true; break; }
#endif

    /* ---- 背光淡入(0~250ms) ---- */
    int br = (int)(el * 128u / 250u);
    if (br > 128) br = 128;
    M5.Display.setBrightness(br);

#if UI_SPLASH_EXTRA
    /* ---- 顶/底装饰线 ---- */
    if (!bg_done) {
      bg_done = true;
      M5.Display.drawFastHLine(0, 0, 240, C_FRM);
      M5.Display.drawFastHLine(0, 133, 240, C_FRM);
    }

    /* ---- 右上角跳过提示 ---- */
# if UI_SPLASH_SKIP_HINT
    if (!hint_done && p >= 0.02f) {
      hint_done = true;
      drawRight("A=SKIP", 236, 3, C_DIM);
    }
# endif

    /* ---- 进度条外框 ---- */
    if (!bar_done && p >= 0.05f) {
      bar_done = true;
      M5.Display.drawRect(BAR_X, BAR_Y, BAR_W, BAR_H, C_DIM);
    }
#endif  /* UI_SPLASH_EXTRA */

    /* ---- 头像逐行扫描显示 ---- */
    if (p > T_AV0) {
      int target = (int)((p - T_AV0) / (T_AV1 - T_AV0) * (float)AVATAR_H);
      if (target > AVATAR_H) target = AVATAR_H;
      while (av_n < target) {
        M5.Display.pushImage(AV_X, AV_Y + av_n, AVATAR_W, 1,
                             &kAvatar[av_n * AVATAR_W]);
        ++av_n;
      }
      if (av_n >= AVATAR_H && !frame_done) {
        frame_done = true;
        M5.Display.drawRect(AV_FRAME_X, AV_FRAME_Y, AV_FRAME_W, AV_FRAME_H, C_FRM);
      }
    }

    /* ---- 品牌第一行 "DLGG"(打字机) ---- */
    if (p > T_B10 && br1_n < br1_len) {
      int target = (int)((p - T_B10) / (T_B11 - T_B10) * (float)br1_len);
      if (target > br1_len) target = br1_len;
      useBigFont();
      M5.Display.setTextColor(C_TXT, C_BG);
      while (br1_n < target) {
        char c[2] = { br1[br1_n], 0 };
        M5.Display.drawString(c, br1_x + br1_n * 16, BR1_Y);
        ++br1_n;
      }
      useSmallFont();
    }

    /* ---- 品牌第二行 "创客DIY"(打字机: 创 客 D I Y) ---- */
    if (p > T_B20 && br2_n < br2_len + 2) {
      int target = (int)((p - T_B20) / (T_B21 - T_B20) * (float)(br2_len + 2));
      if (target > br2_len + 2) target = br2_len + 2;
      while (br2_n < target) {
        if (br2_n == 0)      drawGlyph(kGlyphChuang, br2_x, BR2_Y, C_TXT);
        else if (br2_n == 1) drawGlyph(kGlyphKe, br2_x + GLYPH_W, BR2_Y, C_TXT);
        else {
          useBigFont();
          M5.Display.setTextColor(C_TXT, C_BG);
          char c[2] = { br2[br2_n - 2], 0 };
          M5.Display.drawString(c, br2_x + br2_cjk_w + (br2_n - 2) * 16, BR2_Y);
          useSmallFont();
        }
        ++br2_n;
      }
    }

#if !UI_SPLASH_EXTRA
    /* ---- 工程名 + 版本(清爽版) ----
     * 品牌第二行全部画完后再出现(避免打字机中途冒出来);
     * 画完这一行才开始"定格计时", 见下面的 all_text_shown。 */
    if (!ver_done && br2_n >= br2_len + 2) {
      ver_done = true;
      char buf[32];
      snprintf(buf, sizeof(buf), "%s %s", UI_SPLASH_PROJECT, UI_SPLASH_VERSION);
      drawCenteredInCol(buf, VER_Y, C_DIM);
    }
#endif

#if UI_SPLASH_EXTRA
    /* ---- 工程名 + 版本 ---- */
    if (!proj_done && p >= T_PROJ) {
      proj_done = true;
      char buf[32];
      snprintf(buf, sizeof(buf), "%s  %s", UI_SPLASH_PROJECT, UI_SPLASH_VERSION);
      drawCenteredInCol(buf, PROJ_Y, C_DIM);
    }

    /* ---- 标定前提提示(旧版的最后一行文字) ---- */
    if (!keep_done && p >= T_KEEP) {
      keep_done = true;
      drawCenteredInCol("KEEP FLAT & STILL", KEEP_Y, C_WARN);
    }

    /* ---- 进度条填充(每帧按比例重画, 颜色不变所以不会闪) ---- */
    if (p > 0.05f) {
      int w = (int)((float)(BAR_W - 2) * p);
      if (w > 0) M5.Display.fillRect(BAR_X + 1, BAR_Y + 1, w, BAR_H - 2, C_ACC);
    }
#endif  /* UI_SPLASH_EXTRA */

    /* ---- 全部文字画完 -> 开始定格计时 ---- */
    bool all_text_shown = (br2_n >= br2_len + 2);
#if UI_SPLASH_EXTRA
    all_text_shown = all_text_shown && keep_done;
#else
    all_text_shown = all_text_shown && ver_done;   /* 版本行也要画完 */
#endif
    if (!text_done && all_text_shown) {
      text_done = true;
      t_last_text = millis();
    }

    /* ---- 收尾判定 ----
     * 文字全部出现之后定格 UI_SPLASH_HOLD_MS, 再切到测量页。
     * (不用 el>=total 退出: 那样最后几个字会"一闪而过"看不清。) */
    if (text_done) {
      if (millis() - t_last_text >= (uint32_t)UI_SPLASH_HOLD_MS) break;
    } else if (el >= total + 3000u) {
      break;                          /* 安全阀: 万一某阶段没触发也不会卡死 */
    }

    delay(4);
  }

  /* 保持结束: 不做闪屏, 直接交还给测量页。
   * setSwapBytes 只为头像 pushImage 打开, UIv1 主界面走 sprite, 这里关回去。 */
  useSmallFont();
  M5.Display.setTextColor(C_TXT, C_BG);
  M5.Display.setBrightness(128);
  M5.Display.setSwapBytes(false);
  return skipped;
#endif  /* UI_SPLASH_ENABLE */
}

}  // namespace splash
