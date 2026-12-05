# Vital 预编译固件（M5StickC Plus · UIv1）

| 文件 | 版本 | 打包日期 | 内容 |
|---|---|---|---|
| `Vital_V1.1_m5stickcplus_merged.bin` | **V1.1（当前）** | 2026-11-25 | UIv1 双卡片 + 曲线页 + **IMU 屏向跟随** + 电池 + ESP-NOW 钉信道 1 |
| `Vital_V1.0_m5stickcplus_merged.bin` | V1.0（存档） | 2026-10-27 | UIv1 定稿版，**无 IMU 翻屏** |

两个都是整片固件（bootloader + 分区表 + 程序），从地址 **0x0** 烧。ESP32 / DIO / 40MHz / 4MB，
参数已写进镜像头。开机动画右下角显示版本号（`Vital V1.1`），串口第一行是
`[BOOT] node-vital stickC+ UIv1 V1.1 booting...` —— 用这两处确认板上跑的是哪一版。

## V1.1 相对 V1.0 的变化

1. **新增 IMU 屏向跟随**（`src/UIv1/screen_orient.{h,cpp}`）：MPU6886 判「正放 / 倒放」，
   横屏里自动翻 180°；开机前就读一次加速度，倒着拿时连开机动画都是正的。
   屏向统一由 `screen_orient` 管，`splash.cpp` 不再自己设 rotation（否则会把倒放姿态冲掉）。
2. **新增在线心跳**：没测量数据可发时每 3 s 发一帧 `{"id":1,"type":52,"data":<电量%>}`，
   Tab5 靠它判「设备在线」——开机、没放手指也显示在线待机（`--`），12 s 没心跳才离线。
   协议与判定口径见 `protocol/uart_gateway.md` §4.1。
3. **ESP-NOW 初始化补丁**（`lib/Farm-Data-Relay-System-2.0.1/src/fdrs_node.h`）：清掉 NVS 里
   残留的 AP、钉死信道 1、`peer.channel = 1`、关 WiFi 省电。网关钉在信道 1，两边不一致时
   `esp_now_send` 照样返回成功但网关一包收不到（V1.0 的库是原版，没有这段）。
4. 心率 `hr_est` / 血氧 Maxim / 界面版式与 V1.0 相同，未改动。

## 烧录

把命令里的 `COM6` 换成设备管理器里的实际端口。先关掉占用该口的串口助手或 PlatformIO monitor。

在本目录（`firmware/`）下执行：

```powershell
& "$env:USERPROFILE\.platformio\penv\Scripts\esptool.exe" --chip esp32 --port COM6 --baud 1500000 write-flash -z 0x0 .\Vital_V1.1_m5stickcplus_merged.bin
```

从工程根目录（`stickC+`）执行时，把文件路径改成 `firmware\Vital_V1.1_m5stickcplus_merged.bin`。

波特率不稳就改成 `921600` 或 `115200`。进不了下载：按住正面 **A** 键再插 USB（或按一下侧面 RST），松手后再烧。

## 上板后先看这三条

1. 串口 115200 第一行 `[BOOT] node-vital stickC+ UIv1 V1.1 booting...`，随后一行 `[IMU] boot accel X=..g Y=..g Z=..g`；
2. 正放（屏幕上沿朝上）不翻；在屏幕平面里整体转 180° 后约 0.4 s 翻成另一个方向，串口打
   `[IMU] X +.xxg -> rotation 3 (upside down)`；
3. **若正放却显示倒的** → 把 `src/UIv1/screen_orient.cpp` 的 `kOrientSign` 改成 `-1.0f` 重新编译（只有这一个符号）。

## 重新打包（源码改动后）

```bash
cd firmware/node-vital/stickC+
pio run                                  # env = m5stick-c-ui-v1
B=.pio/build/m5stick-c-ui-v1
python ~/.platformio/packages/tool-esptoolpy/esptool.py --chip esp32 merge-bin \
  -o firmware/Vital_V1.1_m5stickcplus_merged.bin \
  --flash-mode dio --flash-freq 40m --flash-size 4MB \
  0x1000 $B/bootloader.bin \
  0x8000 $B/partitions.bin \
  0xe000 ~/.platformio/packages/framework-arduinoespressif32/tools/partitions/boot_app0.bin \
  0x10000 $B/firmware.bin
```

> `boot_app0.bin` 只在 framework 包里，PIO 构建目录不带它 —— 漏了它二阶 bootloader 选不到 OTA 分区，
> 表现是烧完直接跑、OTA 数据不生效。版本号唯一来源是 `src/UIv1/splash.h` 的 `UI_SPLASH_VERSION`。
