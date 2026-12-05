#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
gen_guider_fonts.py —— 给 GUI Guider 导出的中文字体「补字」

════════════════════════════════════════════════════════════════════════
【为什么需要这个脚本】
GUI Guider 导出的中文位图字体（generated/guider_fonts/lv_font_SourceHanSerifSC_Regular_*.c）
是**按设计稿里出现过的字符做子集化**生成的。后果：

    设计稿里有「在/线」→ 有字模 → 运行时写 "在线" 正常
    设计稿里没有「充/电」→ 没字模 → 运行时写 "充电中" 这两个字**渲染成空白**
                                        （LVGL 不报错、不警告，只是画不出来）

所以「换个界面」「加句新文案」就可能出现某些字神秘消失。

【这个脚本做什么】
重生成 4 个中文字号（10/11/12/14，从现有文件名自动探测），字符集 =
    ASCII 0x20~0x7E                      数字/字母/符号，永远带上
  + 自动扫描 generated/ 下所有 C 字符串字面量里的非 ASCII 字符
                                       （保证设计稿原本的文字一字不差）
  + 自动扫描工程自己的源码（src 根目录的 .c/.cpp/.h）
                                       （custom.cpp 等——含串口日志里的中文，
                                         多几个字模换"以后随便写中文都不会变空白"）
  + tools/font_charset.txt 里手写的字符  （还没写进源码、想先备着的字）

【什么时候要跑】
1) custom.cpp 里写了新的中文 → 把新字补进 tools/font_charset.txt → 跑本脚本
2) 从 GUI Guider **重新导出**界面之后 → 导出会把 generated/guider_fonts/ 覆盖回
   子集版，必须重跑一次本脚本（顺序：先导出，再跑脚本）

【用法】
    python tools/gen_guider_fonts.py                 # 生成（直接覆盖 generated/guider_fonts/）
    python tools/gen_guider_fonts.py --check         # 只检查现有字体缺哪些字，不改文件
    python tools/gen_guider_fonts.py --size 11       # 只处理某一个字号

【依赖】
node + lv_font_conv（本机已装在 WorkBuddy 的 node 工作区）。
路径可用环境变量覆盖：LV_FONT_CONV_NODE / LV_FONT_CONV / GUI_GUIDER_FONT
════════════════════════════════════════════════════════════════════════
"""

import argparse
import glob
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
PROJ = HERE.parent                       # .../test/prj/Core2_env
FONTS_DIR = PROJ / "generated" / "guider_fonts"
CHARSET_FILE = HERE / "font_charset.txt"

# 字体名前缀（lv_font_<...>_<size>）；从 OTF 文件名推出来
OTF_CANDIDATES = [
    os.environ.get("GUI_GUIDER_FONT", ""),
    "D:/NXP/GUI-Guider-1.10.1-GA/environment/fonts/SourceHanSerifSC-Regular.otf",
    "C:/NXP/GUI-Guider-1.10.1-GA/environment/fonts/SourceHanSerifSC-Regular.otf",
]
OTF_GLOBS = [
    "?/NXP/GUI-Guider*/environment/fonts/SourceHanSerifSC-Regular.otf",
]

NODE_GLOBS = [
    "~/.workbuddy/binaries/node/versions/*/node.exe",
    "~/.workbuddy/binaries/node/versions/*/bin/node",
]
TOOL_CANDIDATES = [
    os.environ.get("LV_FONT_CONV", ""),
    "~/.workbuddy/binaries/node/workspace/node_modules/lv_font_conv/lv_font_conv.js",
]


# ----------------------------------------------------------------------
# 找依赖
# ----------------------------------------------------------------------
def _first_existing(paths):
    for p in paths:
        if not p:
            continue
        p = os.path.expanduser(p)
        if os.path.isfile(p):
            return p
    return None


def find_node():
    p = os.environ.get("LV_FONT_CONV_NODE")
    if not p:
        hits = []
        for g in NODE_GLOBS:
            hits += glob.glob(os.path.expanduser(g))
        p = _first_existing(hits)
    return p or shutil.which("node")


def find_tool():
    p = _first_existing(TOOL_CANDIDATES)
    if p:
        return p
    return shutil.which("lv_font_conv")


def find_otf():
    p = _first_existing(OTF_CANDIDATES)
    if p:
        return p
    for g in OTF_GLOBS:
        hits = glob.glob(os.path.expanduser(g))
        if hits:
            return hits[0]
    return None


# ----------------------------------------------------------------------
# 收集字符集
# ----------------------------------------------------------------------
STR_LITERAL = re.compile(r'"((?:[^"\\\n]|\\.)*)"')


def scan_design_chars():
    """扫描 generated/ 下 C 源码里的字符串字面量，取其中的非 ASCII 字符。

    这是「设计稿原本用了哪些汉字」的可靠来源 —— 只要不删改 generated/ 的
    字符串，设计稿的显示就一定不会因为补字而丢字。"""
    chars = set()
    for path in sorted(FONTS_DIR.parent.rglob("*")):
        if path.suffix not in (".c", ".h"):
            continue
        # 字体/图片目录里没有中文字面量，跳过（省时间、也避免误采）
        rel = path.relative_to(FONTS_DIR.parent)
        if rel.parts[0] in ("guider_fonts", "guider_customer_fonts", "images"):
            continue
        try:
            text = path.read_text(encoding="utf-8", errors="ignore")
        except OSError:
            continue
        for lit in STR_LITERAL.findall(text):
            for ch in lit:
                if ord(ch) > 0x7F:
                    chars.add(ch)
    return chars


def scan_source_chars():
    """扫描工程自己的源码（src 根目录的 .c/.cpp/.h）里的非 ASCII 字符。

    除了 label 文案，这里也会把 printf 日志里的汉字带进来 —— 多几个字模
    换「以后随便写中文都不会变空白」，这笔账很划算。
    （generated/ 与 sdl/、custom/ 子目录不在这里扫：前者单独走
     scan_design_chars()，后两者是生成/模板代码。）"""
    chars = set()
    for path in sorted(PROJ.iterdir()):
        if not path.is_file() or path.suffix not in (".c", ".cpp", ".h"):
            continue
        try:
            text = path.read_text(encoding="utf-8", errors="ignore")
        except OSError:
            continue
        for lit in STR_LITERAL.findall(text):
            for ch in lit:
                if ord(ch) > 0x7F:
                    chars.add(ch)
    return chars


def load_charset_file():
    """读 tools/font_charset.txt：'#' 开头是注释；其余字符全部收进来。"""
    if not CHARSET_FILE.is_file():
        return set()
    chars = set()
    for line in CHARSET_FILE.read_text(encoding="utf-8").splitlines():
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        for ch in line:
            if ord(ch) > 0x7F:
                chars.add(ch)
    return chars


def build_charset(with_source=True):
    design = scan_design_chars()
    source = scan_source_chars() if with_source else set()
    extra = load_charset_file()
    return design | source | extra, design, source, extra


# ----------------------------------------------------------------------
# 解析生成的字体文件里的 cmap（验证用）
# ----------------------------------------------------------------------
def parse_cmap(path):
    """返回字体实际覆盖的码点集合。

    lv_font_conv 在 BITMAPS 段为每个字形写一行 `/* U+XXXX "字" */` 注释，
    直接取这个最可靠（比解析 cmap 表省心：SPARSE 表里存的是相对 range_start
    的偏移，容易算错）。"""
    text = Path(path).read_text(encoding="utf-8", errors="ignore")
    return {int(h, 16) for h in re.findall(r"/\*\s*U\+([0-9A-Fa-f]{4,6})\s", text)}


# ----------------------------------------------------------------------
# 生成
# ----------------------------------------------------------------------
def discover_sizes():
    sizes = []
    for p in sorted(FONTS_DIR.glob("lv_font_*_*.c")):
        m = re.search(r"_(\d+)\.c$", p.name)
        if m and "montserrat" not in p.name.lower():
            sizes.append(int(m.group(1)))
    return sorted(set(sizes))


def generate(node, tool, otf, size, symbols, out_path):
    cmd = [
        node, tool,
        "--font", otf,
        "--bpp", "4",
        "--size", str(size),
        "--format", "lvgl",
        "--lv-include", "lvgl.h",
        # 与 GUI Guider 自己的参数对齐，避免每次重生成都产生无谓 diff：
        #   --force-fast-kern-format -> 和 Guider 一样用 kern classes
        #   --no-compress            -> bitmap_format = 0 (PLAIN)
        "--force-fast-kern-format",
        "--no-compress",
        "-r", "0x20-0x7E",
        "--symbols", "".join(sorted(symbols)),
        "-o", str(out_path),
    ]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        sys.stderr.write(r.stdout or "")
        sys.stderr.write(r.stderr or "")
        raise SystemExit("[ERR] lv_font_conv 失败（size=%d）" % size)


def main():
    ap = argparse.ArgumentParser(description="给 GUI Guider 导出的中文字体补字")
    ap.add_argument("--check", action="store_true",
                    help="只检查现有字体缺哪些字（不改文件）")
    ap.add_argument("--size", type=int, action="append",
                    help="只处理指定字号（可重复）")
    ap.add_argument("--no-source-scan", action="store_true",
                    help="不扫描工程源码（只保留 设计稿 + font_charset.txt）。"
                         "每少 1 个字省约 1.8KB（4 个字号合计），"
                         "代价是源码里临时写的中文可能没字模")
    args = ap.parse_args()

    node = find_node()
    tool = find_tool()
    otf = find_otf()
    if not node:
        raise SystemExit("[ERR] 找不到 node")
    if not tool:
        raise SystemExit("[ERR] 找不到 lv_font_conv.js（npm install lv_font_conv）")
    if not otf:
        raise SystemExit("[ERR] 找不到 SourceHanSerifSC-Regular.otf"
                         "（用环境变量 GUI_GUIDER_FONT 指定）")

    if not FONTS_DIR.is_dir():
        raise SystemExit("[ERR] 目录不存在：%s" % FONTS_DIR)

    sizes = args.size or discover_sizes()
    if not sizes:
        raise SystemExit("[ERR] 在 %s 里没找到中文字体文件" % FONTS_DIR)

    stem = Path(otf).stem.replace("-", "_")      # SourceHanSerifSC_Regular
    charset, design, source, extra = build_charset(with_source=not args.no_source_scan)
    non_ascii = sorted(c for c in charset if ord(c) > 0x7F)

    print("源字体   : %s" % otf)
    print("字符集   : 设计稿 %d 字 + 工程源码 %d 字 + 补字表 %d 字"
          " = 合计 %d 个非 ASCII 字符（%d 倍字号共用）"
          % (len(design), len(source), len(extra), len(non_ascii), len(sizes)))
    print("字号     : %s" % ", ".join(str(s) for s in sizes))
    print("-" * 72)

    tmpdir = Path(tempfile.mkdtemp(prefix="lvfc_"))
    bad = 0
    try:
        for size in sizes:
            out = tmpdir / ("lv_font_%s_%d.c" % (stem, size))
            generate(node, tool, otf, size, non_ascii, out)
            covered_new = parse_cmap(out)
            missing_new = [c for c in non_ascii if ord(c) not in covered_new]

            dst = FONTS_DIR / out.name
            covered_old = parse_cmap(dst) if dst.is_file() else set()
            missing_old = [c for c in non_ascii if ord(c) not in covered_old]

            if missing_new:
                # 源字体自己就没这些字形，脚本救不了
                print("  size %-3d  [ERR] 源字体缺字：%s" % (size, "".join(missing_new)))
                bad += 1
                continue

            if args.check:
                if missing_old:
                    print("  size %-3d  现有字体缺 %2d 字：%s"
                          % (size, len(missing_old), "".join(missing_old)))
                    bad += 1
                else:
                    print("  size %-3d  现有字体字符齐全" % size)
            else:
                # 先写在目标目录里再 os.replace —— 同盘才是原子替换
                # （临时目录在 C:、工程在 D: 时 os.replace 会报"不同的磁盘驱动器"）
                stage = dst.with_name(dst.name + ".tmp")
                shutil.copyfile(str(out), str(stage))
                os.replace(str(stage), str(dst))
                print("  size %-3d  -> %-44s  补入 %2d 字，共 %d 字"
                      % (size, out.name, len(missing_old), len(covered_new)))
    finally:
        shutil.rmtree(str(tmpdir), ignore_errors=True)

    print("-" * 72)
    if args.check:
        if bad:
            print("有 %d 个字号的字体缺字 —— 跑一次 `python tools/gen_guider_fonts.py` 补上。" % bad)
            return 1
        print("现有字体已覆盖全部字符，无需补字。")
    else:
        if bad:
            print("[WARN] 有 %d 个字号没能生成，见上面。" % bad)
            return 1
        print("完成。已写入 %d 个字体文件（差量提交时记得一起 git add）。" % len(sizes))
    return 0


if __name__ == "__main__":
    sys.exit(main())
