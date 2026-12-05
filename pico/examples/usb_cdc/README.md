# examples/usb_cdc

MAX32625PICO 做 USB **CDC 虚拟串口**（电脑上就是一个 COM 口）。  
程序会：闪红灯、定时打体征占位行、把你发来的一行回成 `ECHO,...`。  
**2026-09-04 电脑串口已实测。** 下载 Windows / Mac 通用。

## 编译烧录

```text
pio run
pio run -t upload
```

第一次（只做一次）：按住板上按键再插 USB，进 **MAINTENANCE** 盘再烧。烧完**不要按键**拔掉再插回电脑。

以后每次下载：USB 插着电脑，关掉串口监视器，直接 `pio run -t upload`。脚本会自动给 COM 口发 `BOOT`，板子自己进 MAINTENANCE 并写入新程序（Windows 和 Mac 通用）。也可以在串口里手动发一行 `BOOT` 再回车。

## 用什么软件（Windows）

PICO 枚举成功后，设备管理器 → **端口 (COM 和 LPT)** 里会出现「USB 串行设备 (COMx)」。  
任何**串口助手**都能收发，波特率填 **115200**（USB CDC 实际不靠波特率）。

| 软件 | 用途 |
|------|------|
| **PlatformIO 串口监视器** | 和工程在一起，能收也能发 |
| **PuTTY** | 连接类型 Serial，COM 号，115200 |
| 串口助手（SSCOM、友联等） | 国内常用，勾选「发送新行」；**必须勾 DTR**（有的还要勾 RTS） |
| `tools/listen_pico.py` | **只能看接收**，不能发命令 |

推荐先用 PIO（在 `firmware/pico/examples/usb_cdc` 目录）：

```text
pio device monitor -b 115200 --port COM3
```

COM 号改成设备管理器里的。窗口里能看到 PICO 打来的字；在窗口里打一行字回车，就是发给 PICO。

## 怎样算 USB 通了

分两步，**先收再发**。

**1. 电脑能收到 PICO（下行通）**

监视器里大约每 0.5 秒一行：

```text
PICO,HR=0,SPO2=0,OK=0
```

没接传感器，`OK=0` 正常。能稳定刷这行，说明：枚举成功、COM 口对、PICO 在发。

**2. PICO 能收到电脑（上行通）**

在监视器里输入（然后回车）：

```text
hello
```

过最多约 0.5 秒应出现：

```text
ECHO,hello
```

能回显，双向 USB 都通了。

## 对不上时

| 现象 | 处理 |
|------|------|
| 没有 COM 口，还是 U 盘 | 应用程序没烧上，重新按键进 MAINTENANCE 烧 |
| 有 COM、灯闪、没有 `PICO,...` | 先勾 **DTR**（有的助手还要勾 **RTS**）；再换 COM 口、关掉占用该口的其他软件 |
| 有 `PICO,...` 但发 `hello` 没有 `ECHO` | 确认发送带换行；PIO monitor 回车即可 |
| 打不开 COM | 被别的串口助手占用，先关掉再开 |

电脑双向都通了，再把同一套固件插到 Tab5 的 USB-A。
