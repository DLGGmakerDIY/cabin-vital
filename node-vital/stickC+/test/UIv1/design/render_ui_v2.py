# -*- coding: utf-8 -*-
"""
StickC Plus 体征 UI —— v2 预览（大字号 + 独立状态栏）

相对 v1 的改动：
  1. 取消顶部标题栏，把高度让给数值：大数字从 23px(cap) 提到约 34px；
  2. 底部固定一条 24px 状态栏，专门显示 测量中 / 未放手指 / 传感器未连接 / 信号弱；
  3. 图标从 24~28px 放大到 34px，标签统一 12pt（原来 8~9pt 太小）。

数字字号说明：真机 FreeSansBold 最大只有 24pt（cap≈23px），要做到 34px
需要自造一套 GFX 数字字库（0-9 % -），这一步放到确认之后实现。

用法： python render_ui_v2.py
"""

import os
import re
import struct
import math
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
STICK = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
INC = os.path.join(STICK, "include")

W, H = 240, 135
S = 6
FONT_DIR = "C:/Windows/Fonts"

BG      = (8, 12, 18)
CARD    = (17, 25, 36)
LINE    = (28, 38, 52)
CYAN    = (34, 211, 238)
CYAN_DIM= (86, 168, 186)
PINK    = (251, 92, 108)
TEXT    = (234, 242, 251)
DIMTXT  = (96, 112, 132)
SUB     = (126, 145, 168)
GREEN   = (52, 211, 153)
AMBER   = (251, 191, 36)
RED     = (248, 113, 113)

STATES = {
    # key: (状态栏颜色, 文案, 数值是否可用)
    "measuring": (GREEN, "MEASURING - HOLD STILL", True),
    "nofinger":  (AMBER, "PLACE FINGER ON SENSOR", False),
    "sensor":    (RED,   "SENSOR NOT FOUND", False),
    "weak":      (AMBER, "WEAK SIGNAL - PRESS GENTLY", True),
}


def font(pt, bold=True, cjk=False, raw=False):
    """pt 按 FreeSans{pt}pt7b 的视觉大小近似：px = pt * 4/3（设备像素）。
    屏幕内容画在 S 倍超采样画布上，必须再乘 S；画布上的标注文字用 raw=True。"""
    px = int(round(pt * 4 / 3 * (1 if raw else S)))
    path = os.path.join(FONT_DIR, "msyhbd.ttc" if (cjk and bold) else
                        ("msyh.ttc" if cjk else ("arialbd.ttf" if bold else "arial.ttf")))
    return ImageFont.truetype(path, px)


def load_icon(path):
    src = open(path, "r", encoding="utf-8", errors="ignore").read()
    body = "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', src))
    raw = body.encode("latin-1", "backslashreplace").decode("unicode_escape").encode("latin-1")[:64 * 64 * 2]
    img = Image.new("RGBA", (64, 64), (0, 0, 0, 0))
    px = img.load()
    for i in range(64 * 64):
        v = struct.unpack_from("<H", raw, i * 2)[0]
        r = ((v >> 11) & 0x1F) * 255 // 31
        g = ((v >> 5) & 0x3F) * 255 // 63
        b = (v & 0x1F) * 255 // 31
        px[i % 64, i // 64] = (r, g, b, 0 if (r + g + b) < 24 else 255)
    return img


ICON_HR = load_icon(os.path.join(INC, "heartrate_hex.h"))
ICON_O2 = load_icon(os.path.join(INC, "oxygen_hex.h"))


def tint(img, color):
    solid = Image.new("RGBA", img.size, color + (255,))
    solid.putalpha(img.split()[3])
    return solid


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

    def line(self, x1, y1, x2, y2, fill, w=1):
        self.d.line([(self.k(x1), self.k(y1)), (self.k(x2), self.k(y2))], fill=fill,
                    width=max(1, int(self.k(w))))

    def text(self, x, y, s, f, fill, anchor="ls"):
        self.d.text((self.k(x), self.k(y)), s, font=f, fill=fill, anchor=anchor)

    def tw(self, s, f):
        return self.d.textlength(s, font=f) / S

    def paste_icon(self, img, x, y, size, color):
        # size 是设备像素，超采样画布上要放大小图标 * S
        ic = tint(img.resize((size * S, size * S), Image.LANCZOS), color)
        self.im.paste(ic, (self.k(x), self.k(y)), ic)

    def battery(self, right=232, top=4):
        pct = self.bat_pct
        col = GREEN if pct > 40 else (AMBER if pct > 15 else RED)
        x, y, w, h = right - 34, top, 22, 11
        self.rect(x, y, w, h, outline=(150, 166, 186), r=2, width=1)
        self.rect(x + w, y + 3.5, 2, 4, fill=(150, 166, 186))
        inner = max(0.0, min(17.0, 17.0 * pct / 100.0))
        if inner >= 1:
            self.rect(x + 2, y + 2, inner, 7, fill=col, r=1)
        self.text(x - 4, y + 9, "%d%%" % pct, font(11), TEXT, anchor="rs")

    def status_bar(self):
        color, msg, _ = STATES[self.state]
        y0 = H - 24
        self.rect(0, y0, W, 24, fill=tuple(int(c * 0.16 + 8 * 0.84) for c in color))
        self.line(0, y0, W, y0, color, 1)
        cx, cy = 13, y0 + 12
        if self.state == "measuring":
            self.d.ellipse([self.k(cx - 4), self.k(cy - 4), self.k(cx + 4), self.k(cy + 4)],
                           fill=color)
        else:   # 感叹号三角
            self.d.polygon([(self.k(cx), self.k(cy - 6)), (self.k(cx + 7), self.k(cy + 5)),
                            (self.k(cx - 7), self.k(cy + 5))], fill=color)
            self.text(cx, cy + 4, "!", font(8), (10, 12, 16), anchor="ms")
        self.text(26, y0 + 16.5, msg, font(10), color)


# ============================ 方案 A2：上下两行取值 ============================
def classify(kind, v):
    """简单的医学分级：返回 (文字, 颜色)"""
    if v is None:
        return "--", DIMTXT
    if kind == "spo2":
        if v >= 95: return "NORMAL", GREEN
        if v >= 90: return "LOW", AMBER
        return "CRITICAL", RED
    else:  # hr
        if 60 <= v <= 100: return "NORMAL", GREEN
        if v > 100: return "HIGH", AMBER
        return "LOW", AMBER


def render_a2(state="measuring"):
    sc = Scr(state=state)
    _, _, data_ok = STATES[state]
    sc.battery(right=232, top=3)

    weak = state == "weak"
    # weak 态：保留上次有效值（整体调暗）；nofinger/sensor 态：数值显示 --
    spo2v = 98 if data_ok else None
    hrv = 72 if data_ok else None
    cards = [
        dict(x=6,   label="SpO2", icon=ICON_O2, accent=CYAN,
             value=("%d" % spo2v) if spo2v is not None else "--", unit="%",
             cls=classify("spo2", spo2v if spo2v else 0) if data_ok else ("--", DIMTXT)),
        dict(x=126, label="HR", icon=ICON_HR, accent=PINK,
             value=("%d" % hrv) if hrv is not None else "--", unit="bpm",
             cls=classify("hr", hrv if hrv else 0) if data_ok else ("--", DIMTXT)),
    ]
    fnum, funit, flabel, fcls = font(36), font(13), font(12), font(11)
    for c in cards:
        x, y, ch = c["x"], 18, 90
        sc.rect(x, y, 108, ch, fill=CARD, outline=(32, 44, 60), r=6, width=1)
        sc.rect(x, y, 3, ch, fill=c["accent"] if data_ok else (60, 72, 88), r=1.5)
        sc.paste_icon(c["icon"], x + 62, y + 8, 36,
                      c["accent"] if data_ok else (70, 84, 100))
        sc.text(x + 10, y + 20, c["label"], flabel, SUB)
        dim = weak
        val_col = (TEXT if not dim else (150, 165, 182)) if data_ok else DIMTXT
        sc.text(x + 10, y + 64, c["value"], fnum, val_col)
        sc.text(x + 10 + sc.tw(c["value"], fnum) + 4, y + 64, c["unit"], funit,
                c["accent"] if (data_ok and not weak) else DIMTXT)
        wtxt, wcol = c["cls"]
        if dim:
            wcol = (120, 134, 150)
        sc.text(x + 10, y + 82, wtxt, fcls, wcol)

    sc.status_bar()
    return sc.im


# ============================ 方案 B2：血氧主环 + 心率 ============================
def render_b2(state="measuring"):
    sc = Scr(state=state)
    _, _, data_ok = STATES[state]
    sc.battery(right=232, top=3)

    weak = state == "weak"
    cx, cy, ro, ri = 58, 58, 46, 35
    span, start = 240, 150
    spo2v = 98 if data_ok else None
    pct = 0.86 if spo2v is not None else 0.0
    box = [sc.k(cx - ro), sc.k(cy - ro), sc.k(cx + ro), sc.k(cy + ro)]
    sc.d.arc(box, start, start + span, fill=(28, 38, 52), width=int((ro - ri) * S))
    if pct > 0:
        sc.d.arc(box, start, start + span * pct, fill=CYAN, width=int((ro - ri) * S))

    fnum, funit, flabel, fcls = font(30), font(12), font(12), font(11)
    val = ("%d" % spo2v) if spo2v is not None else "--"
    val_col = (TEXT if not weak else (150, 165, 182)) if data_ok else DIMTXT
    wv = sc.tw(val, fnum)
    sc.text(cx - wv / 2 - 3, cy - 2, val, fnum, val_col)
    sc.text(cx + wv / 2 + 1, cy + 1, "%", funit, CYAN if data_ok else DIMTXT)
    sc.text(cx, cy + 22, "SpO2", flabel, CYAN_DIM, anchor="ms")

    # 右侧心率
    hrv = 72 if data_ok else None
    sc.paste_icon(ICON_HR, 112, 22, 26, PINK if data_ok else (70, 84, 100))
    sc.text(144, 36, "HR", flabel, SUB)
    hval = ("%d" % hrv) if hrv is not None else "--"
    sc.text(112, 84, hval, fnum, val_col)
    hw = sc.tw(hval, fnum)
    sc.text(112 + hw + 4, 84, "bpm", funit, PINK if data_ok else DIMTXT)
    wtxt, wcol = classify("hr", hrv if hrv else 0) if data_ok else ("--", DIMTXT)
    if weak:
        wcol = (120, 134, 150)
    sc.text(112, 102, wtxt, fcls, wcol)

    sc.status_bar()
    return sc.im


def compose(img, caption, out, notes):
    big = img.resize((W * 3, H * 3), Image.LANCZOS)
    small = img.resize((W, H), Image.LANCZOS)
    pad, top = 28, 54
    cw = pad * 2 + max(W * 3, W + 230)
    chh = top + H * 3 + 30 + 20 + H + 30
    canvas = Image.new("RGB", (cw, chh), (245, 246, 248))
    d = ImageDraw.Draw(canvas)
    d.text((pad, 16), caption, font=font(14, cjk=True, raw=True), fill=(20, 26, 34))
    canvas.paste(big, (pad, top))
    y2 = top + H * 3 + 30
    d.text((pad, y2 - 22), "1:1 真机尺寸（240x135）", font=font(9, cjk=True, raw=True), fill=(90, 100, 112))
    canvas.paste(small, (pad, y2))
    if notes:
        d.text((pad + W + 26, y2 + 2), notes, font=font(8, cjk=True, raw=True), fill=(90, 100, 112), spacing=7)
    canvas.save(out)
    print("[out] %s %dx%d" % (out, canvas.width, canvas.height))


def states_sheet(out):
    """2x2 状态网格（2 倍图）：测量中 / 未放手指 / 传感器未连接 / 信号弱"""
    keys = ["measuring", "nofinger", "sensor", "weak"]
    titles = {"measuring": "测量中", "nofinger": "未放手指",
              "sensor": "传感器未连接", "weak": "信号弱"}
    tw_, th_ = W * 2, H * 2
    pad, top = 24, 64
    cols, rows = 2, 2
    cw = pad * 3 + tw_ * cols
    chh = top + (th_ + 40) * rows + 4
    canvas = Image.new("RGB", (cw, chh), (245, 246, 248))
    d = ImageDraw.Draw(canvas)
    d.text((pad, 16), "方案 A2 · 四种状态（2 倍图）", font=font(14, cjk=True, raw=True), fill=(20, 26, 34))
    for i, k in enumerate(keys):
        im = render_a2(k).resize((tw_, th_), Image.LANCZOS)
        x = pad + (i % cols) * (tw_ + pad)
        y = top + (i // cols) * (th_ + 40)
        d.text((x, y - 24), titles[k], font=font(10, cjk=True, raw=True), fill=(70, 80, 92))
        canvas.paste(im, (x, y))
    canvas.save(out)
    print("[out] %s %dx%d" % (out, canvas.width, canvas.height))


if __name__ == "__main__":
    a = render_a2("measuring")
    compose(a, "方案 A2 · 双卡片大字版（测量中）", os.path.join(HERE, "preview_v2_A.png"),
            "数字 23px -> 34px，图标 36px\n"
            "标签 12pt，卡片底部加分级词\n"
            "右上：电量图标 + 百分比\n"
            "底部 24px 固定状态栏")
    states_sheet(os.path.join(HERE, "preview_v2_A_states.png"))

    b = render_b2("measuring")
    compose(b, "方案 B2 · 血氧主环（测量中）", os.path.join(HERE, "preview_v2_B.png"),
            "环内血氧大数字 34px\n右侧心率 34px + bpm\n底部状态栏同 A2")
