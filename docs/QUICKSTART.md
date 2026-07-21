# PicoOS 快速入门指南 / Quick Start Guide

**版本/Version: v0.1**

---

## 1. 硬件需求 / Hardware Requirements

- Raspberry Pi Pico 2W 开发板
- USB 数据线（Type-C，支持数据传输）
- PC（Linux / macOS / Windows）

---

## 2. 软件需求 / Software Requirements

```bash
# 安装交叉编译器和构建工具
sudo apt install gcc-arm-none-eabi cmake make

# 安装串口终端工具
sudo apt install picocom screen
```

---

## 3. 获取源码 / Get Source Code

```bash
cd /home/helloworld/下载/Pico2W

# Pico SDK（如未安装）
git clone https://github.com/raspberrypi/pico-sdk.git -b 2.3.0
cd pico-sdk && git submodule update --init lib/tinyusb
git clone --depth 1 https://github.com/lwip-tcpip/lwip.git lib/lwip

# LiteOS-M 内核
cd /home/helloworld/下载/Pico2W/PicoOS/RP2350/kernel
git clone https://gitee.com/openharmony/kernel_liteos_m.git liteos_m -b OpenHarmony-v6.1-Release
```

---

## 4. 构建固件 / Build Firmware

```bash
cd /home/helloworld/下载/Pico2W/PicoOS/RP2350/pico_build

# 配置 + 编译
cmake -DPICO_SDK_PATH=/home/helloworld/下载/Pico2W/pico-sdk \
      -DPICO_BOARD=pico2_w \
      -DCMAKE_BUILD_TYPE=Release \
      -G "Unix Makefiles" .
make -j4

# 编译成功输出
#   text     data     bss     dec     hex filename
# 277760        0    4732  282492   44f7c picoos_pico.elf
```

---

## 5. 烧录固件 / Flash Firmware

### 方法 1：命令行复制（推荐）

```bash
# 1. 按住 BOOTSEL 按钮，插入 USB
# 2. 出现 RPI-RP2350 磁盘后：
cp picoos_pico.uf2 /run/media/$USER/RP2350/

# 3. 烧录完成后板子自动重启
```

### 方法 2：使用预编译固件

```bash
# 项目根目录有已验证的固件
cp /home/helloworld/下载/Pico2W/PicoOS/RP2350/picoos_v01.uf2 /run/media/$USER/RP2350/
```

---

## 6. 连接串口 / Connect Serial

固件启动后，Pico 2W 会通过 USB CDC 枚举为串口设备：

```bash
# 1. 确认设备
ls /dev/ttyACM0

# 2. 设置权限（首次）
sudo chmod 666 /dev/ttyACM0

# 3. 连接
screen /dev/ttyACM0 115200
# 或
picocom -b 115200 /dev/ttyACM0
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

### Python 脚本读取

```python
import serial
s = serial.Serial('/dev/ttyACM0', 115200, timeout=1)
while True:
    line = s.readline().decode('utf-8', errors='replace')
    if line:
        print(line, end='')
```

---

## 7. Shell 命令 / Shell Commands

> **注意**：v0.1 版本尚未实现 Shell 命令系统。当前固件只输出 TICK 信息。
> Shell 命令将在 v0.2 版本中添加。

计划中的命令：

| 命令 | 说明 | 状态 |
|------|------|------|
| `help` | 显示帮助信息 | 待实现 |
| `task` | 显示任务列表 | 待实现 |
| `mem` | 显示内存使用 | 待实现 |
| `version` | 显示版本信息 | 待实现 |
| `led` | 控制 LED | 待实现 |
| `reboot` | 重启系统 | 待实现 |

---

## 8. 常见问题 / Troubleshooting

### Q: USB 设备未识别

- 确认固件已正确烧录（按 BOOTSEL + 插 USB → 复制 UF2）
- 检查 USB 线是否支持数据传输
- Linux: `lsusb | grep 2e8a` 确认设备存在
- Linux: `sudo chmod 666 /dev/ttyACM0` 设置权限

### Q: 串口无输出

- 确认波特率 115200
- 等待 3-5 秒（CYW43 初始化需要时间）
- 确认选择了 `/dev/ttyACM0` 而非其他设备

### Q: 构建失败

- 确认 `arm-none-eabi-gcc` 支持 Cortex-M33
- 确认 Pico SDK 和 lwip 子模块已下载
- 检查 `cmake` 输出中的警告信息

### Q: 板子 LED 闪烁但无 USB

- 确认 CMakeLists.txt 有 `pico_enable_stdio_usb(target 1)`
- 确认链接了 `pico_cyw43_arch_threadsafe_background`

---

## 9. 下一步 / Next Steps

- [阅读系统架构文档](ARCHITECTURE.md)
- [查看详细构建指南](BUILD.md)
- [了解硬件参考](HARDWARE.md)
