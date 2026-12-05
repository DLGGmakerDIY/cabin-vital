# SDL 桌面仿真（LVGL 9 + GUI Guider simple_gui，M5Stack Core2 外观）

本目录只在 `native_sdl` 环境下使用；实机（`m5stack-core2`）通过
`build_src_filter = -<sdl/>` 排除掉。写法与参考工程
`M5core_pio/test/display/lvgl/textarea_log/sdl` 一致。

| 文件 | 作用 |
|------|------|
| `main.cpp` | PC 程序入口（只有 `#ifdef NATIVE_SDL` 时才编出 `main()`，内部调 `setup()` / `loop()`） |
| `arduino_compat.h` | 桌面端精简 Arduino 兼容层（`Serial` / `millis()` / `delay()` 等） |
| `configure_native.py` | Win/Mac/Linux 编译选项自动配置（自动找 MSYS2 的 g++ / SDL2） |
| `sdl2_build_extra.py` | 把 `upload` / `execute` 目标直接接到编译出的可执行文件上 |

## 怎么跑

```bash
pio run -e native_sdl -t upload     # 编译并直接运行（等价于 execute）
```

界面 320×240，窗口默认放大 2 倍（`SDL_ZOOM`）。窗口**比界面高一条 80px**：
最底下那条是仿实机的 A/B/C 按键区（见项目级 `include/core_buttons.h`），
所以窗口实际是 320×**320** —— 鼠标点按键、或按键盘 `←` / `↓` / `→` 都能触发
与实机 A/B/C 完全相同的动作（A 追加 "A" / B 追加 "B" / C 换行）。
鼠标点击还能拖动日志框滚动，键盘也可以直接往 textarea 里打字。

> 注意 `SDL_VER_RES`：`platformio.ini` 里写的是界面高度 240，`main.cpp` 会
> `#undef` 后重定义成 `界面高度 + CORE_BTN_BAR_H`，所以"窗口高度"只有一处定义。

## Windows 依赖（本机已就绪）

MSYS2 (x86_64) 装在 `D:\msys64`，mingw64 工具链与 SDL2 已装好：

```bash
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-SDL2
```

- 运行需要 `D:\msys64\mingw64\bin\SDL2.dll`，`configure_native.py` 已把该目录
  放进构建与运行的 PATH，一般不用手改系统 PATH。
- MSYS2 若装在别处，设环境变量 `MSYS2_MINGW64=你的\mingw64路径`。

## macOS / Linux

```bash
brew install sdl2                     # macOS
sudo apt install build-essential libsdl2-dev   # Linux
```
