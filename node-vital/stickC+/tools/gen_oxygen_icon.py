# -*- coding: utf-8 -*-
"""
生成血氧图标 include/oxygen_hex.h。

界面把 64x64 缩到 36px，再按亮度二值化后染成蓝色。
定稿（2026-10-26 用户确认）：**实心血滴 + 大镂空 O2**——
血滴加宽（给字让位），O2 用 Arial Bold 28px 镂空，无横带、四周留足间隙，
36px 下 O2 仍可辨。首版 22px+横带的镂空在 36px 下笔画只剩 1px 且粘连，已废弃。
"""

import os

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
OUT_H = os.path.join(HERE, "..", "include", "oxygen_hex.h")


def draw_drop_o2():
    im = Image.new("L", (64, 64), 0)
    d = ImageDraw.Draw(im)
    # 血滴：上尖下圆，加宽版（三角 + 大圆拼合），给 O2 让出宽度
    d.polygon([(32, 2), (9, 36), (55, 36)], fill=255)
    d.ellipse((9, 18, 55, 63), fill=255)
    # 镂空 O2：28px，无横带，字与滴缘自然留隙
    f = ImageFont.truetype("C:/Windows/Fonts/arialbd.ttf", 28)
    d.text((32, 43), "O2", font=f, fill=0, anchor="mm")
    return im


def draw_lungs():
    """旧版实心双肺（已被方案 D 取代，保留备查）。"""
    im = Image.new("L", (64, 64), 0)
    d = ImageDraw.Draw(im)
    # 左右肺叶。中间留缝，避免缩到 36px 后粘成一块。
    d.ellipse((1, 18, 30, 62), fill=255)
    d.ellipse((34, 18, 63, 62), fill=255)
    # 肺尖略收，上沿不要太圆，否则像两个鸡蛋。
    d.ellipse((6, 14, 28, 34), fill=255)
    d.ellipse((36, 14, 58, 34), fill=255)
    # 气管
    d.rounded_rectangle((28, 1, 36, 20), radius=3, fill=255)
    # 支气管接到肺上沿
    d.polygon([(28, 12), (12, 26), (17, 31), (30, 18)], fill=255)
    d.polygon([(36, 12), (52, 26), (47, 31), (34, 18)], fill=255)
    # 气管下端补回去，避免被支气管的斜边切掉
    d.rectangle((28, 10, 36, 20), fill=255)
    return im


def to_header(im):
    px = im.load()
    raw = bytearray()
    for y in range(64):
        for x in range(64):
            v = 0xFFFF if px[x, y] >= 128 else 0x0000
            raw.append(v & 0xFF)
            raw.append((v >> 8) & 0xFF)
    lines = []
    for i in range(0, len(raw), 16):
        chunk = "".join("\\%03o" % b for b in raw[i:i + 16])
        lines.append('    "' + chunk + '"')
    body = "\n".join(lines)
    return """\
// 血氧图标：实心血滴 + 大镂空 O2（64x64 白/黑 RGB565，低字节在前）
// 由 tools/gen_oxygen_icon.py 生成（2026-10-26 定稿 V2：28px 镂空、无横带）。
// 界面缩到 36px 后按亮度二值化再染蓝色；镂空 O2 仍可辨。
static const struct
{
  unsigned int width;
  unsigned int height;
  unsigned int bytes_per_pixel; /* 2:RGB16, 3:RGB, 4:RGBA */
  unsigned char pixel_data[64 * 64 * 2 + 1];
} oxygen = {
    64,
    64,
    2,
%s
};

""" % body


def main():
    im = draw_drop_o2()
    # 自校验：按固件 buildIcon 同算法（BOX 下采样 + luma>90）
    small = im.resize((36, 36), Image.BOX)
    px = small.load()
    ink = sum(1 for y in range(36) for x in range(36) if px[x, y] > 90)
    # O2 镂空必须存在：滴身中部窗口（x 10..28, y 12..28）里要有足量暗像素（镂空），
    # 也要有足量亮像素（滴身）——两头都断言，防止字消失或滴身缺失
    hole = sum(1 for y in range(12, 28) for x in range(10, 28) if px[x, y] <= 90)
    body = sum(1 for y in range(12, 28) for x in range(10, 28) if px[x, y] > 90)
    assert ink > 250, "图标墨量异常: %d" % ink
    assert 25 <= hole <= 220, "O2 镂空异常（字消失或过大）: %d" % hole
    assert body >= 60, "滴身异常: %d" % body
    print("[check] 36px ink=%d, hole=%d, body=%d ok" % (ink, hole, body))

    path = os.path.abspath(OUT_H)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(to_header(im))
    print("[out]", path)


if __name__ == "__main__":
    main()
