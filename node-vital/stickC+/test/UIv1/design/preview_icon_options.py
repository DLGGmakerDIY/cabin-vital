# -*- coding: utf-8 -*-
"""
血氧图标备选方案对比图（只出预览，不改 include/oxygen_hex.h）。

固件侧约束（src/UIv1/ui_v1.cpp buildIcon）：
  64px 源图 -> 2x2 超采样均值 -> 缩到 36px -> luma>90 二值化 -> 染语义色。
  即：只留剪影，内部细节不能比 1 设备像素更细。
"""
import os

from PIL import Image, ImageChops, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
S = 6  # 超采样

BLUE = (78, 154, 255)


def font(pt):
    return ImageFont.truetype("C:/Windows/Fonts/msyh.ttc", pt * 4 // 3)


# ---------- 候选图形（全部 64x64 灰度） ----------

def current_lungs():
    """方案 A（现状）：实心双肺 + 气管。"""
    im = Image.new("L", (64, 64), 0)
    d = ImageDraw.Draw(im)
    d.ellipse((1, 18, 30, 62), fill=255)
    d.ellipse((34, 18, 63, 62), fill=255)
    d.ellipse((6, 14, 28, 34), fill=255)
    d.ellipse((36, 14, 58, 34), fill=255)
    d.rounded_rectangle((28, 1, 36, 20), radius=3, fill=255)
    d.polygon([(28, 12), (12, 26), (17, 31), (30, 18)], fill=255)
    d.polygon([(36, 12), (52, 26), (47, 31), (34, 18)], fill=255)
    d.rectangle((28, 10, 36, 20), fill=255)
    return im


def clean_lungs():
    """方案 B：更接近解剖的肺——外侧鼓、内侧内凹的肺叶 + 窄气管。"""
    im = Image.new("L", (64, 64), 0)
    d = ImageDraw.Draw(im)
    # 气管（居中窄条，顶端圆帽）
    d.rounded_rectangle((29, 2, 35, 16), radius=3, fill=255)
    # 左右支气管（斜向伸入肺叶）
    d.line([(30, 14), (18, 26)], fill=255, width=5)
    d.line([(34, 14), (46, 26)], fill=255, width=5)
    # 肺叶：外侧圆鼓、内缘内凹（画左叶，右叶镜像；用 max 合成避免 paste 覆盖）
    leaf = Image.new("L", (64, 64), 0)
    dl = ImageDraw.Draw(leaf)
    dl.ellipse((2, 16, 31, 62), fill=255)
    # 内缘凹：挖掉一个偏内的椭圆
    dl.ellipse((24, 20, 44, 58), fill=0)
    pair = ImageChops.lighter(leaf, leaf.transpose(Image.FLIP_LEFT_RIGHT))
    return ImageChops.lighter(im, pair)


def lungs_o2():
    """方案 C：肺 + 内部镂空 O2。"""
    im = clean_lungs()
    d = ImageDraw.Draw(im)
    f = ImageFont.truetype("C:/Windows/Fonts/arialbd.ttf", 22)
    # 在左右肺叶各挖半个？不行——整体在下方挖 O2，肺叶中部合并底色
    # 简化：在两肺下段各挖一半字太怪。改为把 O2 挖在正中下部横跨两叶：
    d.rectangle((20, 40, 44, 56), fill=0)
    d.text((32, 48), "O2", font=f, fill=255, anchor="mm")
    return im


def drop_o2():
    """方案 D：血滴 + 内部镂空 O2。"""
    im = Image.new("L", (64, 64), 0)
    d = ImageDraw.Draw(im)
    # 水滴：上尖下圆
    d.polygon([(32, 3), (14, 34), (50, 34)], fill=255)
    d.ellipse((14, 20, 50, 61), fill=255)
    # 镂空 O2
    f = ImageFont.truetype("C:/Windows/Fonts/arialbd.ttf", 22)
    d.text((32, 40), "O2", font=f, fill=0, anchor="mm")
    return im


def lungs_wave():
    """方案 E：肺 + 内部镂空波形（呼应心率波形，双指标隐喻）。"""
    im = clean_lungs()
    d = ImageDraw.Draw(im)
    # 下部挖一条横带再画波形
    d.rectangle((16, 42, 48, 56), fill=0)
    pts = [(18, 50), (24, 50), (27, 42), (31, 56), (35, 44), (38, 50),
           (46, 50)]
    d.line(pts, fill=255, width=3, joint="curve")
    return im


def outline_lungs():
    """方案 F：粗描边空心肺（更轻的观感），肺形取自方案 B 的轮廓。"""
    im = Image.new("L", (64, 64), 0)
    d = ImageDraw.Draw(im)
    # 环形肺叶：外轮廓实心，内挖小一号（壁厚约 6px，缩到 36px 后仍有 3~4px 线宽）
    leaf = Image.new("L", (64, 64), 0)
    dl = ImageDraw.Draw(leaf)
    dl.ellipse((2, 16, 31, 62), fill=255)
    dl.ellipse((10, 24, 24, 55), fill=0)
    ring = ImageChops.lighter(leaf, leaf.transpose(Image.FLIP_LEFT_RIGHT))
    d.rounded_rectangle((29, 2, 35, 16), radius=3, fill=255)
    d.line([(30, 14), (19, 26)], fill=255, width=4)
    d.line([(34, 14), (45, 26)], fill=255, width=4)
    return ImageChops.lighter(im, ring)


def split_lungs():
    """方案 G：分离肺——两叶彻底分开（中央挖缝），36px 下也能看出是两片肺。"""
    im = clean_lungs()
    d = ImageDraw.Draw(im)
    # 中央挖一条缝（气管 y16 以下到肺底），保证缩放后两叶不粘连
    d.rectangle((25, 14, 39, 63), fill=0)
    # 气管留在缝里
    d.rounded_rectangle((29, 2, 35, 22), radius=3, fill=255)
    return im


def drop_wave():
    """方案 H：血滴 + 内部镂空波形（血氧波形隐喻）。"""
    im = Image.new("L", (64, 64), 0)
    d = ImageDraw.Draw(im)
    d.polygon([(32, 3), (14, 34), (50, 34)], fill=255)
    d.ellipse((14, 20, 50, 61), fill=255)
    d.rectangle((16, 34, 48, 52), fill=0)
    pts = [(18, 44), (24, 44), (27, 36), (31, 52), (35, 38), (38, 44), (46, 44)]
    d.line(pts, fill=255, width=4, joint="curve")
    return im


CANDS = [
    ("A 现状·实心肺", current_lungs()),
    ("B 解剖肺", clean_lungs()),
    ("C 肺+O2", lungs_o2()),
    ("D 血滴+O2", drop_o2()),
    ("E 肺+波形", lungs_wave()),
    ("F 空心肺", outline_lungs()),
    ("G 分离肺", split_lungs()),
    ("H 血滴+波形", drop_wave()),
]


def firmware_render(im64, color, size=36):
    """复刻固件 buildIcon：64->2x2 均值下采样到 size，luma>90 二值化染色。"""
    w = 64 // (64 // size)
    small = im64.resize((size, size), Image.BOX)  # BOX = 邻域均值，与固件 2x2 累加一致
    out = Image.new("RGBA", (size, size), (0, 0, 0, 0))
    px, po = small.load(), out.load()
    for y in range(size):
        for x in range(size):
            v = px[x, y]
            luma = v  # 灰度图 luma=v
            po[x, y] = color + ((255,) if luma > 90 else (0,))
    return out


def main():
    # 每候选一行：左 64 原图、中 36px 真机效果（放大 3 倍展示）、右真机实际大小
    zoom = 3
    cell_w = 64 * 2 + 36 * zoom + 36 + 110
    row_h = max(64, 36 * zoom) + 26
    W = cell_w + 40
    H = row_h * len(CANDS) + 70
    canvas = Image.new("RGB", (W, H), (245, 246, 248))
    d = ImageDraw.Draw(canvas)
    d.text((20, 14), "血氧图标备选（背景=真机深色底，蓝色=固件染色）",
           font=font(13), fill=(20, 26, 34))
    d.text((20, 40), "左：64px 源图   中：36px 真机效果 x3   右：36px 实际大小",
           font=font(9), fill=(90, 100, 112))

    dark = Image.new("RGB", (cell_w, row_h - 20), (13, 17, 23))
    for i, (name, im64) in enumerate(CANDS):
        y = 66 + i * row_h
        canvas.paste(dark, (30, y))
        # 64 原图（反色成白剪影放在深底上）
        src = Image.merge("RGBA", (
            im64.point(lambda v: 255), im64.point(lambda v: 255),
            im64.point(lambda v: 255), im64))
        canvas.paste(src, (34, y + 6), src)
        # 36px x3
        r36 = firmware_render(im64, BLUE)
        big = r36.resize((36 * zoom, 36 * zoom), Image.NEAREST)
        canvas.paste(big, (40 + 64, y + 6), big)
        # 实际大小
        canvas.paste(r36, (44 + 64 + 36 * zoom, y + 6), r36)
        d.text((44 + 64 + 36 * zoom + 48, y + 20), name.split(" ")[0],
               font=font(10), fill=(20, 26, 34))
        d.text((34, y + row_h - 20), name, font=font(9), fill=(70, 80, 92))

    out = os.path.join(HERE, "preview_icon_options.png")
    canvas.save(out)
    print("saved", out)


if __name__ == "__main__":
    main()
