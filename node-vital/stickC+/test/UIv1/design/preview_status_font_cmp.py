# -*- coding: utf-8 -*-
"""状态栏字号方案对比：V0 现状（统一缩放）/ V1 按句各自缩放 / V2 缩短文案用满字号"""
import os

from PIL import Image, ImageDraw

import render_ui_v3 as m

HERE = os.path.dirname(os.path.abspath(__file__))
S = m.S

# V2 的短文案（颜色/可用位沿用原表）
SHORT = {
    "measuring": (m.GREEN, "MEASURING", True),
    "nofinger":  (m.AMBER, "NO FINGER", False),
    "sensor":    (m.RED,   "NO SENSOR", False),
    "weak":      (m.AMBER, "WEAK SIGNAL", True),
}

orig_bar = m.draw_status_bar
orig_states = dict(m.STATES)


def per_state_bar(sc, state, led_espnow=False):
    """V1：每句各自缩放到 191px（上限 1.0）"""
    color, msg, _ = m.STATES[state]
    w = m.F9.width(msg)
    scale = min(1.0, 191.0 / w) if w > 191 else 1.0
    _draw_bar_custom(sc, state, scale, led_espnow)


def short_bar(sc, state, led_espnow=False):
    """V2：短文案 + 满字号"""
    m.STATES.clear()
    m.STATES.update(SHORT)
    _draw_bar_custom(sc, state, 1.0, led_espnow)
    m.STATES.clear()
    m.STATES.update(orig_states)


def _draw_bar_custom(sc, state, force_scale, led_espnow):
    """复刻 draw_status_bar，但缩放比由外部指定"""
    color, msg, _ = m.STATES[state]
    y0 = m.H - 24
    sc.rect(0, y0, m.W, 24, fill=m.blend(color))
    sc.rect(0, y0, m.W, 1, fill=color)
    cy = y0 + 12
    if state == "measuring":
        sc.fill_circle(13, cy, 4, color)
    else:
        sc.d.polygon([(sc.k(13), sc.k(cy - 6)), (sc.k(20), sc.k(cy + 5)),
                      (sc.k(6), sc.k(cy + 5))], fill=color)
        sc.rect(12, cy - 3, 2, 5, fill=m.BG)
        sc.rect(12, cy + 3, 2, 2, fill=m.BG)
    text_x = 26
    scale = min(force_scale, min(1.0, 191.0 / m.F9.width(msg)))
    box_h = int(m.F9.cap * scale + 0.5)
    top = y0 + (24 - box_h) // 2
    sc.text_scaled(text_x, top + m.F9.cap * scale, msg, m.F9, color, scale)
    m.draw_led_mode(sc, led_espnow)


def strip(state, bar_fn):
    m.draw_status_bar = bar_fn
    im = m.render_a3(state)
    m.draw_status_bar = orig_bar
    return im.crop((0, int(111 * S), 240 * S, 135 * S))


VARIANTS = [
    ("V0 现状·统一缩放 0.665", orig_bar, orig_states),
    ("V1 按句各自缩放", per_state_bar, orig_states),
    ("V2 缩短文案·满字号 13px", short_bar, SHORT),
]
STATES_SHOWN = [("measuring", "测量中"), ("weak", "信号弱(最长句)")]

zoom = 3
cell_w, cell_h = 240 * zoom, 24 * zoom
pad, top = 24, 90
cw = pad * 2 + cell_w * 2 + 40
chh = top + (cell_h + 58) * len(VARIANTS) + 10
canvas = Image.new("RGB", (cw, chh), (245, 246, 248))
d = ImageDraw.Draw(canvas)
f_title = m.Scr("measuring").font(14, cjk=True, raw=True)
f_sub = m.Scr("measuring").font(9, cjk=True, raw=True)
d.text((pad, 16), "状态栏字号方案对比（3 倍放大，绿色=测量中 / 琥珀=信号弱）",
       font=f_title, fill=(20, 26, 34))
for j, (_, title) in enumerate(STATES_SHOWN):
    d.text((pad + j * (cell_w + 40), 58), title, font=f_sub, fill=(70, 80, 92))
for i, (name, fn, states) in enumerate(VARIANTS):
    m.STATES.clear()
    m.STATES.update(states)
    y = top + i * (cell_h + 58)
    d.text((pad, y - 26), name, font=f_sub, fill=(20, 26, 34))
    for j, (st, _) in enumerate(STATES_SHOWN):
        im = strip(st, fn).resize((cell_w, cell_h), Image.NEAREST)
        canvas.paste(im, (pad + j * (cell_w + 40), y))
    # V1/V2 行标注实际字高
m.STATES.clear()
m.STATES.update(orig_states)
for i, (name, fn, states) in enumerate(VARIANTS):
    m.STATES.clear()
    m.STATES.update(states)
    caps = []
    for st, _ in STATES_SHOWN:
        msg = m.STATES[st][1]
        w = m.F9.width(msg)
        sc_ = min(1.0, 191.0 / w) if (fn is not orig_bar and w > 191) else (
            (191.0 / 287) if fn is orig_bar and w > 191 else 1.0)
        caps.append("cap=%.1fpx" % (m.F9.cap * sc_))
    y = top + i * (cell_h + 58)
    d.text((pad + cw - 150, y - 26), " / ".join(caps), font=f_sub, fill=(120, 60, 30))
m.STATES.clear()
m.STATES.update(orig_states)
out = os.path.join(HERE, "preview_status_font_cmp.png")
canvas.save(out)
print("[out]", out)
