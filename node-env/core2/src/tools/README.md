# tools/ —— GUI Guider 中文字体「补字」

## 为什么需要

`generated/guider_fonts/lv_font_SourceHanSerifSC_Regular_*.c` 里的中文字体，
是 GUI Guider **按设计稿里出现过的字符做子集化**生成的。所以：

| 情况 | 结果 |
|---|---|
| 设计稿里写过「在/线」 | 有字模，运行时写 `"在线"` 正常显示 |
| 设计稿里没写过「充/电」 | **没字模**，运行时写 `"充电中"` → 「充电」两个字渲染成**空白** |

LVGL 对缺字**不报错、不告警**，只是画不出来。症状通常是
「某个 label 少了一半字」或者「整个 label 看起来没显示」。

本项目踩过两次：

1. 底栏设计稿是 `TX 37 · 失败 0`，运行时改成 `读取 12 · 失败 0`
   → 「读取」不见了（设计稿里没有「读」「取」）。
2. CO2 分级运行时用「偏高 / 预警」，而设计稿只写过「良好」
   → 「预警」只剩一个「警」字。

## 怎么解决

```bash
# 重新生成 4 个中文字号（10/11/12/14）
python tools/gen_guider_fonts.py

# 只想知道现有字体缺哪些字（不改文件）
python tools/gen_guider_fonts.py --check
```

字符集（四个来源取并集）：

| 来源 | 说明 |
|---|---|
| `ASCII 0x20~0x7E` | 数字/字母/符号，永远带上 |
| 自动扫描 `generated/` 的字符串字面量 | 保证设计稿原本的文字一字不差 |
| 自动扫描工程源码（`Core2_env/*.c/*.cpp/*.h`） | `custom.cpp` 等，含串口日志里的中文。多几个字模换「以后随便写中文都不会变空白」 |
| `tools/font_charset.txt` 手写 | 还没写进源码、想先备着的字 |

**所以正常情况你什么都不用做**，直接跑脚本就行。
`font_charset.txt` 只是给"先备字"用的；（可选）不想让日志中文进字体就加 `--no-source-scan`。

体积参考（本机实测，SourceHanSerifSC）：

| 版本 | 每字号字形数 | 4 个字号合计 |
|---|---|---|
| Guider 原始导出 | 167 | ~300 KB |
| 补字后（含源码扫描） | 310 | ~640 KB |

> 约 450 字节/字形/字号，主要吃 flash（app 分区 3 MB，当前固件 ~0.92 MB）。
> 觉得太占地方就 `--no-source-scan`，并把日志里那些字从 charset 里删掉。

## ⚠️ 从 GUI Guider 重新导出界面之后，必须重跑一次

导出会把 `generated/guider_fonts/` 整个覆盖回子集版 —— 补的字就没了。

正确顺序：**先在 GUI Guider 里导出 → 再跑 `python tools/gen_guider_fonts.py`**。

（更"正统"的做法是在 GUI Guider 的字体设置里把这些字填进去、让导出时自带，
但那样每改一次文案都要回 GUI Guider 手填。两种都行，别两套混着用。）

## 依赖

- **node** + **lv_font_conv**：本机已装（WorkBuddy 的 node 工作区）。
  重装：`cd ~/.workbuddy/binaries/node/workspace && npm install lv_font_conv`
- **源字体**：GUI Guider 自带的
  `D:/NXP/GUI-Guider-1.10.1-GA/environment/fonts/SourceHanSerifSC-Regular.otf`

路径可用环境变量覆盖：`LV_FONT_CONV_NODE` / `LV_FONT_CONV` / `GUI_GUIDER_FONT`。

## 生成参数（与 Guider 自己保持一致，避免无谓 diff）

```
--bpp 4 --format lvgl --lv-include lvgl.h
--force-fast-kern-format      # kern classes（Guider 同款）
--no-compress                 # bitmap_format = PLAIN（Guider 同款）
-r 0x20-0x7E --symbols <中文字符集>
```

字体文件名与公开符号名都不变（`lv_font_SourceHanSerifSC_Regular_<size>`），
所以 `generated/guider_fonts/fonts_list.mk` 与 `gui_guider.h` 的 `LV_FONT_DECLARE`
都不用改。

> 注意：Guider 导出的字体里还混了 FontAwesome 的图标字形（U+EFxx / U+F0xx 区）。
> 本脚本**不包含**它们 —— 本界面没有任何 label 用图标字符，去掉还能省体积。
> 以后要在 label 里用图标字符，得把
> `environment/fonts/FontAwesome5.woff` 也作为 `--font` 加进来。
