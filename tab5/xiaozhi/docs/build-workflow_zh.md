# 固件构建与日常开发流程

本文覆盖日常开发中的编译、板子切换、VSCode 集成、配置管理和固件验证。
**新增板子**的完整步骤见 [custom-board.md](custom-board.md)，本文不重复。

文中所有结论均在 M5Stack Tab5（ESP32-P4 rev v1.3，ESP-IDF 6.1）上实测验证过。

## 构建入口

`scripts/build.py` 是本项目的规范构建入口，板型和变体信息由它注入：

```sh
python3 scripts/build.py <board-directory> --name <variant>
```

**board 参数是目录，不是板子名**。例如 Tab5 在 `main/boards/m5stack/tab5/`：

```sh
python3 scripts/build.py m5stack/tab5 --name m5stack-tab5   # rev<3
python3 scripts/build.py m5stack/tab5 --name m5stack-tab5-p4x   # rev>=3
```

其它常用参数：

| 命令 | 作用 |
| --- | --- |
| `python3 scripts/build.py --list-boards` | 列出所有板子与变体名 |
| `python3 scripts/build.py m5stack/tab5 --list-wake-words` | 列出可用唤醒词 |
| `python3 scripts/build.py m5stack/tab5 --name m5stack-tab5 --zip` | 额外打包成 `releases/v<version>_<name>.zip` |
| `python3 scripts/build.py m5stack/tab5 --name <变体> --options '<JSON>'` | 覆盖该变体的语义化选项（语言、唤醒词等） |

多变体的板子在非交互环境下**必须**带 `--name`，否则脚本会停下来等提示。

## VSCode 插件按钮的适用边界

ESP-IDF 插件的 Build / Flash 按钮执行的就是 `idf.py build` / `idf.py flash`，
**不经过 `scripts/build.py`**。因此能否使用，取决于 `sdkconfig` 是否还在。

| 场景 | 能否用插件按钮 | 说明 |
| --- | --- | --- |
| 改代码后增量编译 | 可以 | `sdkconfig` 在就够了 |
| 编译后烧录、打开 monitor | 可以 | |
| Full Clean / 误删 `sdkconfig` | 先恢复再用 | `git checkout -- sdkconfig` |
| 升级 ESP-IDF 后首次编译 | 先恢复再用 | |
| **切换板子 / 变体** | **不可以** | 必须用 `scripts/build.py` |
| 覆盖语言、唤醒词等选项 | **不可以** | 必须用 `scripts/build.py --options` |

原因：板型选择是 per-developer 的，没法写进全局配置（写进 `sdkconfig.defaults.esp32p4`
就等于所有人默认编译同一块板）。插件拿不到 `-DBOARD_NAME` 和生成的配置片段，
只会退回 `sdkconfig.defaults*`。

**切换板子后 `sdkconfig` 会被改写成新板型的配置**。此时 `git status` 会显示 `M sdkconfig`，
这是正常现象，不要随手提交。

## sdkconfig 纳入版本控制

本仓库把 `sdkconfig` 纳入 git 跟踪（`.gitignore` 中已移除该条目）。
它的作用是**锁定当前板型的完整配置**，让误删 `sdkconfig` 后可以一条命令恢复。

### 重要限制

- **`sdkconfig` 是一次 configure 的产物，不是配置源。**
  `scripts/build.py` 每次构建都会把 `sdkconfig` 移到 `sdkconfig.old`，
  再按 `sdkconfig.defaults*` 和它生成的配置片段重新生成。
  **手工写进 `sdkconfig`、但不在 defaults 里的选项会在下一次 `build.py` 后消失。**
  配置要持久化，只能写进 `sdkconfig.defaults*`、`config.json` 的 `sdkconfig_append`，
  或 `scripts/build.py` 的规则里。
- 默认值等于「Tab5 + rev<3」。别人 clone 或 `git pull` 后直接编译，出来的是 Tab5 固件。
- 只有在想把当前板型固化为仓库默认值时才提交 `sdkconfig`。

### Full Clean 后的恢复

```sh
git checkout -- sdkconfig
python3 scripts/build.py m5stack/tab5 --name m5stack-tab5   # 建议随后跑一次，让状态一致
```

## 切换板子的正确流程

```sh
source /Users/dlgg/.espressif/v6.1/esp-idf/export.sh

# 1. 查变体名
python3 scripts/build.py --list-boards | grep -i tab5

# 2. 编译（P4 变体按芯片 revision 区分，先用 esptool 确认实际 revision）
python3 scripts/build.py m5stack/tab5 --name m5stack-tab5

# 3. 烧录
python3 "$IDF_PATH/tools/idf.py" -p /dev/tty.usbmodem14301 flash
```

变体选错时 bootloader 会直接拒绝：

```
ERROR: A fatal error occurred: 'bootloader/bootloader.bin' requires chip revision
in range [v3.1 - v3.99] (this chip is revision v1.3).
```

用 `esptool chip-id` 确认实际 revision 再选 `-p4x` 还是普通变体。

## 验证固件是否正确

编译完先花 3 秒自检，能挡掉绝大多数「编出来不是这块板」的问题：

```sh
source /Users/dlgg/.espressif/v6.1/esp-idf/export.sh

# 1. sdkconfig 里的板型和关键开关是否正确
grep -E "^CONFIG_BOARD_TYPE_M5STACK|ISP_PIPELINE_CONTROLLER" sdkconfig
# 期望：CONFIG_BOARD_TYPE_M5STACK_CORE_TAB5=y

# 2. 固件里的板型标识
strings build/xiaozhi.bin | grep -m1 "m5stack-tab5"

# 3. 固件里有没有 rev<3 无法执行的位操作指令（期望 0）
riscv32-esp-elf-objdump -d build/xiaozhi.elf \
  | grep -cE "\b(sh2add|sh3add|andn|orn|xnor|clz|ctz|cpop|rol|ror)\b"
```

> `grep -c` 在 0 匹配时返回退出码 1，**不要用 `&&` 串联**，否则后面的命令不会执行。

烧录后确认启动正常，Tab5 应出现：

```
sc202cs: Detected Camera sensor PID=0xeb52
EspVideo: Camera init success, captured 150 frames in 5013ms
```

## 常见陷阱

### `python` 与 `python3` 不一致

```
'/Users/.../bin/python' is currently active in the environment while the project
was configured with '/Users/.../bin/python3'. Run 'idf.py fullclean' to start again.
```

不必 `fullclean` 重编，用显式的解释器调用即可：

```sh
python3 "$IDF_PATH/tools/idf.py" -p /dev/tty.usbmodem14301 flash monitor
```

### monitor 报的函数名不可信

`idf.py monitor` 用**本地 ELF** 解析设备回溯。若日志里出现

```
--- WARNING: Checksum mismatch between flashed and built applications.
```

说明本地 ELF 和板上镜像不是同一个，解析出的函数名全是错的。此时应自己解析：

```sh
riscv32-esp-elf-addr2line -pfiaC -e build/xiaozhi.elf <MEPC> <RA>
```

### rev<3 芯片上的预编译库

`espressif/esp_ipa` 的 IDF 6.0+ 预编译库含 RISC-V Zba 位操作指令，
P4 rev<3 内核执行即崩溃。仓库已在 `scripts/build.py` 中按
`CONFIG_ESP32P4_SELECTS_REV_LESS_V3=y` 自动关闭 ISP 流水线控制器。
详见 [p4-rev-less-v3-troubleshooting_zh.md](p4-rev-less-v3-troubleshooting_zh.md)。

## 打包发布

```sh
python3 scripts/build.py m5stack/tab5 --name m5stack-tab5 --zip
```

产出 `releases/v<version>_<name>.zip`，内含 `build/merged-binary.bin`
（从 `0x0` 开始的 16 MB 全量镜像）。烧录：

```sh
python -m esptool --chip esp32p4 -b 460800 --before default-reset --after hard-reset \
  write-flash --flash-mode dio --flash-size 16MB --flash-freq 80m 0x0 merged-binary.bin
```

注意 `releases/` 已在 `.gitignore` 中，属于生成物，不要手工编辑或提交。

## 相关文件

| 路径 | 作用 |
| --- | --- |
| `scripts/build.py` | 规范构建入口；板型/变体解析、配置片段生成、rev 守卫规则 |
| `main/boards/<厂商>/<板子>/config.json` | 板型、芯片目标、各变体的 `sdkconfig_append` |
| `sdkconfig.defaults` / `sdkconfig.defaults.<target>` | 受版本控制的默认配置；IDF 会自动加载 `<target>` 后缀那份 |
| `sdkconfig` | 已纳入版本控制，锁定当前板型的完整配置 |
| `.vscode/settings.json` | IDF 插件设置（`IDF_TARGET`、端口、烧录类型） |
| `docs/custom-board.md` | 新增板子的完整步骤 |
