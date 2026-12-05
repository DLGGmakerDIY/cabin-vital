MAC:python3 -m esptool --chip esp32p4 write-flash 0x0 merged-binary.bin

# M5Stack Core Tab5 (ESP32-P4) 合并固件

本目录存放 `merge-bin` 生成的整包合并固件，可直接从 flash 地址 `0x0` 一次性烧写，无需再按偏移逐个烧写。

## 固件说明

| 文件                                         | 目标芯片     | 适用芯片版本         | 分区表                                 |
| ------------------------------------------ | -------- | -------------- | ----------------------------------- |
| `xiaozhi-m5stack-tab5-p4x-esp32p4-16m.bin` | ESP32-P4 | Rev >= v3（P4X） | `partitions/v2/16m.csv`（16MB Flash） |

> 注意：该固件是为 **Rev >= v3 的 P4X 芯片**构建的，不要强行刷入 Rev 1.x 芯片。  
> 误用时烧录工具会报：  
> `bootloader/bootloader.bin requires chip revision in range [v3.0 - v3.99] (this chip is revision v1.x)`。

## 1. Merge-Bin 生成命令

在项目根目录、ESP-IDF 环境已生效的前提下执行：

```sh
idf.py merge-bin --output firmware/xiaozhi-m5stack-tab5-p4x-esp32p4-16m.bin
```

底层等价于 esptool（与 `build/flash_args` 一致）：

```sh
python -m esptool --chip esp32p4 merge-bin \
  -o firmware/xiaozhi-m5stack-tab5-p4x-esp32p4-16m.bin \
  --flash-mode dio --flash-freq 80m --flash-size 16MB \
  0x2000    build/bootloader/bootloader.bin \
  0x8000    build/partition_table/partition-table.bin \
  0xd000    build/ota_data_initial.bin \
  0x800000  build/generated_assets.bin \
  0x20000   build/xiaozhi.bin
```

## 2. 整包烧写命令（推荐，合并固件）

```sh
python -m esptool --chip esp32p4 --port COMx write_flash 0x0 firmware/xiaozhi-m5stack-tab5-p4x-esp32p4-16m.bin
```

等价命令：`python -m esptool --chip esp32p4 --port COMx write_flash firmware/xiaozhi-m5stack-tab5-p4x-esp32p4-16m.bin`

## 3. 分偏移烧写命令（等价于逐 bin 烧写）

```sh
python -m esptool --chip esp32p4 --port COMx --flash-mode dio --flash-freq 80m --flash-size 16MB \
  0x2000    build/bootloader/bootloader.bin \
  0x8000    build/partition_table/partition-table.bin \
  0xd000    build/ota_data_initial.bin \
  0x800000  build/generated_assets.bin \
  0x20000   build/xiaozhi.bin
```

> 将 `COMx` 替换为实际的串口号（Windows 上如 `COM3`）。
