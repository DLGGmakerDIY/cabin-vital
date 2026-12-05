# -*- coding: utf-8 -*-
"""
生成 StickC+ 按键功能说明图 doc/buttons_guide.png。

外观按 M5StickC Plus（K016-P）正面实拍和官方尺寸图（48×24 mm，圆角 R3）量过：
竖放、USB 在下时，屏幕在上半，BtnA 是屏幕下方的 M5 浮雕键；
BtnB 在右缘、大约从顶端往下 1/3（对着屏幕下沿）；电源键在左缘偏下（对着 M5 键）。

固件 M5.Display.setRotation(1) 是横屏，USB 转到右手边才能正着读屏幕。
本图就按这个握法画：屏幕在左，M5 键在右，壳上的 “M5” 随壳体转了 90°。
BtnA 切 LED 模式，BtnB 在双卡片和心率曲线之间切换。
"""
import os
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
DESIGN = os.path.join(HERE, "..", "test", "UIv1", "design")
sys.path.insert(0, DESIGN)

import render_ui_v3 as m  # noqa: E402  复用其 A3 预览

OUT = os.path.join(HERE, "..", "doc", "buttons_guide.png")
FONT_DIR = r"C:\Windows\Fonts"


def font(px, bold=True):
    return ImageFont.truetype(os.path.join(FONT_DIR, "msyhbd.ttc" if bold else "msyh.ttc"), px)


# 机身 48×24 mm。竖放原点在左上（排针那一端为上，USB 为下）。
S = 15  # 像素 / mm
BW, BH = 48 * S, 24 * S

# 屏幕可视区约 25.2×14.2 mm，距排针端 3.5 mm，左右居中
SCR_L, SCR_LONG, SCR_SHORT = 3.5, 25.2, 14.2
# M5 键：宽约 13.4 mm、高约 8.6 mm，距 USB 端约 5.8 mm，左右居中
BTN_W, BTN_H, BTN_BOTTOM = 13.4, 8.6, 5.8
# BtnB 在右缘，中心距顶端 15.8 mm；电源键在左缘，中心距顶端 36.5 mm
BTNB_FROM_TOP = 15.8
PWR_FROM_TOP = 36.5
SIDE_LEN, SIDE_OUT = 5.0, 1.7  # 侧键沿边长度、凸出量

BODY = (236, 72, 40)
BODY_HI = (255, 128, 86)
BODY_SH = (196, 52, 28)
BTN_FACE = (248, 96, 58)
BTN_GROOVE = (176, 40, 22)
BTN_LETTER = (196, 58, 32)
SIDE = (150, 36, 20)

W, H = 1560, 960
canvas = Image.new("RGB", (W, H), (246, 247, 249))
d = ImageDraw.Draw(canvas)
f_title = font(32)
f_sub = font(16, bold=False)
f_label = font(20)
f_note = font(15, bold=False)

d.text((48, 32), "M5StickC Plus · 按键功能（UIv1 固件）", font=f_title, fill=(24, 30, 39))
d.text((48, 78), "横屏握持，USB 在右（与屏幕方向一致）。BtnA 切 LED，BtnB 切界面。",
       font=f_sub, fill=(100, 110, 122))

# 竖放坐标 (x 向右、y 向下，单位 mm) → 横屏画布：排针端到左边，USB 到右边
bx, by = 56, 210


def L(x_mm, y_mm):
    return bx + int(round(y_mm * S)), by + int(round((24 - x_mm) * S))


# ---------------- 侧键（先画，机身压住根部） ----------------
def side_button(along_mm, on_top):
    """along_mm：距排针端。on_top：横屏时在上缘（竖放时的右缘）。"""
    cx, _ = L(12, along_mm)
    half = int(SIDE_LEN * S / 2)
    out = int(SIDE_OUT * S)
    if on_top:
        box = (cx - half, by - out, cx + half, by + int(1.2 * S))
    else:
        box = (cx - half, by + BH - int(1.2 * S), cx + half, by + BH + out)
    d.rounded_rectangle(box, radius=4, fill=SIDE)
    # 按键正面一条高光，看起来是凸出来的键而不是缺口
    if on_top:
        d.rounded_rectangle((box[0] + 3, box[1] + 2, box[2] - 3, box[1] + 5), radius=2, fill=(210, 90, 60))
    else:
        d.rounded_rectangle((box[0] + 3, box[3] - 5, box[2] - 3, box[3] - 2), radius=2, fill=(210, 90, 60))
    # 圆点落在凸出的键帽上，不要落在机身边缘
    return (cx, box[1] + 4 if on_top else box[3] - 4)


btnb_at = side_button(BTNB_FROM_TOP, on_top=True)
pwr_at = side_button(PWR_FROM_TOP, on_top=False)

# ---------------- 机身 ----------------
d.rounded_rectangle((bx + 5, by + 8, bx + BW + 5, by + BH + 8), radius=int(3.2 * S), fill=(220, 210, 206))
d.rounded_rectangle((bx, by, bx + BW, by + BH), radius=int(3 * S), fill=BODY)
# 上沿受光
d.rounded_rectangle((bx + int(4 * S), by + 5, bx + BW - int(4 * S), by + int(1.3 * S)),
                    radius=6, fill=BODY_HI)
# 下沿暗一点
d.rounded_rectangle((bx + int(4 * S), by + BH - int(1.1 * S), bx + BW - int(4 * S), by + BH - 4),
                    radius=5, fill=BODY_SH)

# ---------------- 屏幕 ----------------
sx0, sy0 = L(12 - SCR_SHORT / 2, SCR_L)
sx1, sy1 = L(12 + SCR_SHORT / 2, SCR_L + SCR_LONG)
scr_box = (min(sx0, sx1), min(sy0, sy1), max(sx0, sx1), max(sy0, sy1))
d.rounded_rectangle((scr_box[0] - 5, scr_box[1] - 5, scr_box[2] + 5, scr_box[3] + 5),
                    radius=6, fill=(28, 18, 16))
ui = m.render_a3("measuring")
ui = ui.resize((scr_box[2] - scr_box[0], scr_box[3] - scr_box[1]), Image.LANCZOS)
canvas.paste(ui, (scr_box[0], scr_box[1]))

# ---------------- 正面 M5 键 ----------------
# 竖放：左右居中，底边距 USB 端 BTN_BOTTOM
ax0, ay0 = L(12 - BTN_W / 2, 48 - BTN_BOTTOM - BTN_H)
ax1, ay1 = L(12 + BTN_W / 2, 48 - BTN_BOTTOM)
btn = (min(ax0, ax1), min(ay0, ay1), max(ax0, ax1), max(ay0, ay1))
rad = int(2.2 * S)
d.rounded_rectangle((btn[0] - 3, btn[1] - 3, btn[2] + 3, btn[3] + 3), radius=rad + 2, fill=BTN_GROOVE)
d.rounded_rectangle(btn, radius=rad, fill=BTN_FACE)
# 键帽上沿高光
d.rounded_rectangle((btn[0] + 8, btn[1] + 5, btn[2] - 8, btn[1] + 12), radius=4, fill=(255, 140, 100))

# “M5” 是壳体上的浮雕，竖放时正着读；横屏后字跟着转了 90°
logo = Image.new("RGBA", (int(BTN_W * S), int(BTN_H * S)), (0, 0, 0, 0))
ld = ImageDraw.Draw(logo)
ld.text((logo.size[0] // 2, logo.size[1] // 2), "M5", font=font(54), fill=BTN_LETTER + (255,), anchor="mm")
logo = logo.rotate(90, expand=True, resample=Image.BICUBIC)
lx = btn[0] + (btn[2] - btn[0] - logo.size[0]) // 2
ly = btn[1] + (btn[3] - btn[1] - logo.size[1]) // 2
canvas.paste(logo, (lx, ly), logo)

# ---------------- 两端 ----------------
# 左端面：8 pin 排针 + 红外 + 红色 LED（竖放时都在顶端）
pin_top = by + int(3.2 * S)
pin_bot = by + BH - int(3.2 * S)
d.rounded_rectangle((bx - int(1.3 * S), pin_top, bx + 2, pin_bot), radius=3, fill=(42, 36, 34))
pitch = (pin_bot - pin_top) / 8
for i in range(8):
    cy = int(pin_top + pitch * (i + 0.5))
    d.rectangle((bx - int(0.7 * S), cy - 3, bx + 1, cy + 3), fill=(186, 154, 72))
# 红灯、红外在端面靠前（横屏上侧）
d.ellipse((bx - 8, by + int(1.6 * S), bx + 2, by + int(3.2 * S)), fill=(220, 32, 32))
d.ellipse((bx - 8, by + int(3.6 * S), bx + 2, by + int(5.2 * S)), fill=(36, 28, 26))

# 右端面：USB-C 在中部，Grove 白座偏下
d.rounded_rectangle((bx + BW - 2, by + int(8.2 * S), bx + BW + int(1.5 * S), by + int(15.6 * S)),
                    radius=5, fill=(22, 22, 24))
d.rounded_rectangle((bx + BW - 2, by + int(16.4 * S), bx + BW + int(2.2 * S), by + int(21.2 * S)),
                    radius=3, fill=(236, 236, 240))
d.rectangle((bx + BW + 1, by + int(17.6 * S), bx + BW + int(1.6 * S), by + int(20.0 * S)),
            fill=(120, 124, 132))

# ---------------- 标注 ----------------
ACC = (0, 130, 115)
RED = (190, 60, 60)


def callout(ax, ay, tx, ty, title, lines, color, via):
    """线走标注点 → 折点 → 标题左缘，三条线不共用竖轨。"""
    d.ellipse((ax - 7, ay - 7, ax + 7, ay + 7), outline=color, width=3)
    end = (tx - 16, ty + 12)
    d.line((ax, ay, via[0], via[1]), fill=color, width=2)
    d.line((via[0], via[1], end[0], end[1]), fill=color, width=2)
    d.text((tx, ty), title, font=f_label, fill=color)
    yy = ty + 32
    for ln in lines:
        d.text((tx, yy), ln, font=f_note, fill=(70, 80, 92))
        yy += 24


tx = bx + BW + 90
# BtnB：上缘键上方垂直拉出，再水平到右上，躲开标题
callout(btnb_at[0], btnb_at[1], tx, 118,
        "BtnB · 上缘侧键（屏幕上方）",
        ["切换界面：双卡片 / 心率曲线"],
        ACC, (btnb_at[0], 130))
# BtnA：M5 键右缘水平拉出
btn_mid_y = (btn[1] + btn[3]) // 2
callout(btn[2] - 6, btn_mid_y, tx, btn_mid_y - 12,
        "BtnA · 正面 M5 键",
        ["切换 LED 模式：", "绿色波形 = 随心跳闪（默认）", "teal 箭头 = ESP-NOW 发送成功闪"],
        ACC, (tx - 40, btn_mid_y))
# 电源键：下缘键下方垂直拉出，再水平到右下
callout(pwr_at[0], pwr_at[1], tx, 668,
        "PWR · 下缘电源键（M5 键下方）",
        ["短按复位 / 长按 6 秒关机", "固件未占用，不可编程读取"],
        RED, (pwr_at[0], 680))

d.text((tx, 800), "LED 模式切换后 ≤100ms，屏幕右下角图标随之变化：",
       font=f_note, fill=(70, 80, 92))
d.text((tx, 826), "心电波形 = 心跳模式（默认）    上行箭头 = ESP-NOW 模式",
       font=f_note, fill=(70, 80, 92))
d.text((tx, 852), "串口同步打印：[LED] mode=espnow / mode=heartbeat",
       font=f_note, fill=(120, 130, 142))
d.text((48, 900), "壳上的 M5 字竖放时正着读，横过来握会转 90°。两个侧键一上一下，并不对齐。",
       font=f_note, fill=(120, 130, 142))

os.makedirs(os.path.dirname(OUT), exist_ok=True)
canvas.save(OUT)
print("[out]", OUT)
