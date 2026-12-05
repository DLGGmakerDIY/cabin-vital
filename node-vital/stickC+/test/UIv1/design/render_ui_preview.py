# -*- coding: utf-8 -*-
"""
StickC Plus 体征显示 UI —— 方案预览渲染器（只出图，不生成固件代码）

渲染思路：全部坐标按"设备像素"书写，内部先按 S 倍超采样画，再缩到
240x135（1:1 真机观感）和 3 倍（细节核对）两张图。

字体说明：M5 自带 FreeSans/FreeSansBold 系列（FF/FSS 别名）没有中文字形，
所以界面文字一律 ASCII；预览用 Arial Bold 近似 FreeSansBold 的观感。

用法：
    python render_ui_preview.py
"""

import os
import re
import struct
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
STICK = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
INC = os.path.join(STICK, "include")

W, H = 240, 135
S = 6                      # 超采样倍数
FONT_DIR = "C:/Windows/Fonts"

# ---------------- 配色（深色仪表盘） ----------------
BG       = (8, 12, 18)
TOPBAR   = (14, 20, 30)
LINE     = (28, 38, 52)
CARD     = (17, 25, 36)
CARDBRD  = (32, 44, 60)
CYAN     = (34, 211, 238)
CYAN_DIM = (86, 168, 186)
PINK     = (251, 92, 108)
TEXT     = (232, 240, 249)
SUB      = (126, 145, 168)
GREEN    = (52, 211, 153)
AMBER    = (251, 191, 36)
RED      = (239, 68, 68)


def font(pt, bold=True, cjk=False, raw=False):
    """pt 按 FreeSans{pt}pt7b 的视觉大小近似：px = pt * 4/3（设备像素）。
    屏幕内容画在 S 倍超采样画布上需再乘 S；画布标注文字用 raw=True。"""
    px = int(round(pt * 4 / 3 * (1 if raw else S)))
    if cjk:
        path = os.path.join(FONT_DIR, "msyhbd.ttc" if bold else "msyh.ttc")
    else:
        path = os.path.join(FONT_DIR, "arialbd.ttf" if bold else "arial.ttf")
    return ImageFont.truetype(path, px)


# ---------------- 图标：解析 GIMP 导出的 RGB565 头文件 ----------------
def load_icon(name, path):
    src = open(path, "r", encoding="utf-8", errors="ignore").read()
    # 只取 pixel_data 那一大段字符串里的转义序列
    body = re.findall(r'"((?:[^"\\]|\\.)*)"', src)
    body = "".join(body)
    raw = body.encode("latin-1", "backslashreplace").decode("unicode_escape").encode("latin-1")
    raw = raw[:64 * 64 * 2]
    img = Image.new("RGBA", (64, 64), (0, 0, 0, 0))
    px = img.load()
    for i in range(64 * 64):
        v = struct.unpack_from("<H", raw, i * 2)[0]
        r = ((v >> 11) & 0x1F) * 255 // 31
        g = ((v >> 5) & 0x3F) * 255 // 63
        b = (v & 0x1F) * 255 // 31
        a = 0 if (r + g + b) < 24 else 255          # 纯黑当透明，真机用 pushImage 透明色
        px[i % 64, i // 64] = (r, g, b, a)
    print("[icon] %s ok" % name)
    return img


# ---------------- 绘图封装（设备像素坐标） ----------------
class Scr:
    def __init__(self, state="measuring", battery=78, charging=False):
        self.im = Image.new("RGB", (W * S, H * S), BG)
        self.d = ImageDraw.Draw(self.im)
        self.state = state          # measuring / nofinger / error
        self.battery = battery
        self.charging = charging
        self.phase = 0.0            # 0..1 心跳相位（预览静止取 0.25）

    def k(self, v):
        return int(round(v * S))

    def rect(self, x, y, w, h, fill=None, outline=None, r=0, width=1):
        box = [self.k(x), self.k(y), self.k(x + w) - 1, self.k(y + h) - 1]
        if r:
            self.d.rounded_rectangle(box, radius=self.k(r), fill=fill,
                                     outline=outline, width=max(1, self.k(width)))
        else:
            self.d.rectangle(box, fill=fill, outline=outline, width=max(1, self.k(width)))

    def text(self, x, y, s, f, fill, anchor="la"):
        self.d.text((self.k(x), self.k(y)), s, font=f, fill=fill, anchor=anchor)

    def text_w(self, s, f):
        return self.d.textlength(s, font=f) / S

    # 电池：外框 + 正极帽 + 三段填充
    def battery_icon(self, x, y, pct, charging):
        col = GREEN if pct > 40 else (AMBER if pct > 15 else RED)
        self.rect(x, y, 20, 10, outline=(150, 166, 186), r=2, width=1)
        self.rect(x + 20, y + 3, 2, 4, fill=(150, 166, 186))
        inner = max(0, min(16, int(round(16 * pct / 100.0))))
        if inner:
            self.rect(x + 2, y + 2, inner, 6, fill=col, r=1)
        if charging:
            self.text(x + 8.0, y + 1.0, "+", font(9), (200, 255, 220))
        # 百分比文字
        self.text(x + 25, y - 1.5, "%d%%" % pct, font(9), TEXT)

    # 顶部状态栏
    def topbar(self):
        self.rect(0, 0, W, 18, fill=TOPBAR)
        self.d.line([(0, self.k(18)), (self.k(W), self.k(18))], fill=LINE, width=max(1, S))
        dot = {"measuring": GREEN, "nofinger": AMBER, "error": RED}[self.state]
        self.d.ellipse([self.k(7), self.k(7), self.k(11), self.k(11)], fill=dot)
        label = {"measuring": "MEASURING", "nofinger": "NO FINGER",
                 "error": "SENSOR ERR"}[self.state]
        self.text(15, 4.5, label, font(8), SUB)
        self.battery_icon(191, 4, self.battery, self.charging)

    # PPG 波形（底部）
    def wave(self, x, y, w, h, color, alive=True):
        import math
        self.rect(x, y, w, h, fill=(11, 16, 24))
        pts = []
        n = int(w * 2)
        for i in range(n + 1):
            t = i / 2.0
            u = (t + self.phase * 20) % 24.0
            if u < 4:
                v = 0.0
            elif u < 7:
                v = 1.0                                  # 主峰
            elif u < 9.5:
                v = -0.35                                # 回弹谷
            elif u < 12:
                v = 0.28                                 # 二次波
            else:
                v = 0.0
            # 左侧新数据在右：让波形从右往左流
            pts.append((self.k(x + t), self.k(y + h / 2 - v * (h / 2 - 2) * 0.85)))
        if alive:
            self.d.line(pts, fill=color, width=max(1, S - 1), joint="curve")


ICON_HR = load_icon("heartrate", os.path.join(INC, "heartrate_hex.h"))
ICON_O2 = load_icon("oxygen", os.path.join(INC, "oxygen_hex.h"))


def tint(img, color):
    """把单色图标染成指定颜色（保留透明度）"""
    r, g, b, a = img.split()
    solid = Image.new("RGBA", img.size, color + (255,))
    solid.putalpha(a)
    return solid


def paste_icon(scr, img, x, y, size, color):
    ic = tint(img.resize((size * S, size * S), Image.LANCZOS), color)
    scr.im.paste(ic, (scr.k(x), scr.k(y)), ic)


# ======================= 方案 A：双卡片 =======================
def render_a(state="measuring"):
    measuring = state == "measuring"
    sc = Scr(state=state, battery=78)
    sc.topbar()

    cy, ch = 22, 76
    cards = [
        dict(x=8,   label="SpO2", icon=ICON_O2, accent=CYAN, value="98" if measuring else "--",
             unit="%",   icon_bg=CYAN),
        dict(x=124, label="HR",   icon=ICON_HR, accent=PINK, value="72" if measuring else "--",
             unit="bpm", icon_bg=PINK),
    ]
    for c in cards:
        sc.rect(c["x"], cy, 108, ch, fill=CARD, outline=CARDBRD, r=6, width=1)
        sc.rect(c["x"], cy, 3, ch, fill=c["accent"], r=1.5)          # 左侧色条
        sc.text(c["x"] + 11, cy + 7, c["label"], font(9), c["accent"])
        paste_icon(sc, c["icon"], c["x"] + 108 - 11 - 28, cy + 5, 28, c["accent"])
        # 大号数值 + 单位（单位与数值基线对齐）
        # 真机字体为 FreeSansBold24pt7b（cap 高约 23px），预览按同尺寸校准
        fnum, funit = font(24), font(10)
        base = cy + 58
        sc.text(c["x"] + 11, base, c["value"], fnum, TEXT, anchor="ls")
        vw = sc.text_w(c["value"], fnum)
        sc.text(c["x"] + 13 + vw, base, c["unit"], funit, c["accent"], anchor="ls")

    sc.wave(8, 103, 224, 26, CYAN_DIM if measuring else (58, 44, 30), alive=measuring)
    if not measuring:
        sc.rect(8, 103, 224, 26, fill=(11, 16, 24))
        sc.text(120, 116, "PLACE INDEX FINGER ON SENSOR", font(8), AMBER, anchor="ma")
    return sc.im


# ======================= 方案 B：主环 + 副卡 =======================
def render_b(state="measuring"):
    measuring = state == "measuring"
    sc = Scr(state=state, battery=78)
    sc.topbar()

    cx, cyy, ro, ri = 60, 82, 46, 37
    span, start = 250, 145              # 环：145° 起，扫 250°
    pct = 0.86 if measuring else 0.0
    # 底环
    sc.d.arc([sc.k(cx - ro), sc.k(cyy - ro), sc.k(cx + ro), sc.k(cyy + ro)],
             start, start + span, fill=(30, 42, 58), width=int((ro - ri) * S))
    if pct > 0:
        sc.d.arc([sc.k(cx - ro), sc.k(cyy - ro), sc.k(cx + ro), sc.k(cyy + ro)],
                 start, start + span * pct, fill=CYAN, width=int((ro - ri) * S))
    # 环内数值
    sc.text(cx - 6, cyy - 6, "98" if measuring else "--", font(24), TEXT, anchor="mm")
    sc.text(cx + 22, cyy + 2, "%", font(9), CYAN, anchor="mm")
    sc.text(cx, cyy + 22, "SpO2", font(8), CYAN_DIM, anchor="mm")

    # 右侧心率块（图标 + 大数字 + 单位基线对齐）
    paste_icon(sc, ICON_HR, 120, 34, 24, PINK)
    fnum, funit = font(24), font(10)
    sc.text(150, 56, "72" if measuring else "--", fnum, TEXT, anchor="ls")
    vw = sc.text_w("72" if measuring else "--", fnum)
    sc.text(152 + vw, 56, "bpm", funit, PINK, anchor="ls")
    sc.text(150, 62, "HEART RATE", font(8), SUB)

    # 右下：信号质量三段 + 状态
    for i in range(3):
        hh = 5 + i * 4
        col = GREEN if (measuring and i < 2) else (30, 42, 58)
        sc.rect(120 + i * 8, 100 - hh, 5, hh, fill=col, r=1)
    sc.text(150, 84, "SIGNAL", font(8), SUB)
    sc.text(120, 106, "PLACE FINGER" if not measuring else "HOLD STEADY", font(8),
            AMBER if not measuring else GREEN)
    return sc.im


def compose(img, caption, out, sub=""):
    """3 倍细节图 + 1:1 真机尺寸图，拼一张交付图"""
    big = img.resize((W * 3, H * 3), Image.LANCZOS)
    small = img.resize((W, H), Image.LANCZOS)

    pad, top = 28, 54
    cw = pad * 2 + max(W * 3, W + 210)
    chh = top + H * 3 + 34 + 26 + H + 26
    canvas = Image.new("RGB", (cw, chh), (245, 246, 248))
    d = ImageDraw.Draw(canvas)
    d.text((pad, 16), caption, font=font(14, cjk=True, raw=True), fill=(20, 26, 34))
    canvas.paste(big, (pad, top))
    y2 = top + H * 3 + 34
    d.text((pad, y2 - 22), "1:1 真机尺寸（240x135）", font=font(9, cjk=True, raw=True), fill=(90, 100, 112))
    canvas.paste(small, (pad, y2))
    if sub:
        d.text((pad + W + 26, y2 + 6), sub, font=font(8, cjk=True, raw=True), fill=(90, 100, 112),
               spacing=6)
    canvas.save(out)
    print("[out] %s  %dx%d" % (out, canvas.width, canvas.height))


if __name__ == "__main__":
    a = render_a("measuring")
    a.save(os.path.join(HERE, "raw_a_measuring.png"))
    compose(a, "方案 A · 双卡片（测量中）", os.path.join(HERE, "preview_A.png"),
            "左：SpO2 大数字 + 氧气图标\n右：心率大数字 + 心跳图标\n底：PPG 实时波形\n右上：电量图标 + 百分比")
    an = render_a("nofinger")
    compose(an, "方案 A · 未放手指", os.path.join(HERE, "preview_A_nofinger.png"),
            "数值显示 --，底部提示\n放手指，状态灯转黄")

    b = render_b("measuring")
    compose(b, "方案 B · 主环 + 副卡（测量中）", os.path.join(HERE, "preview_B.png"),
            "血氧环形进度 + 大数字为主体\n右侧心率数字与信号质量\n右上：电量图标 + 百分比")
