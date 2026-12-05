# -*- coding: utf-8 -*-
"""界面 2：心率脉搏波。几何与配色沿用 render_ui_v3 / ui_v1.cpp。

曲线是最近约 8 秒的 IR 脉搏波（25Hz 落一列），不是分钟级 bpm 趋势。
写头处留 8px 空白：新点只改这一列，整帧一次送屏，避免从左到右清屏重画。
"""
import math
import os

from PIL import Image, ImageDraw

import render_ui_v3 as m

HERE = os.path.dirname(os.path.abspath(__file__))

PLOT_X, PLOT_Y, PLOT_W, PLOT_H = 14, 52, 212, 50
# 25Hz × 212 列 ≈ 8.5s；72bpm 时一拍约 21 列
BEATS = 72.0 / 60.0 * (PLOT_W / 25.0)
GAP = 8  # 写头空白，单位：设备像素


def ppg(phase):
    """一拍的脉搏形状，0..1。峰在前，重搏切迹在后。示意波形，不是实测。"""
    peak = math.exp(-((phase - 0.18) ** 2) / (2 * 0.090 ** 2))
    notch = 0.35 * math.exp(-((phase - 0.45) ** 2) / (2 * 0.040 ** 2))
    return peak + notch


def wave_y(x, head):
    """head 右侧是上一圈的旧波形，左侧是这一圈。空白带不画。"""
    if (head - GAP) < x <= head:
        return None
    # 写头左边是最新，往左越旧；空白右边接到上一圈
    age = (head - x) % PLOT_W
    phase = (age / PLOT_W * BEATS) % 1.0
    v = ppg(phase)
    return PLOT_Y + PLOT_H - 6 - v * (PLOT_H - 14)


def render(state="measuring", bpm=72, head=156):
    sc = m.Scr(state=state)
    sc.text_baseline(8, 13, "cabin-vital", m.F9, m.TEAL)
    sc.text_baseline(8 + m.F9.width("cabin-vital "), 13, "stickC+", m.F9, m.MUTED)
    m.draw_battery(sc, 78)

    x, y, w, h = 6, 18, 228, 92
    sc.rect(x, y, w, h, fill=m.PANEL, outline=m.LINE, r=6, width=1)

    ok = state == "measuring"
    weak = state == "weak"
    num_col = m.RED if ok else (m.DIMNUM if weak else m.GRAY)
    wave_col = num_col
    value = ("%d" % bpm) if (ok or weak) and bpm else "--"
    scale = 0.70
    num_top = 22
    sc.text_scaled(16, num_top + m.FDIG.cap * scale, value, m.FDIG, num_col, scale)
    unit_x = 16 + m.FDIG.width(value) * scale + 4
    sc.text_top(unit_x, 36, "bpm", m.F9, m.WHITE if (ok or weak) else m.GRAY)

    # 三条参考线，不抢波形
    for frac in (0.25, 0.5, 0.75):
        gy = PLOT_Y + int(PLOT_H * frac)
        sc.line(PLOT_X, gy, PLOT_X + PLOT_W, gy, m.LINE, 1)

    if ok or weak:
        prev = None
        for i in range(PLOT_W):
            yy = wave_y(PLOT_X + i, PLOT_X + head)
            if yy is None or prev is None:
                prev = yy
                continue
            sc.line(PLOT_X + i - 1, prev, PLOT_X + i, yy, wave_col, 1)
            prev = yy

    m.draw_status_bar(sc, state, False)
    return sc.im


def sheet(out):
    cells = [
        ("测量中", render("measuring", 72, 156)),
        ("未放手指", render("nofinger", 0, 156)),
    ]
    tw, th = m.W * 3, m.H * 3
    pad, top = 24, 56
    canvas = Image.new("RGB", (pad * 3 + tw * 2, top + th + 24), (245, 246, 248))
    d = ImageDraw.Draw(canvas)
    d.text((pad, 16), "界面 2 · 心率脉搏波（BtnB 切换，BtnA 仍切 LED）",
           font=m.Scr().font(14, cjk=True, raw=True), fill=(20, 26, 34))
    for i, (title, im) in enumerate(cells):
        x = pad + i * (tw + pad)
        d.text((x, top - 22), title, font=m.Scr().font(10, cjk=True, raw=True), fill=(70, 80, 92))
        canvas.paste(im.resize((tw, th), Image.NEAREST), (x, top))
    canvas.save(out)
    print("[out]", out, canvas.size)


if __name__ == "__main__":
    sheet(os.path.join(HERE, "preview_hr_curve.png"))
