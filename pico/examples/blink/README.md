# examples/blink

MAX32625PICO 板载 RGB 红灯闪烁，并枚举成 **USB 串口**（COM 口）。  
目标：插上电脑就能下载，不必每次按键再上电。  
**2026-09-04 已实测：** 红灯闪、COM 口出现、助手勾 DTR 后能看到 `BLINK`。**2026-09-05 Mac 下载已通。**

## 第一次（只要做一次）

按住板上按键再插 USB，进 **MAINTENANCE**，在本目录：

```text
pio run -t upload
```

烧完后**不要按键**再插回电脑。设备管理器 → **端口 (COM 和 LPT)** 应出现「USB 串行设备 (COMx)」。红灯闪。串口助手打开该 COM 后勾 **DTR**（有的还要勾 **RTS**），大约每 0.6 秒一行 `BLINK`。`pio device monitor` 一般会自己拉 DTR。

## 以后每次下载

USB 插着电脑，关掉串口监视器，直接：

```text
pio run -t upload
```

脚本会给 COM 口发 `BOOT`，板子自己进 MAINTENANCE 并写入新程序。也可以在串口里手动发一行 `BOOT` 再回车。

备用：按住按键约 1 秒（不要拔 USB）。

## 对不上时

| 现象 | 处理 |
|------|------|
| 没有 COM 口，还是 U 盘 | 应用程序没烧上，重新按键进 MAINTENANCE 烧 |
| 灯闪、有 COM，助手里没有 `BLINK` | 勾 **DTR**，有的软件还要勾 **RTS**（2026-09-04 踩过） |
| 打不开 COM | 被别的串口助手占用，先关掉再开 |
