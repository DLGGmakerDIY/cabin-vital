# -*- coding: utf-8 -*-
"""
StickC Plus 体征 UI —— v3.1 预览（与 src/UIv1/ui_v1.cpp 实现**逐像素对齐**）

v3.1 反改要点（按最新程序反推，不再近似）：
  - 文字全部用**真实 GFXfont 位图**渲染：
      FSSB9  <- M5GFX FreeSansBold9pt7b.h（cap 13px，全部小字）
      数字   <- include/Digits48pt7b.h（cap 35px，大数字）
  - 几何参数逐行照 ui_v1.cpp 抄：电池 nseg=1+pct*2/100 / right=240 / minX=170、
    徽章 x+4 y+70 圆点 r2@(x+8,y+7)、分隔线 y+22 x+8->x+58、图标 36px@(x+66,y+7)、
    大数字基线 y+62、单位顶 y+49（**恒白**，不再随状态变灰）、
    状态栏文字按最长句缩放（maxW=191，文字 x=26 到 217）+ "!" 用两块 BG 色矩形画。
  - 图标 64->36 用与固件相同的 2x2 超采样 + luma>90 阈值 + 40% 墨量判定。
  - 状态语义照固件：weak 数值保留调暗 DIMNUM(128,140,152) 且**图标仍彩色**、
    徽章 MUTED；nofinger/sensor 图标灰、"--" 灰。
  - 方案 B3（血氧主环）未实现，保留旧版近似画法仅作备选参考。

用法： python render_ui_v3.py
"""

import os
import re
import struct
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
STICK = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
INC = os.path.join(STICK, "include")
M5GFX_FF = "D:/DLGG/test/PIO/M5stickCPlus_PIO/lib/M5GFX-0.1.12/src/lgfx/Fonts/GFXFF"

W, H = 240, 135
S = 6
FONT_DIR = "C:/Windows/Fonts"

# ------- 配色：与 ui_v1.cpp RGB8 常量逐值一致 -------
BG     = (13, 17, 23)
PANEL  = (24, 30, 39)
TRACK  = (45, 55, 68)
LINE   = (38, 48, 60)
TEAL   = (0, 224, 200)
BLUE   = (78, 154, 255)
RED    = (255, 71, 87)
GREEN  = (0, 200, 100)
AMBER  = (255, 178, 44)
WHITE  = (240, 244, 248)
MUTED  = (148, 160, 172)
GRAY   = (96, 106, 118)
DIMNUM = (128, 140, 152)   # ui_v1.cpp C_DIMNUM

# 状态表：与 ui_v1.cpp kStates 同序同文案（下标即 VitalState 枚举值）
STATES = {
    # key: (状态栏颜色, 文案, 数值是否可用)
    "measuring": (GREEN, "MEASURING - HOLD STILL", True),
    "nofinger":  (AMBER, "PLACE FINGER ON SENSOR", False),
    "sensor":    (RED,   "SENSOR NOT FOUND", False),
    "weak":      (AMBER, "WEAK SIGNAL - PRESS GENTLY", True),
}

# ============================ 真实 GFXfont 位图渲染 ============================
class GFXFont:
    """解析 Adafruit GFXfont 格式头文件，按位图逐像素绘制（1 glyph bit = 1 设备像素）"""

    def __init__(self, path, name):
        src = open(path, "r", encoding="utf-8", errors="ignore").read()
        mb = re.search(r"const uint8_t %sBitmaps\[\]\s*PROGMEM\s*=\s*\{(.*?)\};" % name, src, re.S)
        self.data = [int(t, 16) for t in re.findall(r"0x([0-9A-Fa-f]{2})", mb.group(1))]
        mg = re.search(r"const GFXglyph %sGlyphs\[\]\s*PROGMEM\s*=\s*\{(.*?)\};" % name, src, re.S)
        rows = re.findall(r"\{\s*(\d+)\s*,\s*(\d+)\s*,\s*(\d+)\s*,\s*(\d+)\s*,\s*(-?\d+)\s*,\s*(-?\d+)\s*\}",
                          mg.group(1))
        self.glyphs = [tuple(int(v) for v in r) for r in rows]  # off,w,h,xAdv,xOff,yOff
        mfirst = re.search(r"\(GFXglyph\s*\*\s*\)\s*\w+\s*,\s*(0x[0-9A-Fa-f]+|\d+)\s*,", src)
        self.first = int(mfirst.group(1), 0)
        # cap 高 = 全部 glyph 最大 -yOffset（与 M5GFX GFXfont::getDefaultMetric 一致）
        self.cap = max(-g[5] for g in self.glyphs)

    def glyph(self, ch):
        idx = ord(ch) - self.first
        if 0 <= idx < len(self.glyphs):
            return self.glyphs[idx]
        return self.glyphs[0]

    def width(self, s):
        return sum(self.glyph(c)[3] for c in s)


F9 = GFXFont(os.path.join(M5GFX_FF, "FreeSansBold9pt7b.h"), "FreeSansBold9pt7b")   # FSSB9, cap 13
FDIG = GFXFont(os.path.join(INC, "Digits48pt7b.h"), "Digits48pt7b")                # 数字, cap 35


class Scr:
    def __init__(self, state="measuring", battery=78, charging=False):
        self.im = Image.new("RGB", (W * S, H * S), BG)
        self.d = ImageDraw.Draw(self.im)
        self.state = state
        self.bat_pct = battery
        self.charging = charging

    def k(self, v):
        return int(round(v * S))

    def rect(self, x, y, w, h, fill=None, outline=None, r=0, width=1):
        box = [self.k(x), self.k(y), self.k(x + w) - 1, self.k(y + h) - 1]
        if r:
            self.d.rounded_rectangle(box, radius=self.k(r), fill=fill, outline=outline,
                                     width=max(1, int(self.k(width))))
        else:
            self.d.rectangle(box, fill=fill, outline=outline, width=max(1, int(self.k(width))))

    def fill_circle(self, cx, cy, r, fill):
        self.d.ellipse([self.k(cx - r), self.k(cy - r), self.k(cx + r) - 1, self.k(cy + r) - 1],
                       fill=fill)

    def line(self, x1, y1, x2, y2, fill, w=1):
        self.d.line([(self.k(x1), self.k(y1)), (self.k(x2), self.k(y2))], fill=fill,
                    width=max(1, int(self.k(w))))

    def font(self, pt, bold=True, cjk=False, raw=False):
        """旧版近似字体，仅供未实现的方案 B3 备选图使用"""
        px = int(round(pt * 4 / 3 * (1 if raw else S)))
        path = os.path.join(FONT_DIR, "msyhbd.ttc" if (cjk and bold) else
                            ("msyh.ttc" if cjk else ("arialbd.ttf" if bold else "arial.ttf")))
        return ImageFont.truetype(path, px)

    def tw(self, s, f):
        return self.d.textlength(s, font=f) / S

    def text(self, x, y, s, f, fill, anchor="ls"):
        """旧版近似字体绘制（仅供 B3 备选图）"""
        self.d.text((self.k(x), self.k(y)), s, font=f, fill=fill, anchor=anchor)

    # ---- GFXfont 绘制：基线定位（glyph bit -> 1 设备像素） ----
    def text_baseline(self, x, ybase, s, fnt, color):
        bx = float(x)
        for ch in s:
            off, w, h, xadv, xoff, yoff = fnt.glyph(ch)
            if w and h:
                # Adafruit GFXfont：位跨行连续打包（MSB first），不按行对齐字节
                ptr, bits, cnt = off, 0, 0
                for r in range(h):
                    for c in range(w):
                        if cnt == 0:
                            bits = fnt.data[ptr]
                            ptr += 1
                            cnt = 8
                        if bits & 0x80:
                            px, py = bx + xoff + c, ybase + yoff + r
                            self.d.rectangle([self.k(px), self.k(py),
                                              self.k(px + 1) - 1, self.k(py + 1) - 1],
                                             fill=color)
                        bits = (bits << 1) & 0xFF
                        cnt -= 1
            bx += xadv
        return bx - x  # 前进宽度

    def text_top(self, x, top, s, fnt, color):
        """M5GFX drawString 顶部定位语义：baseline = top + cap"""
        return self.text_baseline(x, top + fnt.cap, s, fnt, color)

    def text_scaled(self, x, baseline_y, s, fnt, color, scale):
        """setTextSize(scale) 等效：1 设备像素画好后 NEAREST 放大（同 LGFX 邻近缩放）。

        画布本身已经是 S 倍超采样，贴上去时要再乘 S。只乘 scale 会让
        状态栏和三位数字比真机小 S 倍。
        """
        if scale >= 0.999:
            return self.text_baseline(x, baseline_y, s, fnt, color)
        pad = 2
        src_w = int(fnt.width(s)) + pad
        src_h = fnt.cap + pad
        img = Image.new("RGBA", (src_w, src_h), (0, 0, 0, 0))
        tmp = Scr.__new__(Scr)
        tmp.im, tmp.d = img, ImageDraw.Draw(img)
        tmp.k = lambda v: int(round(v))
        tmp.text_baseline(0, fnt.cap, s, fnt, color + (255,))
        img = img.resize((max(1, int(round(src_w * scale * S))),
                          max(1, int(round(src_h * scale * S)))),
                         Image.NEAREST)
        self.im.paste(img, (self.k(x), self.k(baseline_y - fnt.cap * scale)), img)
        return fnt.width(s) * scale


# ============================ 图标：与固件 buildIcon 完全同算法 ============================
def load_icon_raw(path):
    """解析 GIMP C-source RGB565（低字节在前），返回 64*64 个 uint16"""
    src = open(path, "r", encoding="utf-8", errors="ignore").read()
    body = "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', src))
    raw = body.encode("latin-1", "backslashreplace").decode("unicode_escape").encode("latin-1")
    return [struct.unpack_from("<H", raw, i * 2)[0] for i in range(64 * 64)]


RAW_HR = load_icon_raw(os.path.join(INC, "heartrate_hex.h"))
RAW_O2 = load_icon_raw(os.path.join(INC, "oxygen_hex.h"))


def icon_to_rgba(raw):
    """旧版 B3 备选图用的 RGBA 视图"""
    img = Image.new("RGBA", (64, 64), (0, 0, 0, 0))
    px = img.load()
    for i, v in enumerate(raw):
        r = ((v >> 11) & 0x1F) * 255 // 31
        g = ((v >> 5) & 0x3F) * 255 // 63
        b = (v & 0x1F) * 255 // 31
        px[i % 64, i // 64] = (r, g, b, 0 if (r + g + b) < 24 else 255)
    return img


ICON_HR, ICON_O2 = icon_to_rgba(RAW_HR), icon_to_rgba(RAW_O2)


def tint(img, color):
    solid = Image.new("RGBA", img.size, color + (255,))
    solid.putalpha(img.split()[3])
    return solid


def blend(c, base=BG, k=0.18):
    """ui_v1.cpp mix(fg,bg,18) 同式"""
    return tuple(int(c[i] * k + base[i] * (1 - k)) for i in range(3))


def build_icon(raw, color, sz=36):
    """逐行移植 ui_v1.cpp buildIcon：2x2 超采样、luma565=r*4+g*2+b>90、墨量>=1.6/4"""
    sw = sh = 64
    out = []
    for y in range(sz):
        row = []
        for x in range(sz):
            acc = 0.0
            for sy in (0, 1):
                for sx in (0, 1):
                    fx = (x + (sx + 0.5) / 2.0) * sw / sz
                    fy = (y + (sy + 0.5) / 2.0) * sh / sz
                    v = raw[int(fy) * sw + int(fx)]
                    r, g, b = (v >> 11) & 0x1F, (v >> 5) & 0x3F, v & 0x1F
                    acc += 1.0 if (r * 4 + g * 2 + b) > 90 else 0.0
            row.append(color if acc >= 1.6 else None)
        out.append(row)
    return out


def blit_icon(sc, icon, x, y, dst):
    """ui_v1.cpp blitIconBox 同式：IconBuf(36) 最近邻缩到 dst"""
    sz = 36
    for j in range(dst):
        sy = j * sz // dst
        for i in range(dst):
            p = icon[sy][i * sz // dst]
            if p is None:
                continue
            sc.rect(x + i, y + j, 1, 1, fill=p)


# ---- 预渲染 4 份（同 uiBegin）：正常态语义色、灰态 ----
ICON_O2_OK = build_icon(RAW_O2, BLUE)
ICON_HR_OK = build_icon(RAW_HR, RED)
ICON_O2_GRAY = build_icon(RAW_O2, GRAY)
ICON_HR_GRAY = build_icon(RAW_HR, GRAY)


def classify(kind, v):
    """ui_v1.cpp classifySpo2 / classifyHr 同阈值"""
    if v is None:
        return "--", GRAY
    if kind == "spo2":
        if v >= 95: return "NORMAL", GREEN
        if v >= 90: return "LOW", AMBER
        return "CRITICAL", RED
    if 60 <= v <= 100: return "NORMAL", GREEN
    return ("HIGH", AMBER) if v > 100 else ("LOW", AMBER)


# ============================ 电池（逐行照 drawBattery） ============================
def draw_battery(sc, pct, charging=False):
    segc = GREEN
    if pct <= 15: segc = RED
    elif pct <= 40: segc = AMBER
    buf = "%d%%" % pct
    iw = F9.width(buf)
    icon_w, right, top, min_x = 22, 240, 4, 170
    text_x = right - iw
    x0 = text_x - 6 - icon_w
    if x0 < min_x:
        x0 = min_x
    if text_x < x0 + icon_w + 2:
        text_x = x0 + icon_w + 2
    if text_x + iw > right:
        text_x = right - iw
    sc.rect(x0, top, 20, 11, outline=MUTED, r=2, width=1)
    sc.rect(x0 + 20, top + 3, 2, 5, fill=MUTED)            # 正极凸起
    nseg = (1 + pct * 2 // 100) if pct > 0 else 0           # 固件整型除法
    for i in range(3):
        sc.rect(x0 + 3 + i * 5, top + 3, 4, 6,
                fill=(segc if i < nseg else TRACK))
    if charging:
        # 框内 5×5、1px 笔画，不用 9pt "+"
        cx, cy = x0 + 10, top + 5
        sc.rect(cx - 2, cy, 5, 1, fill=WHITE)
        sc.rect(cx, cy - 2, 1, 5, fill=WHITE)
    # 文字与电池框垂直居中：框 y4..15 中心 9.5，FSSB9 ink 顶偏 1px → top=2 时 ink 3..16
    sc.text_top(text_x, top - 2, buf, F9, WHITE)


# ============================ 状态徽章（逐行照 drawChip） ============================
def draw_chip(sc, x, y, txt, color, max_right):
    """照 drawChip：超宽时缩小文字，胶囊右缘停在 max_right"""
    has_dot = (txt != "--")
    lead = 13 if has_dot else 9
    tail = 8
    tw = F9.width(txt)
    chip_w = lead + tw + tail
    scale = 1.0
    limit = max_right - x
    if limit > 0 and chip_w > limit and tw > 0:
        max_tw = limit - lead - tail
        if max_tw < 8:
            max_tw = 8
        scale = float(max_tw) / tw
        chip_w = limit
    sc.rect(x, y, chip_w, 15, fill=blend(color), r=7)
    if has_dot:
        sc.fill_circle(x + 8, y + 7, 2, color)
    if scale >= 0.999:
        sc.text_top(x + lead, y + 1, txt, F9, color)
    else:
        box_h = int(F9.cap * scale + 0.5)
        top = y + (15 - box_h) // 2
        sc.text_scaled(x + lead, top + F9.cap * scale, txt, F9, color, scale)


# ============================ 状态栏（逐行照 drawStatusBar） ============================
def draw_led_mode(sc, espnow):
    """LED 模式指示（照固件 drawLedMode）：heartbeat=心电波形 / espnow=上行箭头"""
    cy = H - 24 + 12
    if not espnow:
        for a, b in (((219, cy), (222, cy)), ((222, cy), (224, cy - 5)),
                     ((224, cy - 5), (226, cy + 4)), ((226, cy + 4), (228, cy)),
                     ((228, cy), (234, cy))):
            sc.line(a[0], a[1], b[0], b[1], GREEN, 1)
    else:
        sc.d.polygon([(sc.k(223), sc.k(cy - 2)), (sc.k(231), sc.k(cy - 2)),
                      (sc.k(227), sc.k(cy - 6))], fill=TEAL)
        sc.rect(226, cy - 2, 3, 8, fill=TEAL)


def draw_status_bar(sc, state, led_espnow=False):
    color, msg, _ = STATES[state]
    y0 = H - 24
    sc.rect(0, y0, W, 24, fill=blend(color))
    sc.rect(0, y0, W, 1, fill=color)
    cy = y0 + 12
    if state == "measuring":
        sc.fill_circle(13, cy, 4, color)
    else:
        sc.d.polygon([(sc.k(13), sc.k(cy - 6)), (sc.k(20), sc.k(cy + 5)),
                      (sc.k(6), sc.k(cy + 5))], fill=color)
        # 三角里的 "!" 用两块 BG 色矩形（同固件，不用字体）
        sc.rect(12, cy - 3, 2, 5, fill=BG)
        sc.rect(12, cy + 3, 2, 2, fill=BG)
    # 按最长一句缩放（固件同式：maxW = 217-26，右侧给 LED 指示留位）
    text_x, max_w = 26, 217 - 26
    max_tw = max(F9.width(sp[1]) for sp in STATES.values())
    scale = (float(max_w) / max_tw) if max_tw > max_w else 1.0
    box_h = int(F9.cap * scale + 0.5)
    top = y0 + (24 - box_h) // 2
    sc.text_scaled(text_x, top + F9.cap * scale, msg, F9, color, scale)
    draw_led_mode(sc, led_espnow)


# ============================ 单张卡片（逐行照 drawCard） ============================
CARD_Y, CARD_H, CARD_W = 18, 90, 108
CARD_X = (6, 126)


def draw_card(sc, card, label, icon, value, unit, num_col, chip_txt, chip_col):
    x, y = CARD_X[card], CARD_Y
    sc.rect(x, y, CARD_W, CARD_H, fill=PANEL, outline=LINE, r=6, width=1)
    sc.text_top(x + 10, y + 3, label, F9, MUTED)            # 预览基线 y+16

    raw_w = FDIG.width(value)
    unit_w = F9.width(unit)
    icon_left = x + 66
    wide = (x + 10 + raw_w > icon_left - 2)

    sep_r = (x + CARD_W - 28) if wide else (x + 58)
    sc.rect(x + 8, y + 22, sep_r - (x + 8), 1, fill=LINE)
    if wide:
        blit_icon(sc, icon, x + CARD_W - 8 - 18, y + 2, 18)
    else:
        blit_icon(sc, icon, x + 66, y + 7, 36)

    num_x = (x + 4) if wide else (x + 10)
    right_limit = x + CARD_W - 3
    max_num_w = max(8, right_limit - num_x - 4 - unit_w)
    scale = 1.0
    if wide and raw_w > max_num_w and raw_w > 0:
        scale = float(max_num_w) / raw_w
    num_cap = 35
    num_top = y + 62 - int(num_cap * scale + 0.5)           # 预览基线 y+62
    sc.text_scaled(num_x, num_top + num_cap * scale, value, FDIG, num_col, scale)
    sc.text_top(num_x + FDIG.width(value) * scale + 4, y + 49, unit, F9, WHITE)  # 恒白

    draw_chip(sc, x + 4, y + 70, chip_txt, chip_col, x + CARD_W - 2)


# ============================ 方案 A3：双卡片（= 实现版） ============================
def render_a3(state="measuring", led_espnow=False):
    sc = Scr(state=state)
    _, _, data_ok = STATES[state]
    ok = (state == "measuring")
    weak = (state == "weak")
    dead = (state in ("nofinger", "sensor"))

    # ---- 顶行：品牌字（top=0 -> 基线13）+ 电池 ----
    sc.text_baseline(8, 13, "cabin-vital", F9, TEAL)
    sc.text_baseline(8 + F9.width("cabin-vital "), 13, "stickC+", F9, MUTED)
    draw_battery(sc, 78)

    # ---- 数值呈现（照 uiDraw）：measuring 实值 / weak 上次值调暗 / 其余 "--" ----
    spo2 = 98 if (ok or weak) else None
    hr = 72 if (ok or weak) else None
    spo2_s = ("98" if spo2 and spo2 <= 99 else "--") if spo2 else "--"  # >99 显示 99，98 不受影响
    hr_s = ("%d" % hr) if hr else "--"

    num_col_spo2 = BLUE if ok else (DIMNUM if weak else GRAY)
    num_col_hr = RED if ok else (DIMNUM if weak else GRAY)

    # ---- 徽章（照 uiDraw 分支） ----
    if not ok and not weak:
        chip_spo2 = chip_hr = "--"
        col_spo2 = col_hr = GRAY
    elif (spo2 is None or spo2 <= 0) and (hr is None or hr <= 0):
        chip_spo2 = chip_hr = "--"
        col_spo2 = col_hr = MUTED if weak else GRAY
    else:
        chip_spo2, col_spo2 = classify("spo2", spo2) if spo2 else ("--", GRAY)
        chip_hr, col_hr = classify("hr", hr) if hr else ("--", GRAY)
        if weak:
            col_spo2 = col_hr = MUTED

    draw_card(sc, 0, "SpO2", ICON_O2_GRAY if dead else ICON_O2_OK,
              spo2_s, "%", num_col_spo2, chip_spo2, col_spo2)
    draw_card(sc, 1, "HR", ICON_HR_GRAY if dead else ICON_HR_OK,
              hr_s, "bpm", num_col_hr, chip_hr, col_hr)

    draw_status_bar(sc, state, led_espnow)
    return sc.im


# ============================ 方案 B3：血氧主环（未实现的备选，旧版近似画法） ============================
def render_b3(state="measuring"):
    sc = Scr(state=state)
    _, _, data_ok = STATES[state]
    f9, f28, f12 = sc.font(13), sc.font(28), sc.font(12)
    sc.text(8, 13, "cabin-vital", f9, TEAL)
    sc.text(8 + sc.tw("cabin-vital ", f9), 13, "stickC+", f9, MUTED)

    pct_n = 78
    col = GREEN if pct_n > 40 else (AMBER if pct_n > 15 else RED)
    iw = sc.tw("%d%%" % pct_n, f12)
    x0 = 240 - iw - 8 - 22
    sc.rect(x0, 4, 20, 11, outline=MUTED, r=2, width=1)
    sc.rect(x0 + 20, 7.5, 2, 4, fill=MUTED)
    nseg = max(0, min(3, int(round(pct_n / 100.0 * 3))))
    for i in range(3):
        sc.rect(x0 + 2.5 + i * 5, 6.5, 4, 6, fill=(col if i < nseg else TRACK))
    sc.text(240, 13.5, "%d%%" % pct_n, f12, WHITE, anchor="rs")

    weak = state == "weak"
    cx, cy, ro, ri = 58, 64, 43, 32
    span, start = 240, 150
    spo2v = 98 if data_ok else None
    pct = 0.86 if spo2v is not None else 0.0
    box = [sc.k(cx - ro), sc.k(cy - ro), sc.k(cx + ro), sc.k(cy + ro)]
    sc.d.arc(box, start, start + span, fill=TRACK, width=int((ro - ri) * S))
    if pct > 0:
        sc.d.arc(box, start, start + span * pct, fill=BLUE, width=int((ro - ri) * S))

    val = ("%d" % spo2v) if spo2v is not None else "--"
    vcol = (BLUE if not weak else DIMNUM) if data_ok else GRAY
    wv = sc.tw(val, f28)
    sc.text(cx - wv / 2 - 3, cy - 2, val, f28, vcol)
    sc.text(cx + wv / 2 + 1, cy + 1, "%", f12, WHITE if data_ok else GRAY)
    sc.text(cx, cy + 22, "SpO2", f12, MUTED, anchor="ms")

    hrv = 72 if data_ok else None
    ic = tint(ICON_HR.resize((26 * S, 26 * S), Image.LANCZOS), RED if data_ok else GRAY)
    sc.im.paste(ic, (sc.k(112), sc.k(20)), ic)
    sc.text(144, 34, "HR", f12, MUTED)
    hval = ("%d" % hrv) if hrv is not None else "--"
    hcol = (RED if not weak else DIMNUM) if data_ok else GRAY
    sc.text(112, 80, hval, f28, hcol)
    sc.text(112 + sc.tw(hval, f28) + 4, 80, "bpm", f12, WHITE if data_ok else GRAY)
    wtxt, wcol = classify("hr", hrv) if data_ok else ("--", GRAY)
    if weak:
        wcol = MUTED
    chip(sc, 112, 86, wtxt, wcol)

    sc.status_bar_b3()
    return sc.im


def chip(sc, x, y, txt, color):
    """B3 备选图用旧版徽章（近似字体）"""
    f = sc.font(13)
    has_dot = txt != "--"
    tx = x + 13 if has_dot else x + 9
    w = (13 if has_dot else 9) + sc.tw(txt, f) + 8
    sc.rect(x, y, w, 15, fill=blend(color), r=7)
    if has_dot:
        sc.d.ellipse([sc.k(x + 6), sc.k(y + 5.5), sc.k(x + 10), sc.k(y + 9.5)], fill=color)
    sc.text(tx, y + 11.5, txt, f, color)
    return w


def _status_bar_b3(self):
    color, msg, _ = STATES[self.state]
    y0 = H - 24
    self.rect(0, y0, W, 24, fill=blend(color))
    self.line(0, y0, W, y0, color, 1)
    cx, cy = 13, y0 + 12
    if self.state == "measuring":
        self.d.ellipse([self.k(cx - 4), self.k(cy - 4), self.k(cx + 4), self.k(cy + 4)], fill=color)
    else:
        self.d.polygon([(self.k(cx), self.k(cy - 6)), (self.k(cx + 7), self.k(cy + 5)),
                        (self.k(cx - 7), self.k(cy + 5))], fill=color)
        self.text(cx, cy + 4, "!", self.font(8), (13, 17, 23), anchor="ms")
    self.text(26, y0 + 16.5, msg, self.font(10), color)


Scr.status_bar_b3 = _status_bar_b3


def compose(img, caption, out, notes):
    big = img.resize((W * 3, H * 3), Image.LANCZOS)
    small = img.resize((W, H), Image.LANCZOS)
    pad, top = 28, 54
    cw = pad * 2 + max(W * 3, W + 230)
    chh = top + H * 3 + 30 + 20 + H + 30
    canvas = Image.new("RGB", (cw, chh), (245, 246, 248))
    d = ImageDraw.Draw(canvas)
    d.text((pad, 16), caption, font=Scr("measuring").font(14, cjk=True, raw=True),
           fill=(20, 26, 34))
    canvas.paste(big, (pad, top))
    y2 = top + H * 3 + 30
    d.text((pad, y2 - 22), "1:1 真机尺寸（240x135）",
           font=Scr("measuring").font(9, cjk=True, raw=True), fill=(90, 100, 112))
    canvas.paste(small, (pad, y2))
    if notes:
        d.text((pad + W + 26, y2 + 2), notes,
               font=Scr("measuring").font(8, cjk=True, raw=True), fill=(90, 100, 112),
               spacing=7)
    canvas.save(out)
    print("[out] %s %dx%d" % (out, canvas.width, canvas.height))


def states_sheet(out):
    keys = ["measuring", "nofinger", "sensor", "weak"]
    titles = {"measuring": "测量中", "nofinger": "未放手指",
              "sensor": "传感器未连接", "weak": "信号弱"}
    tw_, th_ = W * 2, H * 2
    pad, top = 24, 64
    cw = pad * 3 + tw_ * 2
    chh = top + (th_ + 40) * 2 + 4
    canvas = Image.new("RGB", (cw, chh), (245, 246, 248))
    d = ImageDraw.Draw(canvas)
    d.text((pad, 16), "方案 A3 · 与 src/UIv1 实现逐像素对齐 · 四种状态（2 倍图）",
           font=Scr("measuring").font(14, cjk=True, raw=True), fill=(20, 26, 34))
    for i, k in enumerate(keys):
        im = render_a3(k).resize((tw_, th_), Image.LANCZOS)
        x = pad + (i % 2) * (tw_ + pad)
        y = top + (i // 2) * (th_ + 40)
        d.text((x, y - 24), titles[k], font=Scr("measuring").font(10, cjk=True, raw=True),
               fill=(70, 80, 92))
        canvas.paste(im, (x, y))
    canvas.save(out)
    print("[out] %s %dx%d" % (out, canvas.width, canvas.height))


if __name__ == "__main__":
    print("FSSB9 cap=%d  Digits48 cap=%d" % (F9.cap, FDIG.cap))
    print("F9.width('98%%')=%d  FDIG.width('98')=%d  FDIG.width('--')=%d"
          % (F9.width("78%"), FDIG.width("98"), FDIG.width("--")))

    a = render_a3("measuring")
    compose(a, "方案 A3 · 双卡片（与实现逐像素对齐，测量中）",
            os.path.join(HERE, "preview_v3_A.png"),
            "文字=真实 GFXfont 位图（FSSB9 / Digits48pt7b）\n"
            "几何参数逐行照 src/UIv1/ui_v1.cpp\n"
            "心率=红 血氧=蓝，单位恒白\n"
            "底部 24px 状态栏（最长句自动缩放）\n"
            "右下角 LED 指示：波形=心跳模式 / 箭头=ESP-NOW 模式")
    states_sheet(os.path.join(HERE, "preview_v3_A_states.png"))

    ae = render_a3("measuring", led_espnow=True)
    compose(ae, "方案 A3 · LED 指示：ESP-NOW 发送模式（按 BtnA/BtnB 切换）",
            os.path.join(HERE, "preview_v3_A_espnow.png"),
            "状态栏右缘小图标跟随 LED 模式：\n"
            "心电波形 = 随心跳闪（默认）\n"
            "上行箭头 = ESP-NOW 发送成功时闪")

    b = render_b3("measuring")
    compose(b, "方案 B3 · 血氧主环（未实现备选，旧版近似画法）",
            os.path.join(HERE, "preview_v3_B.png"),
            "仅作备选参考，未写入固件\nA3 才是当前实现")
