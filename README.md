# PicoOS

**RP2350 LiteOS-M 嵌入式操作系统 / RP2350 LiteOS-M Embedded OS**

[![Version](https://img.shields.io/badge/version-v0.1-blue.svg)](VERSION)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-RP2350-orange.svg)](https://www.raspberrypi.com/products/rp2350/)
[![Kernel](https://img.shields.io/badge/kernel-LiteOS--M%20v6.1-red.svg)](https://gitee.com/openharmony/kernel_liteos_m)
[![Pico](https://img.shields.io/badge/board-Pico%202W-blue.svg)](https://www.raspberrypi.com/products/pico-2-w/)

---

## 项目简介 / Project Overview

PicoOS 是基于 OpenHarmony LiteOS-M 内核，专为 Raspberry Pi Pico 2W（RP2350 芯片）打造的轻量级嵌入式操作系统。

PicoOS is a lightweight embedded OS built on OpenHarmony LiteOS-M kernel, designed specifically for Raspberry Pi Pico 2W (RP2350 chip).

### 开发状态 / Development Status

| 阶段 | 状态 | 说明 |
|------|------|------|
| Phase 1: 单核启动 | **已验证** | UART0 + USB CDC + CYW43 LED 闪烁 |
| Phase 2: 双核 AMP | 待开发 | Core 0: LiteOS-M, Core 1: 裸机 |
| Phase 3: USB Shell | 待开发 | 基于 USB CDC 的命令行交互 |
| Phase 4: WiFi | 待开发 | CYW43439 WiFi 驱动移植 |
| Phase 5: 网络应用 | 待开发 | lwIP + 网络协议栈 |

### 核心特性 / Key Features

- **ARM Cortex-M33 双核**：RP2350 双核 AMP 架构，150MHz
- **USB CDC 串口**：通过 CYW43 芯片的 USB 虚拟串口通信
- **CYW43 WiFi/LED**：板载 LED 控制 + WiFi 驱动接口
- **UF2 烧录**：标准 UF2 格式，BOOTSEL 拖拽烧录
- **LiteOS-M 内核**：OpenHarmony 内核 v6.1-Release，支持任务调度、IPC、定时器
- **UART 调试**：GPIO0(TX)/GPIO1(RX) 115200 波特率

---

## 硬件平台 / Hardware Platform

| 项目 | 详情 |
|------|------|
| 开发板 | Raspberry Pi Pico 2W |
| 芯片 | RP2350 (RP2350A) |
| CPU | 2x Cortex-M33 @ 150MHz (ARM) / 2x Hazard3 (RISC-V) |
| Flash | 4MB QSPI XIP |
| SRAM | 520KB（双核共享） |
| 无线 | CYW43439 (WiFi + Bluetooth) |
| USB | 经过 CYW43 芯片（非 RP2350 直连） |
| 板载 LED | CYW43 GPIO0（非 GPIO25） |

### 引脚分配 / Pin Assignment

| 功能 | GPIO | 说明 |
|------|------|------|
| UART0 TX | GPIO0 | 默认调试串口发送 |
| UART0 RX | GPIO1 | 默认调试串口接收 |
| CYW43 WL_REG_ON | GPIO23 | WiFi 芯片使能 |
| CYW43 WL_HOST_WAKE | GPIO24 | WiFi 中断唤醒 |
| CYW43 LED | GPIO25 (CYW43) | 板载 LED |
| 自定义 GPIO | GPIO2-22, 26-29 | 可用于外设扩展 |

---

## 快速开始 / Quick Start

### 1. 环境准备 / Prerequisites

```bash
# 安装 ARM 交叉编译器 (需要 Cortex-M33 支持)
sudo apt install gcc-arm-none-eabi

# 安装 CMake
sudo apt install cmake

# 下载 Pico SDK (需要 lwip 子模块)
cd /home/helloworld/下载/Pico2W
git clone https://github.com/raspberrypi/pico-sdk.git -b 2.3.0
cd pico-sdk
git submodule update --init lib/tinyusb
git clone --depth 1 https://github.com/lwip-tcpip/lwip.git lib/lwip

# 下载 LiteOS-M 内核
cd /home/helloworld/下载/Pico2W/PicoOS/RP2350/kernel
git clone https://gitee.com/openharmony/kernel_liteos_m.git liteos_m -b OpenHarmony-v6.1-Release
```

### 2. 构建固件 / Build Firmware

```bash
cd PicoOS/RP2350/pico_build

# 配置
cmake -DPICO_SDK_PATH=/home/helloworld/下载/Pico2W/pico-sdk \
      -DPICO_BOARD=pico2_w \
      -DCMAKE_BUILD_TYPE=Release \
      -G "Unix Makefiles" .

# 编译
make -j4

# 生成 UF2
picotool uf2 convert picoos_pico.elf picoos_v01.uf2
```

### 3. 烧录固件 / Flash Firmware

```bash
# 方法 1：命令行烧录
cp picoos_v01.uf2 /run/media/$USER/RP2350/

# 方法 2：BOOTSEL 拖拽烧录
# 按住 BOOTSEL 按钮插入 USB → 出现 RPI-RP2350 磁盘 → 复制 UF2 文件

# 方法 3：直接复制到项目根目录
cp picoos_v01.uf2 ../../picoos_v01.uf2
```

### 4. 连接串口 / Connect Serial

```bash
# 设置串口权限（首次需要）
sudo chmod 666 /dev/ttyACM0

# Linux 终端连接
screen /dev/ttyACM0 115200

# 或使用 picocom
picocom -b 115200 /dev/ttyACM0

# Python 脚本连接
python3 -c "
import serial
s = serial.Serial('/dev/ttyACM0', 115200, timeout=1)
while True:
    line = s.readline().decode('utf-8', errors='replace')
    if line: print(line, end='')
"
```

---

## 构建输出 / Build Outputs

| 文件 | 说明 |
|------|------|
| `picoos_pico.elf` | ELF 可执行文件（调试用）|
| `picoos_pico.uf2` | UF2 固件（BOOTSEL 烧录用）|
| `picoos_pico.bin` | 二进制固件 |
| `picoos_pico.map` | 内存映射文件 |
| `picoos_pico.dis` | 反汇编文件 |

---

## 连接调试 / Connect & Debug

烧录固件后，按以下步骤连接串口查看输出：

### 第一步：确认设备

```bash
# 等待 USB 枚举（固件启动后 3-5 秒）
ls /dev/ttyACM0

# 确认 USB 设备
lsusb | grep 2e8a
# 应显示: 2e8a:0009 Raspberry Pi Pico

# 检查板子是否在运行（LED 每秒闪烁一次）
```

### 第二步：设置权限（首次需要）

```bash
sudo chmod 666 /dev/ttyACM0
```

### 第三步：连接串口（四种方式任选）

```bash
# 方式 1：screen（最简单）
screen /dev/ttyACM0 115200
# 退出：Ctrl+A 然后按 K

# 方式 2：picocom
picocom -b 115200 /dev/ttyACM0
# 退出：Ctrl+A 然后 Ctrl+X

# 方式 3：minicom
minicom -b 115200 -o -D /dev/ttyACM0

# 方式 4：Python 脚本
python3 -c "
import serial
s = serial.Serial('/dev/ttyACM0', 115200, timeout=1)
while True:
    line = s.readline().decode('utf-8', errors='replace')
    if line: print(line, end='')
"
```

### 预期输出

```
=== PicoOS v0.1 ===
RP2350 @ 150MHz
CYW43 + USB CDC + threadsafe
[0] TICK
[1] TICK
[2] TICK
...
```

### 调试注意事项

- **USB 枚举慢**：CYW43 初始化需要 3-5 秒，插上 USB 后等几秒再连接
- **波特率**：固定 115200
- **v0.1 固件**：只有 TICK 输出，不支持输入命令（Shell 待 v0.2 实现）
- **LED 指示**：CYW43 板载 LED 每秒闪烁 = 固件正常运行
- **设备消失**：如果 USB 设备消失，重新插拔 USB 即可恢复

---

## Pico 2W 关键技术要点 / Key Technical Notes

### USB 架构

Pico 2W 的 USB **不直接连接 RP2350**，而是经过 CYW43 芯片。这意味着：

1. 必须初始化 CYW43 才能使用 USB
2. 必须链接 `pico_cyw43_arch_threadsafe_background` 提供异步上下文
3. 必须在 CMakeLists.txt 中显式启用 `pico_enable_stdio_usb()`
4. USB 固件 blob 约 200KB，包含在最终固件中

```cmake
# Pico 2W CMakeLists.txt 最小配置
pico_enable_stdio_usb(target 1)
pico_enable_stdio_uart(target 1)
target_compile_definitions(target PRIVATE CYW43_LWIP=0)
target_link_libraries(target
    pico_stdlib
    pico_cyw43_arch_threadsafe_background
    cyw43_driver_picow
)
```

### 启动流程

```
BootROM → boot_stage2 (QSPI XIP) → crt0.S → runtime_init → cyw43_arch_init → stdio_init_all → main()
```

### LED 控制

板载 LED 在 CYW43 芯片上（不是 GPIO25）：

```c
#include "pico/cyw43_arch.h"
cyw43_arch_init();
cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);  // 点亮
cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);  // 熄灭
```

---

## 目录结构 / Directory Structure

```
PicoOS/RP2350/
├── README.md                 # 项目说明（本文件）
├── LICENSE                   # MIT 许可证
├── VERSION                   # 版本号
├── Makefile                  # 顶层构建文件
├── picoos_v01.uf2           # 已验证的固件（可直接烧录）
├── pico_build/              # Pico SDK CMake 构建目录
│   ├── CMakeLists.txt       # CMake 构建配置
│   ├── picoos_main.c        # 固件源码
│   └── picoos_pico.uf2      # 构建输出 UF2
├── kernel/                   # 内核适配层
│   ├── adapter/              # 平台适配代码
│   │   ├── stubs.c           # LiteOS-M 内核桩函数
│   │   ├── sys_arch.c        # lwIP ↔ LiteOS-M 适配
│   │   └── cmsis.h           # CMSIS 头文件桩
│   └── liteos_m/             # LiteOS-M 内核源码引用
├── target/rp2350/            # 板级支持包（BSP）
│   ├── rp2350.h              # RP2350 寄存器定义
│   ├── rp2350_startup.s      # 启动汇编
│   ├── rp2350.ld             # 链接脚本
│   ├── rp2350_clock.c        # 时钟初始化
│   ├── rp2350_uart.c         # UART0 驱动
│   ├── rp2350_gpio.c         # GPIO 驱动
│   ├── rp2350_sio.c          # SIO FIFO 核间通信
│   └── rp2350_usb.c          # USB CDC 驱动
├── app/                      # 用户应用
│   ├── app_main.c            # 应用入口
│   ├── task_led.c            # LED 控制任务
│   ├── task_sensor.c         # 传感器任务
│   └── task_network.c        # 网络任务
├── docs/                     # 项目文档
│   ├── QUICKSTART.md         # 快速入门
│   ├── ARCHITECTURE.md       # 系统架构
│   ├── BUILD.md              # 构建指南
│   ├── HARDWARE.md           # 硬件参考
│   └── CHANGELOG.md          # 版本日志
└── qemu_test/                # QEMU 测试环境
    ├── main.c                # QEMU 测试固件
    ├── startup.S             # Cortex-M33 启动代码
    ├── link.ld               # QEMU 链接脚本
    └── Makefile              # QEMU 构建文件
```

---

## 开发调试 / Development & Debugging

### QEMU 测试

在烧录到真机之前，可以用 QEMU 验证固件逻辑：

```bash
cd qemu_test
make run  # 在 mps2-an505 (Cortex-M33) 上运行
```

### 串口调试

固件启动后，USB CDC 串口会自动出现在 `/dev/ttyACM0`。启动信息包括：

```
=== PicoOS v0.1 ===
RP2350 @ 150MHz
CYW43 + USB CDC + threadsafe
[0] TICK
[1] TICK
...
```

### 常见问题 / FAQ

**Q: 板子烧录后不出现 USB 设备？**
A: 确保 CMakeLists.txt 中有 `pico_enable_stdio_usb(target 1)`。Pico 2W 默认禁用 USB CDC。

**Q: LED 不亮？**
A: Pico 2W 的 LED 在 CYW43 芯片上，必须使用 `cyw43_arch_gpio_put()` 而不是 `gpio_put(25, 1)`。

**Q: 构建报错 `lwip/netif.h: No such file`？**
A: 需要下载 lwip 子模块：`git clone --depth 1 https://github.com/lwip-tcpip/lwip.git lib/lwip`

**Q: UF2 被 bootloader 接受但固件不运行？**
A: 检查是否使用了 `picotool uf2 convert` 而不是 CMake 自动生成的 UF2（CMake 版本有 `--abs-block` bug）。

**Q: 板子发出固定频率的嗡嗡声？**
A: 这是 CYW43 芯片内部开关稳压器的**线圈啸叫（coil whine）**，属于正常现象，不影响功能和寿命。CYW43439 内部的 DC-DC 开关稳压器在工作时，电流通过电感线圈会产生微小机械振动，人耳可听见。所有 Pico W/2W 都可能存在这个问题，个体差异较大。将板子放在柔软表面（如鼠标垫）可减少振动传导。

---

## 技术文档 / Technical Documentation

详细的架构和构建文档请参阅 `docs/` 目录：

- [快速入门 / Quick Start](docs/QUICKSTART.md)
- [系统架构 / Architecture](docs/ARCHITECTURE.md)
- [构建指南 / Build Guide](docs/BUILD.md)
- [硬件参考 / Hardware Reference](docs/HARDWARE.md)
- [版本日志 / Changelog](docs/CHANGELOG.md)

---

## 许可证 / License

本项目采用 MIT 许可证，详见 [LICENSE](LICENSE) 文件。

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.

---

## 开发者 / Developer

- **helloworldpxy** - https://github.com/helloworldpxy

---

## 致谢 / Acknowledgments

- [OpenHarmony LiteOS-M](https://gitee.com/openharmony/kernel_liteos_m) - 内核源码
- [Raspberry Pi Pico SDK](https://github.com/raspberrypi/pico-sdk) v2.3.0 - 硬件抽象层
- [Raspberry Pi Pico 2 W](https://www.raspberrypi.com/products/pico-2-w/) - 硬件平台
- [CYW43 Driver](https://github.com/georgerobotics/cyw43-driver) - WiFi/蓝牙驱动
- [lwIP](https://github.com/lwip-tcpip/lwip) - 轻量级 TCP/IP 协议栈
