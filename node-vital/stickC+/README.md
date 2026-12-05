# M5StickC Plus 无线体征 Node

M5StickC Plus + 18650C + MAX30102，按 FDRS Node → ESP-NOW 网关 → Tab5 上报心率 / 血氧。

## 目录结构（2026-10-26 调整后）

```
stickC+/
├── platformio.ini              # 双 env：m5stick-c（UIv0）/ m5stick-c-ui-v1（UIv1，默认）
├── include/                    # 工程头文件（所有 env 共用，经 build_flags -I include）
│   ├── Free_Fonts.h            #   FreeFont 别名（FSSB9/FSSB12/...）
│   ├── Digits48pt7b.h          #   自造大号数字 GFX 字库（cap 35px，勿手改）
│   ├── heartrate_hex.h / oxygen_hex.h   # 心率 / 血氧图标（RGB565）
│   └── fdrs_node_config.h      #   FDRS Node 配置（READING_ID / 网关 MAC / 数据类型）
├── lib/
│   ├── max30102_vital/         # ★ MAX30102 驱动共用库（UIv0/UIv1 及后续 env 共用）
│   │   ├── library.json
│   │   └── src/max30102_sensor_functions.{h,cpp}
│   └── Farm-Data-Relay-System-2.0.1/    # FDRS 库
├── src/                        # ★ 构建源码根（PIO 只认 src/，按子目录 + build_src_filter 选）
│   ├── UIv0/                   #   原始界面（参照版，仍可独立编译）
│   │   └── main.cpp
│   └── UIv1/                   # ★ 当前界面：A3 双卡片 + 状态栏（Tab5 同风格）
│       ├── main.cpp / ui_v1.{h,cpp}
│       ├── screen_orient.{h,cpp}   # 屏向跟随（IMU 判正放/倒放，画面转 180°）
│       └── README.md           # 设计说明 / 风格对齐表 / 实现约束
├── test/UIv1/design/           # Pillow 预览脚本与渲染图（UI 定稿依据，不参与编译）
└── tools/
    └── gen_gfx_font.py         # Digits48pt7b.h 生成器（含解码回渲自校验）
```

**为什么源码必须在 `src/` 下**：`src_dir` 是 `[platformio]` 全局选项，写在 `[env:]`
里不生效（PIO 6.2.0 构建器只读全局段），多 UI 共存需用 src 子目录 +
per-env `build_src_filter` 圈选；`test/` 只放设计稿等非编译物。

**驱动库化**：`MAX30102_sensor_functions.*` 抽到 `lib/max30102_vital`，一份实现供
所有 env 共用。保留原 API
（`initMAX30102Sensor / sensorLoop / getAverageHeartRate / getCurrentSPO2`），
新增汇总状态 `vitalState()`（SensorError / NoFinger / WeakSignal / Measuring）。
**不要在 src/UIv*/ 或 test/ 下再放驱动副本**（会撞重复定义）。

## 编译与烧录

```bash
cd firmware/node-vital/stickC+
pio run                          # 默认 env = m5stick-c-ui-v1（UIv1，当前主用）
pio run -t upload
pio run -e m5stick-c             # 编译 UIv0（参照版）
```

按用户约定，编译 / 烧录由用户执行，AI 只做静态核对。

## 发布固件（prebuilt）

| 版本 | 文件（`firmware/`） | 打包日期 | 说明 |
|---|---|---|---|
| **V1.1** | `Vital_V1.1_m5stickcplus_merged.bin` | 2026-11-25 | UIv1 全功能 + **IMU 屏向跟随** + ESP-NOW 钉信道 1，整片从 0x0 烧 |
| V1.0 | `Vital_V1.0_m5stickcplus_merged.bin` | 2026-10-27 | 存档版，**无翻屏**、无钉信道补丁 |

版本号唯一来源是 `src/UIv1/splash.h` 的 `UI_SPLASH_VERSION`：开机动画右下角显示，
串口第一行打 `[BOOT] node-vital stickC+ UIv1 V1.1 booting...`。烧录命令、上板自检清单和
merge-bin 重新打包步骤见 [`firmware/README.md`](./firmware/README.md)。

## 文件职责（UIv1）

| 文件 | 职责 |
|------|------|
| `src/UIv1/main.cpp` | 板级对象、传感器状态机取数、电池采样、FDRS 每秒上报、UI 10Hz 刷新 |
| `src/UIv1/ui_v1.{h,cpp}` | A3 界面全部绘制（全屏 M5Canvas 离屏合成 + pushSprite） |
| `src/UIv1/screen_orient.{h,cpp}` | 屏向跟随：MPU6886 判「正放 / 倒放」，在同一个横屏里翻 180° |
| `lib/max30102_vital/src/*` | MAX30102 初始化 / 非阻塞采样 / hr_est 心率 + Maxim 血氧 / 状态汇总 |
| `tools/gen_gfx_font.py` | 生成 `include/Digits48pt7b.h`（Arial Bold 48px em，含回渲校验） |

## 屏向跟随（IMU 翻转，2026-11-23 加，随 **V1.1** 发布）

与 Tab5（BMI270）、Core2（MPU6886）同一套做法：只看一根轴的重力分量，只区分
**正放 / 倒放**两种姿态，在同一个横屏里把画面转 180°，不转竖屏（界面写死 240x135）。
（V1.0 的预编译 bin 是 10-27 打的，**不含**这段代码，所以屏向固定在横屏。）

- 判定轴＝**竖屏 X 轴**：横屏拿在手里时长边水平，重力落在短边方向。`|ax| > 0.80 g`
  才认这条长边朝下；平放、斜靠、竖着拿都到不了门限，保持当前朝向。
  `ax > 0.80` → `rotation 1`（设计朝向），`ax < -0.80` → `rotation 3`（同一横屏转 180°）。
  轴与符号依据 M5StickC 上实测过的 Orient 库（`whatLandscape() => accX > 0 ? 1 : 3`）。
- 一阶低通 0.30 + 连续 4 次（约 0.4 s）确认才翻一次，同一侧锁住后不再重复设置，
  门限附近不会来回翻。
- 开机在 `splash` **之前**读一次加速度：倒着放就直接以倒放朝向开机，开机动画也是正的
  （`splash.cpp` 不再改 rotation，屏向统一由 `screen_orient` 管）。
- 翻转后屏上还是旧朝向的像素，所以 `loop()` 里 poll 返回 true 时**整帧重画**一次
  （`uiDraw(s_ui)`）；局部 sprite（曲线列、心率数字）坐标语义不变，M5GFX 按当前 rotation
  推送。
- 日志（115200）：`[IMU] boot accel X=..g`、`[IMU] X +.xxg -> rotation 3 (upside down)`；
  IMU 打不开时只有一行 `no MPU6886`，界面照常显示。
- **上板若发现「明明正放、画面却是倒的」**：把 `screen_orient.cpp` 的 `kOrientSign`
  改成 `-1.0f`（两个姿态互换），只有这一个符号要调。

## 界面（UIv1 · 方案 A3）

双卡片（SpO2 蓝 / HR 红）+ 底部 24px 状态栏四态
（测量中 / 未放手指 / 传感器未连接 / 信号弱）+ 顶行品牌字与分段电池。
设计稿、四状态图与风格对齐表见 `src/UIv1/README.md`；实现与预览图坐标一一对应
（预览基线定位 → 真机 drawString 顶部定位，换算规则写在 `ui_v1.cpp` 文件头）。

## 接线

| M5StickC Plus | MAX30102 |
|---------------|----------|
| HAT SDA GPIO0 | SDA |
| HAT SCL GPIO26 | SCL |
| 5V / GND | VCC / GND |

Grove 口（32/33）作为备用总线，初始化时自动尝试。

## FDRS 数据类型约定

| 含义 | 类型宏 | 值 |
|------|--------|-----|
| 心率 | `HEART_RATE_T` | 50 |
| 血氧 | `SPO2_T` | 51 |

网关和 Tab5 前端需要按同样约定解析。

## 调试

串口 115200，打开 DTR 后可看到 FDRS 调试输出与发送状态。
