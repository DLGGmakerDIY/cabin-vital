# PlatformIO pre-script：按操作系统配置 SDL2 + LVGL 仿真编译选项
# Windows (MSYS2 mingw64) / macOS (Homebrew) / Linux
import os
import platform
import subprocess

Import("env")

# 跳过项目本地 lib/：ESP32 预编译库在 native 下会触发 BoardConfig
_project_lib = os.path.normpath(os.path.join(env["PROJECT_DIR"], "lib"))
_lib_dirs = [
    d
    for d in env.get("LIBSOURCE_DIRS", [])
    if os.path.normpath(str(d)) != _project_lib
]
env.Replace(LIBSOURCE_DIRS=_lib_dirs)
print("native_sdl: skip project lib ->", _project_lib)

system = platform.system()
machine = platform.machine().lower()


def _which(cmd):
    from shutil import which
    return which(cmd)


if system == "Windows":
    mingw_root = os.environ.get("MSYS2_MINGW64", r"D:\msys64\mingw64")
    mingw_bin = os.path.join(mingw_root, "bin")
    usr_bin = os.path.join(os.path.dirname(mingw_root), "usr", "bin")

    # 确保 SCons 子进程能找到 mingw 工具链与 SDL2.dll
    path_prefix = mingw_bin + os.pathsep + usr_bin + os.pathsep
    env.PrependENVPath("PATH", usr_bin)
    env.PrependENVPath("PATH", mingw_bin)
    os.environ["PATH"] = path_prefix + os.environ.get("PATH", "")
    env["ENV"]["PATH"] = path_prefix + env["ENV"].get("PATH", os.environ.get("PATH", ""))

    gcc = os.path.join(mingw_bin, "gcc.exe")
    gxx = os.path.join(mingw_bin, "g++.exe")
    if os.path.isfile(gxx) and os.path.isfile(gcc):
        # 使用正斜杠，避免 SCons/Windows 路径问题
        gcc = gcc.replace("\\", "/")
        gxx = gxx.replace("\\", "/")
        env.Replace(CC=gcc, CXX=gxx, LINK=gxx)
        print("native_sdl: CC =", gcc)
    else:
        print("native_sdl: WARNING mingw gcc/g++ not found under", mingw_bin)

    env.Append(
        CPPPATH=[
            os.path.join(mingw_root, "include"),
            os.path.join(mingw_root, "include", "SDL2"),
        ],
        LIBPATH=[os.path.join(mingw_root, "lib")],
        LIBS=["mingw32", "SDL2main", "SDL2"],
        CCFLAGS=["-DSDL_MAIN_HANDLED"],
        CXXFLAGS=["-DSDL_MAIN_HANDLED"],
    )
    print("native_sdl: Windows / MSYS2 mingw64 ->", mingw_root)

elif system == "Darwin":
    brew_prefix = os.environ.get("HOMEBREW_PREFIX")
    if not brew_prefix:
        try:
            brew_prefix = subprocess.check_output(
                ["brew", "--prefix"], text=True
            ).strip()
        except Exception:
            brew_prefix = (
                "/opt/homebrew"
                if machine in ("arm64", "aarch64")
                else "/usr/local"
            )

    sdl_include = os.path.join(brew_prefix, "include", "SDL2")
    sdl_lib = os.path.join(brew_prefix, "lib")

    arch_flags = []
    if machine in ("arm64", "aarch64"):
        arch_flags = ["-arch", "arm64"]
    elif machine in ("x86_64", "amd64"):
        arch_flags = ["-arch", "x86_64"]

    env.Append(
        CPPPATH=[
            os.path.join(brew_prefix, "include"),
            sdl_include,
        ],
        LIBPATH=[sdl_lib],
        LIBS=["SDL2"],
        CCFLAGS=arch_flags,
        CXXFLAGS=arch_flags,
        LINKFLAGS=arch_flags,
    )
    print("native_sdl: macOS / Homebrew ->", brew_prefix, "arch=", machine)

elif system == "Linux":
    # 若用发行版包：sudo apt install libsdl2-dev
    if _which("pkg-config"):
        try:
            cflags = subprocess.check_output(
                ["pkg-config", "--cflags", "sdl2"], text=True
            ).split()
            libs = subprocess.check_output(
                ["pkg-config", "--libs", "sdl2"], text=True
            ).split()
            env.Append(CCFLAGS=cflags, CXXFLAGS=cflags, LINKFLAGS=libs)
        except Exception:
            env.Append(LIBS=["SDL2"])
    else:
        env.Append(LIBS=["SDL2"])
    print("native_sdl: Linux / system SDL2")

else:
    print("native_sdl: unsupported OS:", system)
