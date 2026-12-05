# -*- coding: utf-8 -*-
"""
生成 M5GFX / Adafruit GFX 兼容的大号数字字库（Digits48pt7b.h）。

为什么需要它：
  M5Unified 自带的 FreeSansBold 最大只有 24pt（cap 约 23px），
  UIv1 的设计稿大数字 cap 34px，自带字体做不到，所以单独做一套
  只含 "0-9 % - . : 空格" 的 1bpp 点阵字库（约 2KB，比整族 ASCII 小得多）。

用法：
    python gen_gfx_font.py            # 生成 ../include/Digits48pt7b.h + 回渲校验图
    python gen_gfx_font.py --em 40    # 换字号（em px；cap ≈ em * 0.716）

字形几何完全按 Adafruit GFX 约定：
    GFXglyph = {bitmapOffset, width, height, xAdvance, xOffset, yOffset}
    yOffset 相对基线（负值向上），drawString(x, baseline_y) 时
    像素落在 (x + xOffset + i, baseline_y + yOffset + j)。
"""

import argparse
import os
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
STICK = os.path.abspath(os.path.join(HERE, ".."))
OUT_H = os.path.join(STICK, "include", "Digits48pt7b.h")
OUT_PNG = os.path.join(STICK, "test", "UIv1", "design", "font_check_digits.png")

FONT_CANDIDATES = [
    "C:/Windows/Fonts/arialbd.ttf",
    "C:/Windows/Fonts/ariblk.ttf",   # Arial Black，更粗，数字更实
    "C:/Windows/Fonts/DejaVuSans-Bold.ttf",
]

# 需要进字库的字符（其余码位在 0x20~0x7E 范围内留空 glyph）
CHARS = "0123456789%-.: "

FIRST, LAST = 0x20, 0x7E


def pick_font():
    for p in FONT_CANDIDATES:
        if os.path.isfile(p):
            return p
    raise SystemExit("找不到可用字体，请改 FONT_CANDIDATES")


def render_glyph(font, ch, canvas=240, baseline=180):
    """返回 (bits, width, height, xadv, xoff, yoff)；空字符 width=height=0。"""
    img = Image.new("L", (canvas, canvas), 0)
    d = ImageDraw.Draw(img)
    d.text((60, baseline), ch, font=font, fill=255, anchor="ls")
    bbox = img.getbbox()
    xadv = int(round(font.getlength(ch)))
    if bbox is None:  # 空白字符
        return b"", 0, 0, xadv, 0, 0

    x0, y0, x1, y1 = bbox
    w, h = x1 - x0, y1 - y0
    crop = img.crop(bbox)
    px = crop.load()

    # M5GFX / Adafruit fontconvert 按整个字形连续打包，只在字形末尾补齐到字节。
    # 若每行都补齐，宽度不是 8 的倍数时（0 宽 23、4/6/7 同理）下一行会吃到补位，
    # 逐行错 1 像素，圆圈被画成斜的。1 宽 16 正好整字节，所以只有 0 看起来歪。
    acc, n = 0, 0
    buf = bytearray()
    for j in range(h):
        for i in range(w):
            acc = (acc << 1) | (1 if px[i, j] >= 128 else 0)
            n += 1
            if n == 8:
                buf.append(acc)
                acc, n = 0, 0
    if n:
        buf.append(acc << (8 - n))
    assert len(buf) == (w * h + 7) // 8

    return bytes(buf), w, h, xadv, x0 - 60, y0 - baseline


def emit(glyphs, em, path):
    bitmap = bytearray()
    rows = []
    for code in range(FIRST, LAST + 1):
        ch = chr(code)
        if ch in glyphs:
            bits, w, h, xadv, xoff, yoff = glyphs[ch]
        else:
            bits, w, h, xadv, xoff, yoff = b"", 0, 0, 0, 0, 0
        rows.append((len(bitmap), w, h, xadv, xoff, yoff))
        bitmap += bits

    lines = []
    lines.append("// 自动生成，请勿手改 —— 源脚本 firmware/node-vital/stickC+/tools/gen_gfx_font.py")
    lines.append("// 字体：Arial Bold %dpx em（cap ≈ %dpx）；字符集：%r" % (em, round(em * 0.716), CHARS))
    lines.append("#ifndef DIGITS_%dPT7B_H" % em)
    lines.append("#define DIGITS_%dPT7B_H" % em)
    lines.append("")
    lines.append("#include <Arduino.h>")
    lines.append("// 注意：需在 M5GFX.h / Free_Fonts.h 之后包含（GFXfont / GFXglyph 类型来自 M5GFX）")
    lines.append("")
    lines.append("const uint8_t Digits%dpt7bBitmaps[] PROGMEM = {" % em)
    for i in range(0, len(bitmap), 12):
        chunk = ", ".join("0x%02X" % b for b in bitmap[i:i + 12])
        lines.append("  " + chunk + ",")
    lines.append("};")
    lines.append("")
    lines.append("const GFXglyph Digits%dpt7bGlyphs[] PROGMEM = {" % em)
    for idx, (off, w, h, xadv, xoff, yoff) in enumerate(rows):
        code = FIRST + idx
        ch = chr(code)
        label = "0x%02X %r" % (code, ch) if w else "0x%02X" % code
        lines.append("  {%4d, %2d, %2d, %2d, %3d, %3d}, // %s"
                     % (off, w, h, xadv, xoff, yoff, label))
    lines.append("};")
    lines.append("")
    lines.append("#define DIGITS_%dPT7B_YADV %d" % (em, int(round(em * 1.18))))
    lines.append("const GFXfont Digits%dpt7b PROGMEM = {" % em)
    lines.append("  (uint8_t *)Digits%dpt7bBitmaps," % em)
    lines.append("  (GFXglyph *)Digits%dpt7bGlyphs," % em)
    lines.append("  0x%02X, 0x%02X, DIGITS_%dPT7B_YADV" % (FIRST, LAST, em))
    lines.append("};")
    lines.append("")
    lines.append("#endif")
    lines.append("")

    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines))
    return len(bitmap), len(rows)


def verify(glyphs, em, png_path):
    """把生成的字形解回点位图并排出来，与 Pillow 直接渲染逐个字符比对。"""
    pad, cell_w, cell_h = 8, 60, 60
    chars = [c for c in CHARS if c in glyphs]
    cols = min(8, len(chars))
    rows = (len(chars) + cols - 1) // cols
    img = Image.new("RGB", (cols * (cell_w + pad) + pad,
                            rows * (cell_h + pad) + pad + 18), (250, 250, 252))
    d = ImageDraw.Draw(img)
    ok = True
    for n, ch in enumerate(chars):
        bits, w, h, xadv, xoff, yoff = glyphs[ch]
        cx = pad + (n % cols) * (cell_w + pad)
        cy = pad + 18 + (n // cols) * (cell_h + pad)
        # 解点位图
        base = cy + cell_h - 12
        got = 0
        bit_i = 0
        for j in range(h):
            for i in range(w):
                byte = bits[bit_i // 8]
                if byte & (0x80 >> (bit_i % 8)):
                    img.putpixel((cx + xoff + i, base + yoff + j), (20, 24, 30))
                    got += 1
                bit_i += 1
        # 与 Pillow 原图点数比对
        f = ImageFont.truetype(pick_font(), em)
        probe = Image.new("L", (200, 200), 0)
        pd = ImageDraw.Draw(probe)
        pd.text((60, 150), ch, font=f, fill=255, anchor="ls")
        expect = sum(1 for v in probe.getdata() if v >= 128)
        status = "ok" if got == expect else "MISMATCH got=%d expect=%d" % (got, expect)
        if got != expect:
            ok = False
        d.text((cx, cy + 4), "%r %s" % (ch, status), fill=(40, 44, 52))
    d.text((pad, 2), "Digits%dpt7b 解码回渲校验（%d 字符）"
           % (em, len(chars)), fill=(20, 24, 30))
    img.save(png_path)
    return ok


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--em", type=int, default=48)
    ap.add_argument("--out", default=OUT_H)
    args = ap.parse_args()

    font = ImageFont.truetype(pick_font(), args.em)
    glyphs = {}
    for ch in CHARS:
        glyphs[ch] = render_glyph(font, ch)

    nbytes, nglyphs = emit(glyphs, args.em, args.out)
    print("[font] %s" % pick_font())
    print("[out ] %s  bitmap=%d B  glyphs=%d" % (args.out, nbytes, nglyphs))

    if verify(glyphs, args.em, OUT_PNG):
        print("[ok  ] 解码回渲与 Pillow 原图点数一致 -> %s" % OUT_PNG)
    else:
        print("[FAIL] 解码回渲与原图不一致，检查位图打包！")
        sys.exit(1)


if __name__ == "__main__":
    main()
