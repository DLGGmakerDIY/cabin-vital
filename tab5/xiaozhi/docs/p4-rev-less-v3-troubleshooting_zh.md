# ESP32-P4 revision < 3 摄像头 Illegal instruction 排查

本文记录一次 P4 rev v1.3 开发板上摄像头启用即崩溃的完整定位过程，
并给出可复用的排查方法。实际设备：M5Stack Tab5，ESP-IDF 6.1。

## 现象

设备上电启动正常，能连 WiFi，但一进入需要摄像头的状态就立刻重启：

```
Guru Meditation Error: Core  0 panic'ed (Illegal instruction)
```

M5Stack Tab5 的实际 revision 是 **v1.3**（`esptool chip-id` 可确认），
而带摄像头且能用的变体是 `m5stack-tab5-p4x`，后者要求 rev >= 3。

## 定位步骤

### 1. 先取原始寄存器信息

日志开头的这几行是唯一可靠的第一手证据：

```
MEPC    : 0x481a204c
MCAUSE  : 0x00000002
MTVAL   : 0x20fac7b3
```

- `MCAUSE = 0x2` = **Illegal instruction**
- `MTVAL` 在 RISC-V 的 illegal instruction 异常里存的是**出错指令本身**

`MCAUSE` 是 0x2 而不是 0x5/0x7/0xd（load/store/页错误），基本可以排除
内存越界、栈溢出、缺页这类常见原因——CPU 连指令都没能取对。

### 2. 不要相信 monitor 解析出的函数名

这一步极易把人带偏。本次日志里 monitor 报的是：

```
0x481a204c: func@4002a0b4+0x36c (P)  // 显示为 DVP 相关函数
```

**这个符号是错的。** 因为日志同时有：

```
--- WARNING: Checksum mismatch between flashed and built applications.
```

monitor 用本地 ELF 解析设备回溯，本地 ELF 和板上镜像不是同一个构建，
解析结果自然全是错的（对应函数名在不同构建里地址完全不同）。

正确做法是手工解析：

```sh
riscv32-esp-elf-addr2line -pfiaC -e build/xiaozhi.elf 0x481a204c
```

本次解析结果指向 `esp_ipa_pipeline_create()` 内部偏移 `+0x294`，
和 DVP 没有任何关系。

### 3. 确认是 ISA 指令问题，而不是外设问题

拿到可疑函数后，反汇编看它到底执行了什么指令：

```sh
riscv32-esp-elf-objdump -d --start-address=0x481a2000 --stop-address=0x481a20a0 build/xiaozhi.elf
```

`MTVAL = 0x20fac7b3` 解码为一条 **Zba 扩展指令 `sh2add a5,s5,a5`**。
`sh2add` 属于 RISC-V **Bitmanip（Zba/Zbb）** 扩展，**P4 rev < 3 的内核不支持**，
执行即触发 illegal instruction。

到这里已经能定性：**这不是 DVP/摄像头驱动的 bug，是二进制里混进了目标芯片跑不了的指令。**

### 4. 找出是谁调用了这个库

`esp_ipa_pipeline_create` 属于组件 `espressif/esp_ipa`。全局搜索调用点：

```sh
grep -rn "esp_ipa_pipeline_create" managed_components/
```

唯一调用点在 `managed_components/espressif__esp_video/src/esp_video_isp_pipeline.c:1410`，
由 **ISP 流水线控制器**触发。

### 5. 确认是预编译库的问题，不是源码

对不同 IDF 版本自带的 `libesp_ipa.a` 扫同一段代码（脚本见文末）：

| IDF 版本 | `libesp_ipa.a` 中的位操作指令数 |
| --- | --- |
| v5.4 / v5.5 | 0 |
| v6.0 及以上 | 160 |

**上游只提供 rev >= 3 的预编译库，没有 less_v3 变体**（`dependencies.lock` 里也只有一个版本），
所以换组件版本或改 `idf_component.yml` 都解决不了。

### 6. 排除 DVP 和 PSRAM

在动结论前把两个常见嫌疑对象排除掉：

- **DVP**：崩溃点在 CPU 取指令阶段，摄像头还没产生任何数据，不可能是总线时序问题。
- **PSRAM**：分配或访问 PSRAM 失败会报 `ESP_ERR_NO_MEM` 或页错误（`MCAUSE` 0x5/0xd），
  不是 `MCAUSE` 0x2。

## 根因

`sdkconfig.defaults.esp32p4` 里全局开着：

```
CONFIG_ESP_VIDEO_ENABLE_ISP_PIPELINE_CONTROLLER=y   # 第 25 行
```

这个选项让 `esp_video` 在摄像头初始化时创建 ISP 流水线控制器，
后者调用 `espressif/esp_ipa`。而 IDF 6.0+ 的 `libesp_ipa.a` 是按 rev >= 3 编译的，
含 P4 rev < 3 不支持的 Zba 指令，于是**任何 rev < 3 的 P4 板子只要开摄像头就必崩**。

## 修复

在 `scripts/build.py` 里按芯片 revision 追加配置：

```python
_REV_LESS_V3_OPTIONS = [
    "CONFIG_ESP_VIDEO_ENABLE_ISP_PIPELINE_CONTROLLER=n",
]
```

在 `_apply_auto_selects()` 中配合 `CONFIG_ESP32P4_SELECTS_REV_LESS_V3=y` 生效——
这个 `REV_LESS_V3` 开关由各板 `config.json` 的 `sdkconfig_append` 按芯片 revision 设置。

放在 `build.py` 而不是 `config.json`，是因为需要覆盖**所有** rev < 3 的板子
（不止 Tab5，还有 12 个其他变体），且以后新增板子自动继承。

单测见 `scripts/tests/test_build.py::test_p4_rev_less_v3_drops_isp_pipeline_controller`。

### 效果

```sh
strings build/xiaozhi.bin | grep -m1 m5stack-tab5          # 板型正确
riscv32-esp-elf-nm --defined-only build/xiaozhi.elf | grep -w esp_ipa_pipeline_create   # 无输出
riscv32-esp-elf-objdump -d build/xiaozhi.elf | grep -cE '\b(sh2add|andn|orn)\b'        # 0
```

实机启动正常：

```
sc202cs: Detected Camera sensor PID=0xeb52
EspVideo: Camera init success, captured 150 frames in 5013ms
```

## 代价

关闭 ISP 流水线控制器意味着**摄像头没有 IPA 提供的 AEC（自动曝光）/AWB（自动白平衡）/AF（自动对焦）**。
出图能用，但环境光变化时会明显不如有 AE 的状态。

如果你的 rev < 3 板子对画质要求高，唯一的出路是让上游提供 rev < 3 的预编译库
（或自行按 rev < 3 重新编译 `esp_ipa`），目前这条路不通。

## 可复用：扫二进制里的非法指令

验证固件能否在目标芯片上运行：

```sh
#!/bin/bash
# 用法: check-isa.sh <elf>
set -u
ELF="${1:?用法: $0 <elf.elf>}"
ZBA_ZBB='\b(sh1add|sh2add|sh3add|andn|orn|xnor|clz|ctz|cpop|sext\.b|rol|ror|rori)\b'
N=$(riscv32-esp-elf-objdump -d "$ELF" | grep -cE "$ZBA_ZBB")
echo "位操作(Zba/Zbb)指令数: $N"
[ "$N" -gt 0 ] && echo "警告: rev < 3 的 P4 会在这些指令上崩溃" || echo "OK"
```

判断芯片 revision：

```sh
esptool --chip esp32p4 -p /dev/tty.usbmodem14301 chip-id
```

## 排查这类崩溃的通用顺序

1. 抓 `MEPC` / `MCAUSE` / `MTVAL`——**先确认异常类型**
2. 看到 checksum mismatch 就**放弃** monitor 的符号，改手工 `addr2line`
3. `MCAUSE=0x2` → 直接反汇编 `MTVAL` 指向的指令
4. 识别出是 ISA 扩展指令 → 查该扩展的芯片支持矩阵
5. 定位到是**预编译库**而非源码 → 找条件开关绕开，或自建工具链重编
6. 改完用扫指令脚本 + 实机启动日志**双重验证**

日常构建与板子切换流程见 [build-workflow_zh.md](build-workflow_zh.md)。

## 相关文件

| 路径 | 说明 |
| --- | --- |
| `scripts/build.py` | `_REV_LESS_V3_OPTIONS`：rev < 3 自动关闭 ISP 流水线控制器 |
| `scripts/tests/test_build.py` | 对应单元测试 |
| `sdkconfig.defaults.esp32p4` | 第 25 行全局开启 ISP 流水线控制器（问题源头） |
| `main/boards/m5stack/tab5/config.json` | Tab5 各变体及 `REV_LESS_V3` 开关 |
| `managed_components/espressif__esp_video/src/esp_video_isp_pipeline.c` | `esp_ipa_pipeline_create()` 唯一调用点（约 1410 行） |
| `managed_components/espressif__esp_ipa/` | 含 Zba 指令的问题预编译库 |
