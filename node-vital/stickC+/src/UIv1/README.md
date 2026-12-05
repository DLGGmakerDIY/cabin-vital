# UIv1 —— 血氧 / 心率显示界面（M5StickC Plus, 240x135）

> 状态：**已实现（方案 A3），待用户编译验证**。
> 渲染脚本在 `test/UIv1/design/`（本目录只放代码）：`render_ui_v3.py`（**v3.1 与实现逐像素对齐**：
> 直接解析 FreeSansBold9pt7b.h / Digits48pt7b.h 真实字形位图渲染，几何参数逐行照 ui_v1.cpp 反推，
> 是界面的权威预览）、`render_ui_v2.py`（v2 旧配色存档）、`render_ui_preview.py`（v1 存档）。
> 改完重跑即可出新图。
>
> v3.1 反改时确认的观感事实（预览即真机）：FSSB9 的品牌字/标签/徽章比早期近似预览大得多；
> 状态栏文字因「按最长句缩放」实测约 0.68 倍（cap≈9px），四态文案都以这个字号显示。

## 需求（2026-10-26）

- 不参考 UIv0 的布局，在 `test/UIv1/` 里重新设计。
- 显示：血氧 SpO2（%）+ 心率 HR（bpm）；右上角电池电量；文字要大；要有状态提示区
  （未放手指 / 传感器未连接 / 信号弱）。
- **风格追 Tab5**（`docs/ui/render_cabin_vital_ui_v2.py` 定稿七屏），只改本侧不改 Tab5。
- MAX30102 驱动复用并**库化到 `lib/max30102_vital`**（UIv0/UIv1 共用，test/ 下不留副本）。
- `include/heartrate_hex.h` / `oxygen_hex.h` 两个 64x64 RGB565 图标：缩小染色后使用。
- 血氧图标 2026-10-26 定稿为**实心血滴 + 大镂空 O2（28px、无横带）**：首版 22px+横带的
  镂空在 36px 下笔画只剩 1px 且粘连（"整滴蓝、O2 变背景色"），加宽血滴放大字体后解决；
  由 `tools/gen_oxygen_icon.py` 生成（含 36px 墨量/镂空自校验），界面/固件零改动（图标是纯数据文件）。

## 风格对齐表（StickC+ ↔ Tab5 v2 逐值对齐）

| Token | 值 | 用途 |
|-------|-----|------|
| BG | `(13,17,23)` | 屏幕底色 |
| PANEL | `(24,30,39)` | 卡片底 |
| LINE | `(38,48,60)` | 卡片描边 / 卡头分隔线 |
| TRACK | `(45,55,68)` | 电池空格 / 环形轨道 |
| TEAL | `(0,224,200)` | 品牌字 cabin-vital（主强调备用） |
| BLUE | `(78,154,255)` | **血氧** / 环形进度（用户指定，偏离 Tab5 橙） |
| RED | `(255,71,87)` | **心率** / 告警（用户指定红；告警态下数值不可用，不同屏冲突） |
| GREEN / AMBER | `(0,200,100)` / `(255,178,44)` | 正常 / 警告 |
| WHITE / MUTED / GRAY | `(240,244,248)` / `(148,160,172)` / `(96,106,118)` | 单位 / 标签 / 禁用"--" |

语言习惯（与 Tab5 一致）：数值用语义色、**单位用白色**、标签 MUTED；
状态 = 圆点/警告三角 + 淡色底徽章/横幅；电池 = 分段电池 + 白色百分比；
左上角品牌小字 `cabin-vital`(teal) + `stickC+`(MUTED)。差异：界面文字只能 ASCII（设备字体无中文）。

## 方案 A3 · 双卡片（已实现）

四状态合图 `test/UIv1/design/preview_v3_A_states.png`（测量中 / 未放手指 / 传感器未连接 / 信号弱）。

| 区域 | 内容 |
|------|------|
| 顶行 (y0~16) | 左：teal `cabin-vital` + MUTED `stickC+`；右：分段电池 + `78%` |
| 左卡 (6,18,108x90) | `SpO2`(MUTED) + 分隔线 + 蓝色大数字 `98`(cap≈34px) + 白 `%` + 状态徽章；血滴+O2 图标 36px 右上 |
| 右卡 (126,18,108x90) | `HR` + 红色 `72` + 白 `bpm` + 徽章；心跳图标右上 |
| 底部状态栏 (0,111,240x24) | 状态色淡底 + 1px 状态色顶线 + 圆点/警告三角 + 文案；右缘 x219~234 LED 模式指示小图标 |

状态机：测量中=绿 `MEASURING - HOLD STILL`；未放手指=琥珀 `PLACE FINGER ON SENSOR`
（数值 `--`、图标变灰、徽章变灰 `--`）；传感器未连接=红 `SENSOR NOT FOUND`（同上）；
信号弱=琥珀 `WEAK SIGNAL - PRESS GENTLY`（保留上次有效值整体调暗）。

**LED 模式指示**（状态栏右缘，按 BtnA/BtnB 切换，`main.cpp` 键控 / `ui_v1.cpp drawLedMode`）：
绿色心电波形 = 随心跳闪（默认）；teal 上行箭头 = ESP-NOW 发送成功时闪。
状态栏文字 maxW 相应收窄到 217。两种模式对照图
`test/UIv1/design/preview_v3_A.png`（心跳）/ `preview_v3_A_espnow.png`（ESP-NOW）。

分级（徽章）：SpO2 ≥95 NORMAL / 90~94 LOW / <90 CRITICAL；HR 60~100 NORMAL / >100 HIGH / <60 LOW。

## 方案 B3 · 血氧主环（`test/UIv1/design/preview_v3_B.png`，未实现的备选）

蓝环（外径43/内径32，血氧 90~100% 映射弧长）+ 环内蓝色大数字 + 白 `%` + `SpO2`；
右侧红色心率 + 白 `bpm` + 徽章；底部状态栏同 A3。未出四状态图。

## 实现说明（2026-10-26）

**文件**：`main.cpp`（流程：M5/驱动/电池/FDRS + 10Hz UI 刷新）、
`ui_v1.h/.cpp`（全部绘制）、驱动在 `lib/max30102_vital`（保留 UIv0 原 API，
新增 `vitalState()` 汇总四态）、`include/Digits48pt7b.h`（自造数字字库，
由 `tools/gen_gfx_font.py` 生成，Arial Bold 48px em / cap 35px，已做解码回渲自校验）。

**字号落地方案**：M5 自带 FreeSansBold 最大 24pt（cap≈23px）不够 34px，
大数字用自造 GFX 字库 `Digits48pt7b`；标签/单位/徽章/状态栏统一 FSSB9（cap 13px）。

**坐标系换算（关键）**：预览脚本按「基线」定位（anchor="ls"）；M5GFX 的 `drawString`
对 GFXfont 按「顶部」定位（内部用字库最大 -yOffset 修正），实现中 top = 预览基线 - cap 高
（FSSB9=13 / Digits48=35），逐元素换算值写在 `ui_v1.cpp` 的调用注释里。

**绘制方式**：全屏 240x135x16 M5Canvas 离屏合成（约 63KB heap）再 pushSprite，
UI 10Hz 节流；图标 64→36 缩放 + 语义色染色，setup 时预渲染 4 份（蓝/红/灰 x2），
每帧 drawPixel blit（约 2600 点/帧，开销可忽略）。

**状态映射**：`initMAX30102Sensor()` 失败 → SensorError（不再 while(1) 死等，
保持界面提示，插好后按 RST）；`fingerPresent=false` → NoFinger；
有手指但 `hr_est` 或血氧算法未收敛 → WeakSignal（显示上次有效值调暗）；否则 Measuring。

**其他**：电池逻辑沿用 UIv0（AXP192，异常时按 3.30~4.15V 线性换算，10s 刷新）；
FDRS 每秒上报沿用 UIv0（HEART_RATE_T=50 / SPO2_T=51，红灯闪 40ms 指示）；
`platformio.ini` 拆出共享段 `[m5_env]`；源码放 `src/UIv0/`、`src/UIv1/` 子目录，
两个 env 分别用 `build_src_filter = +<UIv0/*>` / `+<UIv1/*>` 圈选
（**src_dir 不能按 env 覆盖**——PIO 6.2.0 构建器只读 `[platformio]` 全局段的 src_dir，
写在 [env:] 里会被无视并回退默认 src/，首版踩过这个坑），均加 `build_flags = -I include`。

## 屏向跟随（IMU 翻转，2026-11-23）

Tab5 与 Core2 已有「按 IMU 姿态自动翻屏」，本节点补上同一功能，实现在
`screen_orient.{h,cpp}`（**不改绘制层**：`ui_v1.cpp` 的坐标、sprite 尺寸全都还是 240x135）。

- **只做 180°**：界面写死横屏 240x135，所以不转竖屏；只在 `rotation 1`（设计朝向）
  与 `rotation 3`（同一横屏转 180°）之间切。
- **判定轴 = 竖屏 X 轴**：横屏持握时长边水平，重力落在短边方向。`|ax| > 0.80 g`
  才算这条长边朝下；平放 / 斜靠 / 竖着拿都到不了门限，保持当前朝向。
  `ax > 0.80` → 1，`ax < -0.80` → 3。依据是 M5StickC 上实测的 Orient 库
  （`whatLandscape() => accX > 0 ? 1 : 3`，同样用 MPU6886 原始轴）。
- **防抖**：一阶低通 0.30（压手抖）+ 连续 4 次（约 0.4 s，100 ms 采样）确认才翻；
  同一侧锁住后不再重复设置，门限附近不会来回翻。
- **开机**：`setup()` 里 `M5.begin()` 之后、`splash::show()` 之前调 `screenOrientBegin()`，
  读一次加速度，倒放就直接以倒放朝向开机（开机动画也跟着正）。
  `splash.cpp` 里原来那句 `setRotation(UI_ROTATION)` 已删除——rotation 统一由本模块管。
- **重画时机**：`loop()` 里 `if (screenOrientPoll()) uiDraw(s_ui);`。改 rotation 只换
  面板扫描方向，屏上**已有的像素不会跟着变**，所以必须整帧重推一次（曲线页也走
  `uiDraw` 的全帧路径）。之后曲线列 / 心率数字的局部 `pushSprite` 坐标语义不变，
  M5GFX 按当前 rotation 自己换算。
- **失败兜底**：IMU 打不开（`M5.Imu.isEnabled()` 为 false，如 Plus2 的 BMI270，
  M5Unified 0.1.6 不认）→ 屏向固定设计朝向，界面照常；翻转后若宽高不是 240x135
  则回退 rotation 1 并打日志。
- **符号只有一个**：上板若「正放却显示倒的」，把 `screen_orient.cpp` 的 `kOrientSign`
  改成 `-1.0f`。

## 测试与验证

- **屏向跟随未上板验证**（2026-11-23 加）：判定轴与符号来自 M5StickC 上实测过的
  Orient 库（`accX > 0 → rotation 1`），但本机固件未跑过；M5Unified / M5GFX 的
  `M5.Imu.isEnabled()` / `getAccel()` / `Display.getRotation()` / `dmaBusy()`
  已按 `.pio/libdeps/m5stick-c-ui-v1` 里的 0.1.6 / 0.1.x 源码逐个核对存在且签名一致。
  上板判据：横屏正放时不翻（rotation 1），在屏幕平面里转 180° 后约 0.4 s 翻成 3；
  串口有 `[IMU] X +.xxg -> rotation 3 (upside down)`。
  **三处都要看**：① 整帧 `uiDraw`（翻转瞬间重画）；② 曲线页的 1 列局部推送
  （`s_col.pushSprite`，走 Panel_LCD::writeImage → setWindow 同一路径，理论上跟随当前
  rotation）；③ 心率数字局部刷新（`s_num`）。若 ①②③ 里只有整帧对、局部错位，
  说明该 M5GFX 版本的旋转下局部推送不可用 —— 退路是曲线页翻转后改成整帧重画
  （把 `uiWavePush` 的 `draw` 传 false，只靠 `uiDraw`）。
- **未编译、未上机**（按约定由用户执行 `pio run -e m5stick-c-ui-v1`）。
- 已做的静态核对：
  - 驱动/绘制/FDRS 的 API 与 M5GFX 0.1.12 源码（`test/PIO/M5stickCPlus_PIO/lib`）逐一核对：
    `setFont(const IFont*)`、`drawString` 顶部定位语义（LGFXBase.cpp draw_string +
    GFXfont::getDefaultMetric）、无 `created()` 方法（改用 createSprite 返回值）等；
  - 数字字库生成后解码回渲与 Pillow 原图逐字符像素数一致（校验逻辑内置于
    `tools/gen_gfx_font.py`；过程校验图已清理）；
  - 图标染色阈值/缩放、内存占用（63KB sprite + FDRS）为估算，真机以实测为准。
- 预览脚本修正过"文字/图标漏乘 6 倍超采样"bug，字号已经像素量测复核。
