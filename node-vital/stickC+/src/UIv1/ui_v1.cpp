// ============================================================================
//  UIv1 绘制实现 —— 方案 A3（Tab5 同风格）
//
//  与 design/render_ui_v3.py 的坐标约定：
//    预览脚本用「基线」定位文字；M5GFX 的 drawString 对 GFXfont 用「顶部」
//    定位（内部用字库最大 cap 高修正），所以这里的 y 均为 drawString 的
//    top 坐标 = 预览基线 - 该字体 cap 高。cap 高：FSSB9=13 / Digits48=35
//    （来源：字形表最大 -yOffset，见 tools/gen_gfx_font.py）。
// ============================================================================

#include <M5Unified.h> // M5Canvas / GFXfont / FreeSans*；必须在字库头、以及会定义宏的驱动头之前
#include <math.h>
#include "ui_v1.h"
#include "Free_Fonts.h"
#include "Digits48pt7b.h"
#include "heartrate_hex.h"
#include "oxygen_hex.h"

// ---------------------------------------------------------------- 配色（888 源值，逐值对齐 Tab5 v2）
struct RGB8
{
    uint8_t r, g, b;
};
static constexpr RGB8 BGc{13, 17, 23}, PANELc{24, 30, 39}, LINEc{38, 48, 60},
    TRACKc{45, 55, 68}, BLUEc{78, 154, 255}, REDc{255, 71, 87},
    GREENc{0, 200, 100}, AMBERc{255, 178, 44}, WHITEc{240, 244, 248},
    MUTEDc{148, 160, 172}, GRAYc{96, 106, 118}, TEALc{0, 224, 200};

static uint16_t to565(const RGB8 &c)
{
    return ((uint16_t)(c.r & 0xF8) << 8) | ((uint16_t)(c.g & 0xFC) << 3) | (c.b >> 3);
}
static uint16_t mix(const RGB8 &fg, const RGB8 &bg, int k) // k: 0~100，fg 占比
{
    RGB8 o;
    o.r = (uint8_t)((fg.r * k + bg.r * (100 - k)) / 100);
    o.g = (uint8_t)((fg.g * k + bg.g * (100 - k)) / 100);
    o.b = (uint8_t)((fg.b * k + bg.b * (100 - k)) / 100);
    return to565(o);
}

// 常用色（uiBegin 里初始化）
static uint16_t C_BG, C_PANEL, C_LINE, C_TRACK, C_BLUE, C_RED, C_GREEN,
    C_AMBER, C_WHITE, C_MUTED, C_GRAY, C_TEAL;
static uint16_t C_DIMNUM; // WeakSignal 时数值的调暗色 (128,140,152)

// ---------------------------------------------------------------- 版面常量（与预览一一对应）
static const int W = 240, H = 135;
static const int CARD_Y = 18, CARD_H = 90, CARD_W = 108;
static const int CARD_X[2] = {6, 126};
static const int SBAR_Y = H - 24; // 状态栏顶 = 111

// 字体别名（cap 高见文件头注释）
#define F_BRAND FSSB9
#define F_LABEL FSSB9
#define F_NUM (&Digits48pt7b)
#define F_UNIT FSSB9
#define F_CHIP FSSB9
#define F_STAT FSSB9

// ---------------------------------------------------------------- 图标：64x64 源 -> 36x36 染色缓存
struct IconBuf
{
    static const int SZ = 36;
    uint16_t px[SZ * SZ]; // 0 = 透明
};

static IconBuf s_iconO2ok, s_iconHRok, s_iconO2gray, s_iconHRgray;

static int luma565(uint16_t v)
{
    int r = (v >> 11) & 0x1F, g = (v >> 5) & 0x3F, b = v & 0x1F;
    return r * 4 + g * 2 + b; // 近似 0..251
}

// GIMP C-source 的 RGB565 是低字节在前，逐字节拼（字符串字面量不对齐，别直接 cast 指针）
static uint16_t srcPixel(const unsigned char *src, int sw, int x, int y)
{
    const unsigned char *p = src + ((size_t)y * sw + x) * 2;
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

static void buildIcon(IconBuf &out, const unsigned char *src, int sw, int sh, uint16_t color)
{
    const float KS = 2.0f; // 2x2 超采样抗锯齿
    for (int y = 0; y < IconBuf::SZ; ++y)
    {
        for (int x = 0; x < IconBuf::SZ; ++x)
        {
            float acc = 0;
            for (int sy = 0; sy < 2; ++sy)
            {
                for (int sx = 0; sx < 2; ++sx)
                {
                    float fx = (x + (sx + 0.5f) / KS) * sw / IconBuf::SZ;
                    float fy = (y + (sy + 0.5f) / KS) * sh / IconBuf::SZ;
                    int ix = (int)fx, iy = (int)fy;
                    if (ix >= sw) ix = sw - 1;
                    if (iy >= sh) iy = sh - 1;
                    acc += (luma565(srcPixel(src, sw, ix, iy)) > 90) ? 1.0f : 0.0f;
                }
            }
            out.px[y * IconBuf::SZ + x] = (acc >= 1.6f) ? color : 0; // >40% ink
        }
    }
}

static void blitIconBox(M5Canvas &c, const IconBuf &ic, int x, int y, int dst)
{
    for (int j = 0; j < dst; ++j)
    {
        int sy = j * IconBuf::SZ / dst;
        int yy = y + j;
        if (yy < 0 || yy >= H) continue;
        for (int i = 0; i < dst; ++i)
        {
            int sx = i * IconBuf::SZ / dst;
            uint16_t p = ic.px[sy * IconBuf::SZ + sx];
            if (p == 0) continue;
            int xx = x + i;
            if (xx < 0 || xx >= W) continue;
            c.drawPixel(xx, yy, p);
        }
    }
}

// ---------------------------------------------------------------- 文字 helper
static int textW(M5Canvas &c, const char *s, const GFXfont *f)
{
    c.setFont(f);
    return c.textWidth(s);
}

static void drawText(M5Canvas &c, const char *s, int x, int top, const GFXfont *f, uint16_t color)
{
    c.setFont(f);
    c.setTextColor(color);
    c.drawString(s, x, top);
}

// ---------------------------------------------------------------- 状态表（与预览 STATES 一致）
struct StateSpec
{
    RGB8 color;
    const char *msg;
};
// 下标必须与 VitalState 枚举一致：0 SensorError / 1 NoFinger / 2 WeakSignal / 3 Measuring
static const StateSpec kStates[] = {
    {REDc, "SENSOR NOT FOUND"},              // SensorError
    {AMBERc, "PLACE FINGER ON SENSOR"},      // NoFinger
    {AMBERc, "WEAK SIGNAL - PRESS GENTLY"},  // WeakSignal
    {GREENc, "MEASURING - HOLD STILL"},      // Measuring
};
static const StateSpec &stateSpec(VitalState st)
{
    return kStates[static_cast<int>(st)];
}

// 医学分级（与 Tab5 阈值一致）
static const char *classifySpo2(int v, RGB8 &col)
{
    if (v >= 95) { col = GREENc; return "NORMAL"; }
    if (v >= 90) { col = AMBERc; return "LOW"; }
    col = REDc;
    return "CRITICAL";
}
static const char *classifyHr(int v, RGB8 &col)
{
    if (v >= 60 && v <= 100) { col = GREENc; return "NORMAL"; }
    col = AMBERc;
    return (v > 100) ? "HIGH" : "LOW";
}

// ---------------------------------------------------------------- 电池（Tab5 分段式）
// 百分号右缘贴屏幕右边（240）。旧锚点 right=232 时，"100%" 比 "78%" 宽，
// 图标会被顶到左边，压住品牌字 "stickC+"。图标最左停在 170（品牌字右缘约 167）。
static void drawBattery(M5Canvas &c, int pct, bool charging)
{
    RGB8 segc = GREENc;
    if (pct <= 15) segc = REDc;
    else if (pct <= 40) segc = AMBERc;

    char buf[8];
    snprintf(buf, sizeof(buf), "%d%%", pct);
    c.setFont(F_UNIT);
    c.setTextSize(1.0f);
    int iw = c.textWidth(buf);
    const int iconW = 22;
    const int right = 240, top = 4;
    const int minX = 170;
    int textX = right - iw;
    int x0 = textX - 6 - iconW;
    if (x0 < minX)
        x0 = minX;
    if (textX < x0 + iconW + 2)
        textX = x0 + iconW + 2;
    if (textX + iw > right)
        textX = right - iw;

    c.drawRoundRect(x0, top, 20, 11, 2, C_MUTED);
    c.fillRect(x0 + 20, top + 3, 2, 5, C_MUTED); // 正极凸起
    int nseg = (pct > 0) ? (1 + pct * 2 / 100) : 0; // 1% 也亮 1 格，避免 0 格怪状
    for (int i = 0; i < 3; ++i)
        c.fillRect(x0 + 3 + i * 5, top + 3, 4, 6, i < nseg ? to565(segc) : C_TRACK);
    if (charging)
    {
        // 9pt 的 "+" 字高 13px，会从 11px 高的电池框掉到卡片上。
        // 改成框内 5×5、1px 笔画，叠在电量格上面。
        const int cx = x0 + 10;
        const int cy = top + 5;
        c.fillRect(cx - 2, cy, 5, 1, C_WHITE);
        c.fillRect(cx, cy - 2, 1, 5, C_WHITE);
    }
    // 文字与电池框垂直居中：框 y4..15 中心 9.5，FSSB9 ink 顶偏 1px → top-2 时 ink 3..16
    drawText(c, buf, textX, top - 2, F_UNIT, C_WHITE);
}

// ---------------------------------------------------------------- 状态徽章（胶囊 + 圆点 + 文字）
// maxRight：胶囊右缘不得超过这里。CRITICAL 比 NORMAL 宽 6px，不缩会鼓出卡片。
static void drawChip(M5Canvas &c, int x, int y, const char *txt, RGB8 col, int maxRight)
{
    bool hasDot = (strcmp(txt, "--") != 0);
    const int lead = hasDot ? 13 : 9;
    const int tail = 8;
    c.setFont(F_CHIP);
    c.setTextSize(1.0f);
    int tw = c.textWidth(txt);
    int chipW = lead + tw + tail;
    float scale = 1.0f;
    int limit = maxRight - x;
    if (limit > 0 && chipW > limit && tw > 0)
    {
        int maxTw = limit - lead - tail;
        if (maxTw < 8) maxTw = 8;
        scale = (float)maxTw / (float)tw;
        chipW = limit;
    }
    c.fillRoundRect(x, y, chipW, 15, 7, mix(col, BGc, 18));
    if (hasDot)
        c.fillCircle(x + 8, y + 7, 2, to565(col));
    if (scale >= 0.999f)
        drawText(c, txt, x + lead, y + 1, F_CHIP, to565(col));
    else
    {
        c.setFont(F_CHIP);
        c.setTextSize(scale);
        c.setTextColor(to565(col));
        const int fontBox = 13;
        int boxH = (int)(fontBox * scale + 0.5f);
        int top = y + (15 - boxH) / 2;
        c.drawString(txt, x + lead, top);
        c.setTextSize(1.0f);
    }
}

// ---------------------------------------------------------------- LED 模式指示（状态栏右缘）
// heartbeat=心电波形（绿）/ espnow=上行箭头（teal），位置 x219..234，垂直居中 cy。
// 12px 见方的小图标，语义与按键切换的两种 LED 行为一一对应（见 main.cpp BtnA/BtnB）。
static void drawLedMode(M5Canvas &c, bool espnow)
{
    const int cy = SBAR_Y + 12;
    if (!espnow)
    {
        // 心电波形：平线 - 上尖峰 - 下回摆 - 平线
        c.drawLine(219, cy, 222, cy, C_GREEN);
        c.drawLine(222, cy, 224, cy - 5, C_GREEN);
        c.drawLine(224, cy - 5, 226, cy + 4, C_GREEN);
        c.drawLine(226, cy + 4, 228, cy, C_GREEN);
        c.drawLine(228, cy, 234, cy, C_GREEN);
    }
    else
    {
        // 上行箭头：三角头 + 杆，表示"数据发出去"
        c.fillTriangle(223, cy - 2, 231, cy - 2, 227, cy - 6, C_TEAL);
        c.fillRect(226, cy - 2, 3, 8, C_TEAL);
    }
}

// ---------------------------------------------------------------- 状态栏
static void drawStatusBar(M5Canvas &c, VitalState st, bool ledEspnow)
{
    const StateSpec &s = stateSpec(st);
    uint16_t col = to565(s.color);
    c.fillRect(0, SBAR_Y, W, 24, mix(s.color, BGc, 18));
    c.fillRect(0, SBAR_Y, W, 1, col);

    const int cy = SBAR_Y + 12; // 123
    if (st == VitalState::Measuring)
    {
        c.fillCircle(13, cy, 4, col);
    }
    else
    {
        c.fillTriangle(13, cy - 6, 20, cy + 5, 6, cy + 5, col);
        // 三角里的 "!" 用两个小矩形画，比塞字体更可控
        c.fillRect(12, cy - 3, 2, 5, C_BG);
        c.fillRect(12, cy + 3, 2, 2, C_BG);
    }
    // FSSB9 画最长一句 "WEAK SIGNAL - PRESS GENTLY" 约 287px，从 x=26 起会超出 240。
    // 四条状态用同一字号，按最长那句缩到状态栏内，避免换状态时字号跳变。
    // 右侧给 LED 模式指示留 219..236 一段，文字到 x=217 为止。
    const int textX = 26;
    const int maxW = 217 - textX;
    c.setFont(F_STAT);
    c.setTextSize(1.0f);
    int maxTw = 0;
    for (const StateSpec &sp : kStates)
    {
        int tw = c.textWidth(sp.msg);
        if (tw > maxTw) maxTw = tw;
    }
    float scale = (maxTw > maxW && maxTw > 0) ? (float)maxW / (float)maxTw : 1.0f;
    c.setTextSize(scale);
    const int fontBox = 13; // FSSB9 最大 cap
    int boxH = (int)(fontBox * scale + 0.5f);
    int top = SBAR_Y + (24 - boxH) / 2;
    c.setTextColor(col);
    c.drawString(s.msg, textX, top);
    c.setTextSize(1.0f);

    drawLedMode(c, ledEspnow);
}

// ---------------------------------------------------------------- 单张卡片
static void drawCard(M5Canvas &c, int card, const char *label, const IconBuf &icon,
                     const char *value, const char *unit, uint16_t numCol,
                     const char *chipTxt, RGB8 chipCol)
{
    const int x = CARD_X[card], y = CARD_Y;
    c.fillRoundRect(x, y, CARD_W, CARD_H, 6, C_PANEL);
    c.drawRoundRect(x, y, CARD_W, CARD_H, 6, C_LINE);

    drawText(c, label, x + 10, y + 3, F_LABEL, C_MUTED);      // 预览基线 16 - cap13

    // 大数字每位前进 27px。"98" 宽 54，停在 36px 图标（x+66）左侧。
    // "100" 宽 81，再加 "%" 会盖住图标并伸出卡片。这种宽度改成满宽排版：
    // 图标缩到标题行右侧，数字保持原尺寸，"%" 紧跟在数字后面、留在卡片内。
    c.setTextSize(1.0f);
    int rawW = textW(c, value, F_NUM);
    int unitW = textW(c, unit, F_UNIT);
    const int iconLeft = x + 66;
    const bool wide = (x + 10 + rawW > iconLeft - 2);

    const int sepR = wide ? (x + CARD_W - 28) : (x + 58);
    c.fillRect(x + 8, y + 22, sepR - (x + 8), 1, C_LINE);
    if (wide)
        blitIconBox(c, icon, x + CARD_W - 8 - 18, y + 2, 18);
    else
        blitIconBox(c, icon, x + 66, y + 7, IconBuf::SZ);

    const int numX = wide ? x + 4 : x + 10;
    const int rightLimit = x + CARD_W - 3;
    int maxNumW = rightLimit - numX - 4 - unitW;
    if (maxNumW < 8) maxNumW = 8;
    float scale = 1.0f;
    if (wide && rawW > maxNumW && rawW > 0)
        scale = (float)maxNumW / (float)rawW;
    c.setFont(F_NUM);
    c.setTextSize(scale);
    int numW = c.textWidth(value);
    const int numCap = 35;
    int numTop = y + 62 - (int)(numCap * scale + 0.5f);       // 预览基线 62
    c.setTextColor(numCol);
    c.drawString(value, numX, numTop);
    c.setTextSize(1.0f);
    drawText(c, unit, numX + numW + 4, y + 49, F_UNIT, C_WHITE);

    drawChip(c, x + 4, y + 70, chipTxt, chipCol, x + CARD_W - 2); // 左缘 4px，右缘留 2px
}

// ---------------------------------------------------------------- 界面 2：心率脉搏波
// 版式与预览 render_hr_curve.py 一致，配色沿用界面 1 / Tab5：
//   面板 PANEL、网格 LINE、品牌 TEAL、心率数字和曲线都是 RED（界面 1 的心率色）、
//   单位白、状态栏同一套。
// 纵轴按最近脉搏峰峰值撑到曲线区约 90% 高。
// 横轴按心率收成大约 5 拍（还没测到心率时按 75bpm，约 4 秒铺满）。
// 写头前面留 WAVE_GAP 列空白；稳态只把这一列推上屏幕。
static const int PLOT_X = 14, PLOT_Y = 52, PLOT_W = 212, PLOT_H = 50;
static const int WAVE_GAP = 8;
static const int NUM_X = 16, NUM_Y = 22;
static const int WAVE_BEATS = 5; // 一屏大约几拍

static int16_t s_wy[PLOT_W];
static int s_head = 0;
static float s_dc = 0;
static float s_peak = 800.f;          // |AC| 峰值包络，用来撑满纵轴
static bool s_agcInit = false;
static float s_colsPerSample = 0.53f; // 100Hz 下每样本前进的列数，0.53 ≈ 4 秒铺满
static float s_colPhase = 0;
static float s_holdAc = 0;            // 两列之间保留幅度最大的一点，免得峰被抽掉
static bool s_holdInit = false;
static uint16_t s_plotColor = 0;
static bool s_waveVisible = false;

static M5Canvas s_col(&M5.Display); // 1 列宽，只推写头
static M5Canvas s_num(&M5.Display); // 心率数字，变值时不整屏重画
static bool s_colOk = false;
static bool s_numOk = false;

struct ChromeSnap
{
    int hr;
    VitalState state;
    bool led;
    int bat;
    bool chg;
    bool valid;
};
static ChromeSnap s_chrome;

static uint16_t waveColor(const UiModel &m)
{
    if (m.state == VitalState::Measuring) return C_RED;
    if (m.state == VitalState::WeakSignal) return C_DIMNUM;
    return C_GRAY;
}

static void waveClearBuf()
{
    for (int i = 0; i < PLOT_W; ++i)
        s_wy[i] = -1;
    s_head = 0;
    s_dc = 0;
    s_peak = 800.f;
    s_agcInit = false;
    s_colsPerSample = 0.53f;
    s_colPhase = 0;
    s_holdAc = 0;
    s_holdInit = false;
}

static void noteChrome(const UiModel &m)
{
    s_chrome.hr = m.hr;
    s_chrome.state = m.state;
    s_chrome.led = m.ledEspnow;
    s_chrome.bat = m.battery;
    s_chrome.chg = m.charging;
    s_chrome.valid = true;
    s_plotColor = waveColor(m);
    s_waveVisible = (m.page == 1);
}

// 一列：面板底 + 网格点 + 从上一点连下来的竖段。y 相对曲线区。
static void strokeColumn(M5Canvas &c, int x, int yBase, int col, uint16_t color)
{
    c.drawPixel(x, yBase + PLOT_H / 4, C_LINE);
    c.drawPixel(x, yBase + PLOT_H / 2, C_LINE);
    c.drawPixel(x, yBase + PLOT_H * 3 / 4, C_LINE);
    int y = s_wy[col];
    if (y < 0)
        return;
    int prev = s_wy[(col + PLOT_W - 1) % PLOT_W];
    if (prev >= 0)
    {
        int y0 = prev < y ? prev : y;
        int y1 = prev < y ? y : prev;
        if (y0 < 0) y0 = 0;
        if (y1 > PLOT_H - 1) y1 = PLOT_H - 1;
        c.drawFastVLine(x, yBase + y0, y1 - y0 + 1, color);
    }
    else
        c.drawPixel(x, yBase + y, color);
}

static void pushColumn(int col)
{
    if (!s_colOk || !s_waveVisible)
        return;
    s_col.fillSprite(C_PANEL);
    strokeColumn(s_col, 0, 0, col, s_plotColor);
    s_col.pushSprite(PLOT_X + col, PLOT_Y);
}

static void paintPlot(M5Canvas &c)
{
    c.fillRect(PLOT_X, PLOT_Y, PLOT_W, PLOT_H, C_PANEL);
    c.drawFastHLine(PLOT_X, PLOT_Y + PLOT_H / 4, PLOT_W, C_LINE);
    c.drawFastHLine(PLOT_X, PLOT_Y + PLOT_H / 2, PLOT_W, C_LINE);
    c.drawFastHLine(PLOT_X, PLOT_Y + PLOT_H * 3 / 4, PLOT_W, C_LINE);
    for (int i = 0; i < PLOT_W; ++i)
        strokeColumn(c, PLOT_X + i, PLOT_Y, i, s_plotColor);
}

static void drawWaveValue(M5Canvas &c, int x, int top, const UiModel &m)
{
    bool ok = (m.state == VitalState::Measuring);
    bool weak = (m.state == VitalState::WeakSignal);
    uint16_t numCol = ok ? C_RED : (weak ? C_DIMNUM : C_GRAY);
    uint16_t unitCol = (ok || weak) ? C_WHITE : C_GRAY;
    char buf[8];
    if ((ok || weak) && m.hr > 0)
        snprintf(buf, sizeof(buf), "%d", m.hr);
    else
        strcpy(buf, "--");

    c.setFont(F_NUM);
    c.setTextSize(0.70f);
    c.setTextColor(numCol);
    c.drawString(buf, x, top);
    int nw = c.textWidth(buf);
    c.setTextSize(1.0f);
    drawText(c, "bpm", x + nw + 4, top + 14, F_UNIT, unitCol);
}

// ================================================================ 对外接口
static M5Canvas canvas(&M5.Display);
static bool s_ready = false; // createSprite 成功才可绘制（无 created() 方法，用返回值记录）

static void drawWavePage(const UiModel &m)
{
    canvas.fillRoundRect(6, 18, 228, 92, 6, C_PANEL);
    canvas.drawRoundRect(6, 18, 228, 92, 6, C_LINE);
    s_plotColor = waveColor(m);
    drawWaveValue(canvas, NUM_X, NUM_Y, m);
    paintPlot(canvas);
}

void uiBegin()
{
    C_BG = to565(BGc);
    C_PANEL = to565(PANELc);
    C_LINE = to565(LINEc);
    C_TRACK = to565(TRACKc);
    C_BLUE = to565(BLUEc);
    C_RED = to565(REDc);
    C_GREEN = to565(GREENc);
    C_AMBER = to565(AMBERc);
    C_WHITE = to565(WHITEc);
    C_MUTED = to565(MUTEDc);
    C_GRAY = to565(GRAYc);
    C_TEAL = to565(TEALc);
    C_DIMNUM = to565({128, 140, 152});

    canvas.setColorDepth(16);
    if (!canvas.createSprite(W, H))
    {
        Serial.println("[UI] createSprite(240x135x16) FAILED - not enough RAM!");
        return;
    }
    s_ready = true;

    // 图标预渲染（一次），正常态用语义色、灰态用于无手指/传感器错误
    buildIcon(s_iconO2ok, oxygen.pixel_data, oxygen.width, oxygen.height, C_BLUE);
    buildIcon(s_iconHRok, heartrate.pixel_data, heartrate.width, heartrate.height, C_RED);
    buildIcon(s_iconO2gray, oxygen.pixel_data, oxygen.width, oxygen.height, C_GRAY);
    buildIcon(s_iconHRgray, heartrate.pixel_data, heartrate.width, heartrate.height, C_GRAY);

    waveClearBuf();
    s_plotColor = C_RED;
    s_col.setColorDepth(16);
    s_colOk = s_col.createSprite(1, PLOT_H);
    s_num.setColorDepth(16);
    s_numOk = s_num.createSprite(112, 30); // 盖住三位心率 + bpm，背景是卡片色
    if (!s_colOk)
        Serial.println("[UI] wave column sprite FAILED");
}

void uiDraw(const UiModel &m)
{
    if (!s_ready)
        return;

    canvas.fillSprite(C_BG);

    // ---- 顶行：品牌字 + 电池
    drawText(canvas, "cabin-vital", 8, 0, F_BRAND, C_TEAL);
    drawText(canvas, "stickC+", 8 + textW(canvas, "cabin-vital ", F_BRAND), 0, F_BRAND, C_MUTED);
    drawBattery(canvas, m.battery, m.charging);

    // ---- 数值呈现：Measuring=实值；WeakSignal=上次有效值调暗；其余 "--"
    bool ok = (m.state == VitalState::Measuring);
    bool weak = (m.state == VitalState::WeakSignal);

    static char bSpo2[8], bHr[8];
    // 血氧界面最多两位：100 及以上显示成 99，避免三位数挤版
    int spo2Show = m.spo2;
    if (spo2Show > 99) spo2Show = 99;
    if (ok || weak)
    { // weak 显示上次有效值；还没攒出有效值就先 "--"
        if (spo2Show > 0) snprintf(bSpo2, sizeof(bSpo2), "%d", spo2Show);
        else strcpy(bSpo2, "--");
        if (m.hr > 0) snprintf(bHr, sizeof(bHr), "%d", m.hr);
        else strcpy(bHr, "--");
    }
    else
    {
        strcpy(bSpo2, "--");
        strcpy(bHr, "--");
    }

    uint16_t numColSpo2 = ok ? C_BLUE : (weak ? C_DIMNUM : C_GRAY);
    uint16_t numColHr = ok ? C_RED : (weak ? C_DIMNUM : C_GRAY);

    // 徽章
    const char *chipSpo2, *chipHr;
    RGB8 colSpo2 = GREENc, colHr = GREENc;
    if (!ok && !weak)
    {
        chipSpo2 = chipHr = "--";
        colSpo2 = colHr = GRAYc;
    }
    else if (m.spo2 <= 0 && m.hr <= 0)
    { // weak 但还没有任何有效读数
        chipSpo2 = chipHr = "--";
        colSpo2 = colHr = (weak ? MUTEDc : GRAYc);
    }
    else
    {
        chipSpo2 = (spo2Show > 0) ? classifySpo2(spo2Show, colSpo2) : "--";
        chipHr = (m.hr > 0) ? classifyHr(m.hr, colHr) : "--";
        if (weak)
        {
            colSpo2 = MUTEDc;
            colHr = MUTEDc;
        }
    }

    if (m.page == 0)
    {
        // 图标：无手指/传感器错误 -> 灰
        const bool dead = (m.state == VitalState::NoFinger ||
                           m.state == VitalState::SensorError);
        drawCard(canvas, 0, "SpO2", dead ? s_iconO2gray : s_iconO2ok,
                 bSpo2, "%", numColSpo2, chipSpo2, colSpo2);
        drawCard(canvas, 1, "HR", dead ? s_iconHRgray : s_iconHRok,
                 bHr, "bpm", numColHr, chipHr, colHr);
    }
    else
        drawWavePage(m);

    drawStatusBar(canvas, m.state, m.ledEspnow);
    noteChrome(m);

    canvas.pushSprite(0, 0);
}

void uiWaveReset()
{
    waveClearBuf();
}

void uiWavePush(uint32_t ir, bool draw)
{
    if (!s_ready)
        return;

    float x = (float)ir;
    if (!s_agcInit)
    {
        s_dc = x;
        s_peak = 800.f;
        s_agcInit = true;
    }
    // 直流跟得慢，避免把脉搏本身减掉。100Hz 下 0.004 ≈ 2.5 秒。
    s_dc += (x - s_dc) * 0.004f;
    float ac = x - s_dc;
    float a = fabsf(ac);
    if (a > s_peak)
        s_peak = s_peak * 0.7f + a * 0.3f; // 峰一变高就很快撑开
    else
        s_peak += (a - s_peak) * 0.002f;   // 变小则慢慢收回，免得一屏抽动
    if (s_peak < 200.f)
        s_peak = 200.f;

    if (!s_holdInit || a > fabsf(s_holdAc))
        s_holdAc = ac;
    s_holdInit = true;

    // 横轴：一屏大约 WAVE_BEATS 拍。心率未锁定时按 75bpm。
    int bpm = 75;
    if (heartRateValid())
    {
        int h = getAverageHeartRate();
        if (h >= 40 && h <= 200)
            bpm = h;
    }
    float window = (float)WAVE_BEATS * 60.f / (float)bpm;
    if (window < 2.2f) window = 2.2f; // 不能快过 100Hz 采样
    if (window > 6.f) window = 6.f;
    float target = ((float)PLOT_W / window) / 100.f;
    s_colsPerSample += (target - s_colsPerSample) * 0.02f;

    s_colPhase += s_colsPerSample;
    if (s_colPhase < 1.f)
        return;
    s_colPhase -= 1.f;
    if (s_colPhase > 1.f)
        s_colPhase = 0;
    float acPlot = s_holdAc;
    s_holdAc = 0;
    s_holdInit = false;

    // 峰值打到曲线区约 90% 高度，上下各留 2px
    float n = acPlot / s_peak * 0.90f;
    if (n > 1.f) n = 1.f;
    if (n < -1.f) n = -1.f;
    const int half = PLOT_H / 2 - 2;
    int y = (PLOT_H / 2) - (int)(n * half);
    if (y < 1) y = 1;
    if (y > PLOT_H - 2) y = PLOT_H - 2;

    int drawCol = s_head;
    int eraseCol = (s_head + WAVE_GAP) % PLOT_W;
    s_wy[eraseCol] = -1;
    s_wy[drawCol] = (int16_t)y;
    if (draw && s_waveVisible)
    {
        pushColumn(eraseCol);
        pushColumn(drawCol);
    }
    s_head = (s_head + 1) % PLOT_W;
}

void uiWaveService(const UiModel &m)
{
    if (m.page != 1)
        return;
    // 状态栏、电量、LED 图标变了才整帧重画；心率数字单独推一块
    if (!s_waveVisible || !s_chrome.valid || m.state != s_chrome.state ||
        m.ledEspnow != s_chrome.led || m.battery != s_chrome.bat ||
        m.charging != s_chrome.chg)
    {
        uiDraw(m);
        return;
    }
    if (m.hr != s_chrome.hr)
    {
        s_plotColor = waveColor(m);
        if (s_numOk)
        {
            s_num.fillSprite(C_PANEL);
            drawWaveValue(s_num, 0, 0, m);
            s_num.pushSprite(NUM_X, NUM_Y);
        }
        else
        {
            uiDraw(m);
            return;
        }
        s_chrome.hr = m.hr;
    }
}
