# ESP32-P4 rev<3 预编译库非法指令崩溃排查

本文记录 M5Stack Tab5（ESP32-P4 rev v1.3）在 ESP-IDF 6.1 下摄像头初始化时崩溃的完整定位过程，
以及遇到同类问题时的通用排查与处理方法。

## 现象

设备启动正常完成 PSRAM、屏幕、触摸初始化，摄像头传感器也被探测到，随后立刻崩溃：

```
sc202cs: Detected Camera sensor PID=0xeb52

Guru Meditation Error: Core 0 panic'ed (Illegal instruction). Exception was unhandled.
  MEPC:    0x481a204c
  RA:      0x481a1e22
  MCAUSE:  0x00000002
  MTVAL:   0x20fac7b3
```

## 根因

`sdkconfig.defaults.esp32p4` 全局打开了 ISP 流水线控制器：

```
CONFIG_ESP_VIDEO_ENABLE_ISP_PIPELINE_CONTROLLER=y
```

摄像头打开时 `esp_video` 会调用 `esp_ipa_pipeline_create()`（`managed_components/espressif__esp_video/src/esp_video_isp_pipeline.c:1410`）。
该函数来自预编译库 `managed_components/espressif__esp_ipa/lib/esp32p4/v6.0+/libesp_ipa.a`，
其中包含 160 条 RISC-V **Zba 位操作扩展**指令，`sh2add` 就是其中之一。
P4 rev1.3 内核没有实现 Zba，执行到即触发非法指令。

反汇编预编译库可以精确对上：

```
$ riscv32-esp-elf-objdump -d esp_ipa_pipeline.c.obj | grep -B2 sh2add
0000028e <.L76>:
 28e: 0049c783    lbu  a5,4(s3)
 292: 06fad363    bge  s5,a5,2f8
 296: 0009a783    lw   a5,0(s3)
 29a: 002a9913    slli s2,s5,0x2
 29e: 20fac7b3    sh2add a5,s5,a5      <-- 非法指令字，与 MTVAL 一致
```

`esp_ipa` 的预编译库只按 **IDF 版本** 区分（`v5.4-` / `v5.5` / `v6.0+`），**没有按芯片 revision 区分**：

| 库目录 | 位操作指令数 |
| --- | --- |
| `lib/esp32p4/v5.4-/` | 0 |
| `lib/esp32p4/v5.5/` | 0 |
| `lib/esp32p4/v6.0+/` | 160 |

也就是说，IDF 6.x 选用 `v6.0+` 这份库，就必然在 rev<3 芯片上崩溃。
截至目前上游 `espressif/esp-video-components` 仍未提供 `esp32p4_less_v3` 变体，**没有上游修复**。

## 为什么会误判成 DVP

`idf.py monitor` 打印的回溯是它用**本地 ELF** 解析出来的。这次解析用的是错误镜像：

```
I (487) app_init: ELF file SHA256:  cdcb7d61a...
--- WARNING: Checksum mismatch between flashed and built applications.
    Checksum of built application is 96f10a16...
```

板上跑的是 rev<3 镜像，本地 ELF 是 p4x 镜像，两者代码布局不同，于是同一地址被解析成
`esp_cam_ctlr_dvp_cam_disable` 之类完全无关的函数。加上 Tab5 只配置了 `.csi`、根本不会创建 DVP 设备，
这个结论本身就是矛盾的。

**规则：看到 checksum mismatch，就不要相信 monitor 给出的函数名。**

## 通用排查步骤

### 1. 先看 MCAUSE / MTVAL

- `MCAUSE = 2` 表示 Illegal instruction。
- 若 `MTVAL` 是一个可疑的指令字（`0x20fac7b3` 这种），基本可以断定是「预编译库里的非法指令」，
  而不是内存越界、栈损坏或 PSRAM 问题。

### 2. 自己做符号解析

不要用 monitor 的输出，用当前 ELF 重新解析：

```sh
riscv32-esp-elf-addr2line -pfiaC -e build/xiaozhi.elf <MEPC> <RA>
riscv32-esp-elf-objdump -d --start-address=<MEPC> --stop-address=<MEPC+0x100> build/xiaozhi.elf
```

注意预编译库通常没有调试行号，addr2line 只能给出函数名，需要靠 objdump 上下文判断。

### 3. 判断是不是「库里的非法指令」

扫描整个产物里有没有位操作扩展指令：

```sh
riscv32-esp-elf-objdump -d build/xiaozhi.elf \
  | grep -cE "\b(sh2add|sh3add|add\.uw|sll\.uw|andn|orn|xnor|clz|ctz|cpop|min|max|rol|ror)\b"
```

结果非 0，说明固件里存在 rev<3 无法执行的代码。

逐个检查预编译库：

```sh
riscv32-esp-elf-ar x libesp_xxx.a
riscv32-esp-elf-objdump -d *.obj | grep -cE "\b(sh2add|andn|orn|clz|ctz)\b"
```

### 4. 查清是哪条配置路径把它拉进来的

从崩溃函数往上找调用点，看它被哪个 Kconfig 开关控制。
本例中 `esp_ipa_pipeline_create()` 的唯一调用点被
`CONFIG_ESP_VIDEO_ENABLE_ISP_PIPELINE_CONTROLLER` 包裹。

### 5. 顺带体检其它预编译库

```sh
find managed_components -name "*.a" -path "*esp32p4*" | while read a; do echo "$a"; done
```

本仓库当前各库的位操作指令情况（IDF 6.1 + esp_video 2.4.1）：

| 组件 | rev<3 可用 |
| --- | --- |
| `espressif__esp_ipa` | **否**（`v6.0+` 含位操作指令） |
| `espressif__esp_image_effects` | 是（上游提供 `esp32p4_less_v3` 目录） |
| `espressif__esp-sr` | 是（上游提供 `esp32p4_less_v3` 目录） |
| `espressif__esp_audio_effects` | 是（`main/idf_component.yml` 用 `~1.3.0` + 注释锁住） |
| `espressif__esp_h264` / `esp_new_jpeg` / `esp_audio_codec` | 是（0 条） |

判断某个依赖是否安全的快速方法：看它 `lib/<target>/` 下有没有 revision 分支目录。

## 解决方法

**原则：rev<3 芯片上不要让这些预编译库被链接进来，用 Kconfig 开关在编译期断掉。**

本仓库在 `scripts/build.py` 中集中处理：凡带 `CONFIG_ESP32P4_SELECTS_REV_LESS_V3=y` 的构建
（各板 `config.json` 的 `sdkconfig_append` 里都会写），自动追加：

```
CONFIG_ESP_VIDEO_ENABLE_ISP_PIPELINE_CONTROLLER=n
```

效果：

- `esp_ipa_pipeline_create()` 不再被链接，整个固件位操作指令数为 0。
- p4x / rev≥3 变体不受影响，继续启用 ISP 流水线控制器。
- 一次性修好所有受影响的 rev<3 P4 摄像头变体（Tab5、esp32-p4-nano、esp32-p4-wifi6-touch-lcd 系列等 13 个构建），
  以后新增 rev<3 板子也自动生效。

**代价**：rev<3 摄像头没有 IPA 自动算法（AEC/AWB/AF），传感器工作在默认曝光/增益下，
画面亮度和色温可能不如 rev≥3，需要实机确认。

### 写这类规则时的注意事项

- 用 `CONFIG_X=n`，**不要**写 `# CONFIG_X is not set`。
  `scripts/build.py` 的 `_sdkconfig_assignments()` 只接受 `CONFIG_...=值` 形式，注释行会直接抛 `ValueError`。
- 规则放在 `scripts/build.py` 的 `_apply_auto_selects()`（与 `_NO_SPIRAM_LVGL_OPTIONS` 同类逻辑），
  不要散落到几十个 `config.json` 里，也不要改 `managed_components/`（每次重新解析依赖都会被覆盖）。
- 判据用 `CONFIG_ESP32P4_SELECTS_REV_LESS_V3=y`：非 P4 目标没有这个符号，规则自然不触发。

## 验证方法

```sh
# 1. 目标函数不再被链接
riscv32-esp-elf-nm --defined-only build/xiaozhi.elf | grep -w esp_ipa_pipeline_create   # 应无输出

# 2. 固件里没有位操作指令（注意 grep -c 在 0 匹配时返回 1，别用 && 串联）
riscv32-esp-elf-objdump -d build/xiaozhi.elf | grep -cE "\b(sh2add|andn|orn|clz|ctz)\b"   # 应为 0

# 3. sdkconfig 生效
grep ISP_PIPELINE_CONTROLLER sdkconfig        # 应为 "# CONFIG_... is not set"

# 4. 烧录实测
python3 scripts/build.py m5stack/tab5 --name m5stack-tab5
idf.py flash monitor
```

Tab5 实测结果：

```
sc202cs: Detected Camera sensor PID=0xeb52
EspVideo: Camera init success, captured 150 frames in 5013ms
```

启动无 panic，屏幕、背光、摄像头取流、WiFi 配网均正常。

## 构建环境注意事项

- board 参数是**目录**，不是板子名：`python3 scripts/build.py m5stack/tab5 --name m5stack-tab5`。
  非交互模式下有多个 `builds` 时必须带 `--name`。
- P4 变体按芯片 revision 区分：`m5stack-tab5` 支持 rev<3，`m5stack-tab5-p4x` 要求 rev≥3。
  用 esptool 确认实际 revision 再选变体，否则 bootloader 会被拒绝：
  `ERROR: 'bootloader/bootloader.bin' requires chip revision in range [v3.1 - v3.99] (this chip is revision v1.3).`
- 本机若 `idf.py` 报 `python` 与 `python3` 不一致，不要 `fullclean` 重编，改用：

  ```sh
  source /Users/dlgg/.espressif/v6.1/esp-idf/export.sh
  python3 "$IDF_PATH/tools/idf.py" -p /dev/tty.usbmodem14301 flash monitor
  ```

## 相关文件

| 路径 | 作用 |
| --- | --- |
| `scripts/build.py` | `_REV_LESS_V3_OPTIONS` 规则，按芯片 revision 关闭 ISP 流水线控制器 |
| `scripts/tests/test_build.py` | 对应单元测试 |
| `sdkconfig.defaults.esp32p4` | 全局打开 `CONFIG_ESP_VIDEO_ENABLE_ISP_PIPELINE_CONTROLLER` 的位置 |
| `main/boards/m5stack/tab5/config.json` | Tab5 的 `builds` 定义，含 `CONFIG_ESP32P4_SELECTS_REV_LESS_V3=y` |
| `main/idf_component.yml` | `esp_video` / `esp_audio_effects` 等依赖版本约束 |
| `managed_components/espressif__esp_ipa/` | 出问题的预编译库（`lib/esp32p4/v6.0+/`） |
| `managed_components/espressif__esp_video/src/esp_video_isp_pipeline.c` | `esp_ipa_pipeline_create()` 的唯一调用点 |
