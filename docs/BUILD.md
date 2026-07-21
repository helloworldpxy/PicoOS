# PicoOS 构建指南 / Build Guide

**版本/Version: v0.1**

---

## 1. 构建系统概述 / Build System Overview

PicoOS v0.1 使用 **Pico SDK CMake** 构建系统，通过 `arm-none-eabi-gcc` 交叉编译。

构建流程：

```
源码 (.c/.S)
    │
    ▼ CMake + arm-none-eabi-gcc
可执行文件 (.elf)
    │
    ▼ picotool uf2 convert
UF2 烧录文件 (.uf2)
```

---

## 2. 工具链要求 / Toolchain Requirements

| 工具 | 版本要求 | 说明 |
|------|----------|------|
| arm-none-eabi-gcc | >= 12.0 | ARM Cortex-M33 交叉编译器 |
| CMake | >= 3.13 | 构建系统 |
| Pico SDK | v2.3.0 | 硬件抽象层 |
| picotool | >= 2.0 | UF2 转换工具 |
| make | >= 3.81 | 构建后端 |

### 安装工具链

```bash
# Ubuntu/Debian
sudo apt install gcc-arm-none-eabi cmake make

# 验证
arm-none-eabi-gcc --version  # 需要 Cortex-M33 支持
cmake --version
```

---

## 3. 环境设置 / Environment Setup

### 3.1 Pico SDK

```bash
cd /home/helloworld/下载/Pico2W

# 克隆 Pico SDK
git clone https://github.com/raspberrypi/pico-sdk.git -b 2.3.0

# 初始化子模块
cd pico-sdk
git submodule update --init lib/tinyusb

# 下载 lwip（CYW43 驱动编译需要）
git clone --depth 1 https://github.com/lwip-tcpip/lwip.git lib/lwip
```

### 3.2 LiteOS-M 内核

```bash
cd /home/helloworld/下载/Pico2W/PicoOS/RP2350/kernel
git clone https://gitee.com/openharmony/kernel_liteos_m.git liteos_m -b OpenHarmony-v6.1-Release
```

---

## 4. 构建命令 / Build Commands

```bash
cd /home/helloworld/下载/Pico2W/PicoOS/RP2350/pico_build

# 配置 CMake
cmake -DPICO_SDK_PATH=/home/helloworld/下载/Pico2W/pico-sdk \
      -DPICO_BOARD=pico2_w \
      -DCMAKE_BUILD_TYPE=Release \
      -G "Unix Makefiles" .

# 编译
make -j4

# 生成 UF2（如果 pico_add_extra_outputs 未自动完成）
picotool uf2 convert picoos_pico.elf picoos_v01.uf2

# 清理重建
rm -rf CMakeCache.txt CMakeFiles && cmake ... && make -j4
```

---

## 5. CMakeLists.txt 配置 / CMake Configuration

PicoOS v0.1 的核心 CMakeLists.txt：

```cmake
cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)
project(picoos_pico C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
pico_sdk_init()
add_executable(picoos_pico picoos_main.c)

# 关键配置
target_compile_definitions(picoos_pico PRIVATE CYW43_LWIP=0)
pico_enable_stdio_usb(picoos_pico 1)       # 必须！Pico 2W 默认禁用 USB CDC
pico_enable_stdio_uart(picoos_pico 1)

target_link_libraries(picoos_pico
    pico_stdlib
    pico_cyw43_arch_threadsafe_background  # USB 事件异步处理
    cyw43_driver_picow                      # CYW43 总线驱动
)
pico_add_extra_outputs(picoos_pico)
```

### 关键配置说明

| 配置 | 说明 |
|------|------|
| `pico_enable_stdio_usb(... 1)` | **必须显式启用** — Pico 2W 默认禁用 USB CDC |
| `CYW43_LWIP=0` | 禁用 lwip 网络功能，减小固件体积 |
| `pico_cyw43_arch_threadsafe_background` | 中断驱动的 CYW43 事件处理 |
| `cyw43_driver_picow` | CYW43 PIO SPI 总线驱动 |

---

## 6. 构建输出 / Build Output

| 文件 | 大小 | 说明 |
|------|------|------|
| `picoos_pico.elf` | ~277KB | ELF 可执行文件（含调试信息） |
| `picoos_pico.uf2` | ~277KB | UF2 烧录文件 |
| `picoos_pico.bin` | ~277KB | 二进制文件 |
| `picoos_pico.map` | - | 内存映射文件 |

**注意**：固件约 277KB，其中 ~200KB 是 CYW43 WiFi 固件 blob。

---

## 7. 编译选项 / Compiler Options

```cmake
# CPU 配置（CMake 自动设置）
# -mcpu=cortex-m33 -mthumb -march=armv8-m.main

# 优化级别
set(CMAKE_C_FLAGS_RELEASE "-g -O3 -DNDEBUG")  # 默认 Release
set(CMAKE_C_FLAGS_MINSIZEREL "-g -Os -DNDEBUG")  # 最小体积
```

---

## 8. 故障排除 / Troubleshooting

### `lwip/netif.h: No such file or directory`

```bash
# 下载 lwip 子模块
cd /home/helloworld/下载/Pico2W/pico-sdk
git clone --depth 1 https://github.com/lwip-tcpip/lwip.git lib/lwip
```

### `arch/sys_arch.h: No such file or directory`

不要使用 `pico_cyw43_arch_lwip_poll`（需要完整 lwIP 系统适配层）。改用 `pico_cyw43_arch_threadsafe_background` + `CYW43_LWIP=0`。

### UF2 被 bootloader 接受但固件不运行

使用 `picotool uf2 convert` 而不是 CMake 自动生成的 UF2。CMake 版本可能有 `--abs-block` bug。

### USB 设备不出现

确认 CMakeLists.txt 中有 `pico_enable_stdio_usb(target 1)`。
