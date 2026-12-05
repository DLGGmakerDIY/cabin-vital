# -*- coding: utf-8 -*-
"""血滴+O2 图标修正变体对比（回应"整滴蓝、O2 变背景色"的反馈）。"""
import os

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
S = 6
BLUE = (78, 154, 255)


def font(pt):
    return ImageFont.truetype("C:/Windows/Fonts/arialbd.ttf", pt)


def drop_mask(widen=False):
    """血滴形状掩膜：上尖三角 + 下大圆。widen=True 用加宽版（给 O2 让位）。"""
    im = Image.new("L", (64, 64), 0)
    d = ImageDraw.Draw(im)
    if widen:
        d.polygon([(32, 2), (9, 36), (55, 36)], fill=255)
        d.ellipse((9, 18, 55, 63), fill=255)
    else:
        d.polygon([(32, 3), (14, 34), (50, 34)], fill=255)
        d.ellipse((14, 20, 50, 61), fill=255)
    return im


def v1_outline_o2():
    """变体 1：描边血滴（壁厚 5px）+ 实心 O2。正空间文字，36px 最稳。"""
    mask = drop_mask(widen=True)
    inner = mask.filter(__import__("PIL.ImageFilter", fromlist=["MinFilter"]).MinFilter(11))
    outline = Image.new("L", (64, 64), 0)
    op = outline.load()
    mp, ip = mask.load(), inner.load()
    for y in range(64):
        for x in range(64):
            if mp[x, y] and not ip[x, y]:
                op[x, y] = 255
    d = ImageDraw.Draw(outline)
    d.text((32, 44), "O2", font=font(24), fill=255, anchor="mm")
    return outline


def v2_solid_bigo2():
    """变体 2：实心血滴 + 大镂空 O2（不加横带，字与边缘留足间隙）。"""
    mask = drop_mask(widen=True)
    d = ImageDraw.Draw(mask)
    d.text((32, 43), "O2", font=font(28), fill=0, anchor="mm")
    return mask


def v3_outline_only():
    """变体 3：纯描边血滴（无文字，最干净）。"""
    mask = drop_mask()
    inner = mask.filter(__import__("PIL.ImageFilter", fromlist=["MinFilter"]).MinFilter(11))
    outline = Image.new("L", (64, 64), 0)
    op = outline.load()
    mp, ip = mask.load(), inner.load()
    for y in range(64):
        for x in range(64):
            if mp[x, y] and not ip[x, y]:
                op[x, y] = 255
    return outline


def v4_drop_only():
    """变体 4：实心血滴（无文字）。"""
    return drop_mask()


CANDS = [
    ("V1 描边滴+实心O2", v1_outline_o2()),
    ("V2 实心滴+大镂空O2", v2_solid_bigo2()),
    ("V3 纯描边血滴", v3_outline_only()),
    ("V4 实心血滴", v4_drop_only()),
]


def firmware_render(im64, color, size=36):
    small = im64.resize((size, size), Image.BOX)
    out = Image.new("RGBA", (size, size), (0, 0, 0, 0))
    px, po = small.load(), out.load()
    for y in range(size):
        for x in range(size):
            po[x, y] = color + ((255,) if px[x, y] > 90 else (0,))
    return out


def main():
    zoom = 4
    row_h = max(64, 36 * zoom) + 30
    W = 34 + 64 + 10 + 36 * zoom + 10 + 36 + 70 + 40
    H = 50 + row_h * len(CANDS) + 10
    canvas = Image.new("RGB", (W, H), (245, 246, 248))
    d = ImageDraw.Draw(canvas)
    df = ImageFont.truetype("C:/Windows/Fonts/msyh.ttc", 13 * 4 // 3)
    sf = ImageFont.truetype("C:/Windows/Fonts/msyh.ttc", 9 * 4 // 3)
    d.text((20, 12), "血滴图标修正变体（36px 真机效果）", font=df, fill=(20, 26, 34))
    d.text((20, 36), "左：64px 源图   右：36px 实际大小 x4（深色底=卡片底色）", font=sf,
           fill=(90, 100, 112))
    dark = Image.new("RGB", (36 * zoom + 16, row_h - 24), (24, 30, 39))
    for i, (name, im64) in enumerate(CANDS):
        y = 50 + i * row_h
        src = Image.merge("RGBA", (im64.point(lambda v: 255), im64.point(lambda v: 255),
                                   im64.point(lambda v: 255), im64))
        canvas.paste(src, (34, y + 4), src)
        r36 = firmware_render(im64, BLUE)
        dtext = ImageDraw.Draw(dark)
        canvas.paste(dark, (34 + 64 + 10, y))
        big = r36.resize((36 * zoom, 36 * zoom), Image.NEAREST)
        canvas.paste(big, (34 + 64 + 10 + 8, y + 8), big)
        canvas.paste(r36, (34 + 64 + 10 + 36 * zoom + 22, y + 8), r36)
        d.text((34 + 64 + 10 + 36 * zoom + 70, y + 20), name, font=sf, fill=(20, 26, 34))
    out = os.path.join(HERE, "preview_icon_fix.png")
    canvas.save(out)
    print("saved", out)


if __name__ == "__main__":
    main()
