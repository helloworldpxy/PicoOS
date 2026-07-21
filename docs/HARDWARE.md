# PicoOS 硬件参考 / Hardware Reference

**版本/Version: v0.1**

---

## 1. RP2350 芯片概述 / RP2350 Chip Overview

RP2350 是 Raspberry Pi 设计的双核微控制器，是 RP2040 的升级版。

### 核心规格 / Core Specifications

| 特性 | RP2040 | RP2350 |
|------|--------|--------|
| CPU | 2x Cortex-M0+ | 2x Cortex-M33 或 2x Hazard3 RISC-V |
| 频率 | 133MHz | 150MHz |
| FPU | 无 | 单精度 + 双精度 |
| TrustZone | 无 | 有（ARMv8-M） |
| SRAM | 264KB | 520KB |
| Flash | 外部 QSPI | 外部 QSPI（最大 16MB） |
| GPIO | 30 | 30 |
| 核间通信 | SIO FIFO (8 深度) | SIO FIFO (4 深度) + Doorbell |

---

## 2. 引脚定义 / Pin Definitions

### Pico 2W 引脚映射 / Pico 2W Pin Mapping

| GPIO | 功能 | 说明 |
|------|------|------|
| 0 | UART0 TX | 调试串口发送 |
| 1 | UART0 RX | 调试串口接收 |
| 2-22 | 通用 GPIO | 可编程 I/O |
| 23 | WL_REG_ON | WiFi 芯片使能 |
| 24 | WL_HOST_WAKE | WiFi 中断唤醒 |
| 25 | WL_LED | 板载 LED（在 CYW43 上） |
| 26-28 | ADC | 模拟输入 |
| 29 | VBUS_SENSE | USB 电压检测 |

### SPI 引脚（CYW43 通信）

| GPIO | 功能 | 说明 |
|------|------|------|
| 5 | WL_CS | SPI 片选 |
| 6 | WL_SCK | SPI 时钟（PIO 模拟） |
| 7 | WL_D0 | SPI MOSI/MISO（PIO 模拟） |

---

## 3. 外设寄存器地址 / Peripheral Register Addresses

### SIO (Single-cycle I/O)

| 地址 | 寄存器 | 说明 |
|------|--------|------|
| 0xD0000000 | CPUID | 核心 ID |
| 0xD0000050 | FIFO_ST | FIFO 状态 |
| 0xD0000054 | FIFO_WR | FIFO 写入 |
| 0xD0000058 | FIFO_RD | FIFO 读取 |
| 0xD0000024 | GPIO_OE | GPIO 输出使能 |
| 0xD0000030 | GPIO_OUT | GPIO 输出值 |
| 0xD0000038 | GPIO_OUT_CLR | GPIO 输出清零 |
| 0xD000003C | GPIO_IN | GPIO 输入值 |

### UART0 (PL011)

| 地址 | 寄存器 | 说明 |
|------|--------|------|
| 0x40070000+0x00 | DR | 数据寄存器 |
| 0x40070000+0x18 | FR | 标志寄存器 |
| 0x40070000+0x24 | IBRD | 整数波特率 |
| 0x40070000+0x28 | FBRD | 小数波特率 |
| 0x40070000+0x2C | LCR_H | 线控制 |
| 0x40070000+0x30 | CR | 控制寄存器 |

### 时钟系统

| 地址 | 寄存器 | 说明 |
|------|--------|------|
| 0x40008000+0x00 | CLK_SYS_CTRL | 系统时钟控制 |
| 0x40008000+0x04 | CLK_SYS_SELECTED | 系统时钟源选择 |
| 0x40008000+0x08 | CLK_REF_CTRL | 参考时钟控制 |
| 0x40008000+0x48 | CLK_PERI_CTRL | 外设时钟控制 |

---

## 4. 时钟树 / Clock Tree

```
XOSC (12MHz)
    │
    ├──► PLL_SYS ──► CLK_SYS (150MHz)    [CPU、SRAM、DMA]
    │    (×125 / ÷12)
    │
    ├──► CLK_REF (12MHz)                  [看门狗、Timer]
    │
    └──► CLK_PERI (12MHz)                 [UART、SPI、I2C]
```

### PLL 配置

```
PLL_SYS 目标：150MHz
f_out = f_ref × FBDIV / (REFDIV × PD1 × PD2)
      = 12MHz × 125 / (1 × 6 × 2)
      = 150MHz
```

---

## 5. SIO FIFO 核间通信 / SIO FIFO Inter-core Communication

### FIFO 结构

```
Core 0 ──写入──► FIFO (4 深度) ──读取──► Core 1
Core 1 ──写入──► FIFO (4 深度) ──读取──► Core 0
```

### FIFO 操作

```c
// 检查是否可以写入 / Check if can write
if (SIO_FIFO_ST & SIO_FIFO_ST_RDY) { /* 可写 / can write */ }

// 检查是否有数据 / Check if data available
if (SIO_FIFO_ST & SIO_FIFO_ST_VLD) { /* 有数据 / has data */ }

// 写入数据 / Write data
*(uint32_t *)SIO_FIFO_WR = data;

// 读取数据 / Read data
uint32_t data = *(uint32_t *)SIO_FIFO_RD;
```

### Doorbell 机制

Doorbell 用于触发对方核心的中断：

```c
// Core 0 设置 doorbell，触发 Core 1 中断
*(uint32_t *)SIO_DOORBELL_OUT_SET = (1 << 0);

// Core 1 清除 doorbell
*(uint32_t *)SIO_DOORBELL_IN_CLR = (1 << 0);
```

---

## 6. CYW43439 WiFi 芯片 / CYW43439 WiFi Chip

### 基本信息

| 特性 | 详情 |
|------|------|
| WiFi | 802.11 b/g/n 2.4GHz |
| 蓝牙 | Bluetooth 5.2 + BLE |
| 接口 | SPI（通过 PIO 模拟） |
| 固件 | WiFi: ~300KB, BT: ~60KB |
| 电源 | 3.3V，由 RP2350 供电 |

### 关键引脚

| GPIO | 信号 | 方向 | 说明 |
|------|------|------|------|
| 23 | WL_REG_ON | 输出 | WiFi 芯片使能 |
| 24 | WL_HOST_WAKE | 输入 | WiFi 中断 RP2350 |
| 25 | WL_LED | 输出 | 板载 LED |

### 固件加载

CYW43439 需要从 RP2350 加载 WiFi 和蓝牙固件：

```c
// 1. 使能 WiFi 芯片
gpio_set_high(CYW43_PIN_WL_REG_ON);
delay_ms(50);

// 2. 初始化 SPI 通信
cyw43_bus_init();

// 3. 加载固件
cyw43_download_firmware();

// 4. 初始化 WiFi
cyw43_wifi_init();
```

---

## 7. 电源管理 / Power Management

### 电源模式

| 模式 | 功耗 | 说明 |
|------|------|------|
| 全速运行 | ~50mA | 150MHz 全速 |
| 低速运行 | ~5mA | 降低到 12MHz |
| 睡眠 (WFI) | ~1mA | 等待中断 |
| 深度睡眠 | ~20uA | RAM 保持 |
| WiFi 休眠 | ~3mA | CYW43 低功耗 |

### USB 供电

- USB 5V → 板载 3.3V LDO → RP2350 + CYW43
- VBUS_SENSE (GPIO 29) 可检测 USB 是否连接
- **USB 数据通过 CYW43 芯片**：RP2350 没有直接的 USB 接口，USB 功能由 CYW43 芯片提供

---

## 8. 调试接口 / Debug Interface

### SWD (Serial Wire Debug)

Pico 2W 提供 SWD 调试接口：

| 引脚 | 功能 |
|------|------|
| SWDIO | 数据线 |
| SWCLK | 时钟线 |
| GND | 地线 |

### 调试工具

- Raspberry Pi Debug Probe
- 另一个 Pico 作为调试器
- J-Link（需要适配器）

### 调试连接

```bash
# GDB 连接
arm-none-eabi-gdb build/picosis.elf
(gdb) target remote :3333
(gdb) load
(gdb) break main
(gdb) continue
```
