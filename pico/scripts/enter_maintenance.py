# 烧录前：已在跑带 CDC 的 blink 时，串口发 BOOT 进 MAINTENANCE，不必拔 USB。
import getpass
import os
import sys
import time

Import("env")

# 只有"应用口"（用户程序 USBSerial 枚举出来的 CDC）才认 BOOT 命令。
# 判据来自框架源码，不是猜的：
#   framework-mbed/drivers/usb/include/usb/USBSerial.h
#   USBSerial(bool connect_blocking=true, uint16_t vendor_id=0x1f00, uint16_t product_id=0x2012, ...)
# 即 Maxim target 上 USBSerial 默认就是 1F00:2012 —— 这就是 PICO 跑起用户程序后的口。
# （MFD 的 USBPhyHw 走 Maxim 自家 VID，所以和 DAPLink 的 CDC 同名同 PID，
#   只能靠"有没有 MSD 盘"区分：有盘=在 bootloader 里，没盘=用户程序在跑、能收 BOOT。）
# 以前这里写死 0x1366（COM26）是错的：那不是 PICO，导致脚本永远找不到应用口、
# 从不发 BOOT，于是"pio 直接下载老是失败"。用户 2026-11-18 亲口纠正：PICO 不是 COM26。
BOOT_VIDS = {0x1F00}
DRIVE_NAMES = {"MAINTENANCE", "DAPLINK", "MBED"}


def _volume_drives():
    if sys.platform == "win32":
        return _windows_data_drives()
    if sys.platform == "darwin":
        candidates = ["/Volumes"]
    else:
        user = getpass.getuser()
        candidates = [
            "/run/media/%s" % user,
            "/media/%s" % user,
            "/media",
            "/mnt",
        ]

    found = []
    for base in candidates:
        if not os.path.isdir(base):
            continue
        try:
            names = os.listdir(base)
        except OSError:
            continue
        for name in names:
            vol = name.upper()
            if vol not in DRIVE_NAMES:
                continue
            path = os.path.join(base, name)
            if not (os.path.ismount(path) or sys.platform != "linux"):
                continue
            found.append((path + os.sep, vol))
    return found


def _windows_data_drives():
    import ctypes
    import string

    found = []
    bitmask = ctypes.windll.kernel32.GetLogicalDrives()
    for letter in string.ascii_uppercase:
        if bitmask & 1:
            root = letter + ":\\"
            name = ctypes.create_unicode_buffer(261)
            ctypes.windll.kernel32.GetVolumeInformationW(
                root, name, 261, None, None, None, None, 0
            )
            vol = (name.value or "").upper()
            if vol in DRIVE_NAMES:
                found.append((root, vol))
        bitmask >>= 1
    return found


BUSY_HINTS = ("拒绝访问", "access is denied", "permissionerror", "denied", "被占用")


def _looks_busy(exc):
    """区分「口被别的程序占着」和「口根本不存在/驱动异常」。
    Windows 上是 PermissionError(13, '拒绝访问。')，pyserial 也可能包成 SerialException。"""
    if isinstance(exc, PermissionError):
        return True
    text = str(exc).lower()
    return any(k in text for k in BUSY_HINTS)


def _send_boot():
    """返回 True=BOOT 已发出（或板子已复位）/ False=没找到应用口 / None=口被别的程序占着。
    None 是单独一个返回值，因为「口被占用」等多久都不会自己好，
    调用方必须立刻中止，别白等 24 秒去找一个永远不会出现的盘。"""
    try:
        import serial
        from serial.tools import list_ports
    except ImportError:
        print("enter_maintenance: 无 pyserial，跳过串口 BOOT")
        return False

    ports = []
    for p in list_ports.comports():
        # 打印所有口的 VID，方便排查"BOOT 发到了哪个口"
        print("enter_maintenance: 串口 %s VID=0x%04X %s" % (p.device, p.vid or 0, p.description))
        if p.vid in BOOT_VIDS:
            ports.append(p.device)
    if not ports:
        print("enter_maintenance: 没找到 PICO 应用口(VID 1F00:2012) —— 板上程序没在跑。")
        print("enter_maintenance: （若设备管理器里有 1F00 的口但这里没列，说明它被别的程序占着）")
        return False

    ok = False
    busy = []
    for dev in ports:
        try:
            ser = serial.Serial(dev, 115200, timeout=0.3)
        except Exception as exc:
            if _looks_busy(exc):
                busy.append(dev)
                print("enter_maintenance: %s 被别的程序占用（%s）" % (dev, exc))
            else:
                print("enter_maintenance: 打不开 %s（%s）" % (dev, exc))
            continue
        try:
            # 应用主循环一轮约 2.1s（扫描 + sleep 2000ms），只发一次很容易整段
            # 落在 sleep 窗口里：端口随后被关闭，BOOT 就丢了。
            # 所以连续发 3 次、端口保持约 2.6s，必然至少被 poll 到一次。
            time.sleep(0.2)
            for _ in range(3):
                ser.write(b"BOOT\r\n")
                ser.flush()
                time.sleep(0.8)
            print("enter_maintenance: 已向 %s 发送 BOOT x3" % dev)
            ok = True
        except Exception:
            # 板子收到 BOOT 已复位 → COM 口消失。这正是我们想要的结果，不算失败。
            print("enter_maintenance: %s 已断开（板子应已复位进 bootloader）" % dev)
            ok = True
        finally:
            try:
                ser.close()
            except Exception:
                pass

    # 所有候选口都被占用：等下去也发不出 BOOT，交回 None 让调用方立刻中止。
    if not ok and busy and len(busy) == len(ports):
        return None
    return ok


def _wait_drive(seconds):
    deadline = time.time() + seconds
    while time.time() < deadline:
        drives = _volume_drives()
        if drives:
            return drives[0]
        time.sleep(0.4)
    return None


def before_upload(source, target, env):
    existing = _volume_drives()
    if existing:
        root, vol = existing[0]
        print("enter_maintenance: 已有 %s 盘 %s" % (vol, root))
        env.Replace(UPLOAD_PORT=root)
        return

    print("enter_maintenance: 尝试串口 BOOT（仅当板上程序在跑、1F00 应用口在时有效）")
    booted = _send_boot()
    if booted is None:
        # 口被 SSCOM / PIO monitor / 串口助手占着。这种情况等下去毫无意义：
        # BOOT 一个字节也发不出去，MAINTENANCE 盘永远不会出现，
        # 最后只会变成 PIO 报 "Please specify upload_port" 这种看不出原因的错。
        # 所以这里直接中止，并把原因摆在最显眼的位置。
        sys.stderr.write(
            "\n"
            "=========================================================\n"
            "enter_maintenance: >>> 烧录中止：PICO 的 COM 口被别的程序占用。\n"
            "enter_maintenance: >>> 关掉 SSCOM / PIO monitor / 串口助手 等占用该口的程序，再重试。\n"
            "enter_maintenance: >>> （串口同一时刻只能被一个程序打开；要下载就别开着监视器）\n"
            "enter_maintenance: >>> 实在不想关：拔 USB → 按住板上按键 → 插回 USB →\n"
            "enter_maintenance: >>> 出现 MAINTENANCE 盘后再松手，然后重复本命令（有盘就不用串口）。\n"
            "=========================================================\n"
        )
        try:
            env.Exit(1)
        except Exception:
            pass
        raise SystemExit(1)

    if not booted:
        # 应用口不在 = 程序没在跑，程序里的按键检测也用不了。
        # 注意 hold_in_bl 标志存在 RAM（0x20020000），完全断电即清除，
        # 所以「拔 USB 等 5 秒再插」往往就能让板子回到应用程序、应用口回来。
        print("enter_maintenance: >>> 板上程序没跑，串口 BOOT 用不了。按顺序试：")
        print("enter_maintenance: >>> ① 拔掉 USB，等 5 秒再插回（RAM 掉电会清 hold_in_bl，程序通常自己回来）")
        print("enter_maintenance: >>> ② 仍不行：拔 USB → 按住板上按键不放 → 插回 USB → 等 MAINTENANCE 盘出现 → 松手")
        print("enter_maintenance: >>> （注意是「按住按键再插 USB」，不是「插着 USB 按按键」）")
    found = _wait_drive(12)
    if not found:
        print("enter_maintenance: 仍未出盘 —— 请确认：拔 USB、按住按键、再插 USB，盘出现后才松手。")
        found = _wait_drive(12)

    if found:
        root, vol = found
        print("enter_maintenance: 找到 %s 盘 %s" % (vol, root))
        env.Replace(UPLOAD_PORT=root)
        return

    sys.stderr.write(
        "enter_maintenance: 仍没有 MAINTENANCE 盘。\n"
        "手动进下载模式（最可靠）：按住板上按键不放 → 插上 USB → 出现 MAINTENANCE 盘 → 松开。\n"
        "然后直接把 .pio/build/max32625pico/firmware.bin 拖进该盘，或再跑 pio run -t upload。\n"
        "若串口被占用：关掉 SSCOM / 监视器再试。\n"
    )


env.AddPreAction("upload", before_upload)
