# PicoOS 系统架构 / System Architecture

**版本/Version: v0.1**

---

## 1. 总体架构 / Overall Architecture

PicoOS 采用分层架构设计，从底层硬件到上层应用共分为 5 层：

```
┌─────────────────────────────────────────────────┐
│              用户应用层 / Application Layer       │
│    (LED 控制、传感器采集、WiFi 通信、Shell)        │
├─────────────────────────────────────────────────┤
│              中间件层 / Middleware Layer           │
│    ┌──────────┐ ┌──────────┐ ┌──────────────┐   │
│    │ USB CDC  │ │ lwIP     │ │ CYW43 WiFi   │   │
│    │ 虚拟串口  │ │ TCP/IP   │ │ 驱动         │   │
│    └──────────┘ └──────────┘ └──────────────┘   │
├─────────────────────────────────────────────────┤
│              LiteOS-M 内核 / Kernel Layer         │
│    调度器 | IPC | 内存管理 | 定时器 | 中断管理     │
├─────────────────────────────────────────────────┤
│              BSP/HAL 层 / Board Support Layer     │
│    时钟 | UART | GPIO | SIO | 启动代码            │
├─────────────────────────────────────────────────┤
│              硬件层 / Hardware Layer               │
│    RP2350 Cortex-M33 双核 + CYW43439 WiFi       │
└─────────────────────────────────────────────────┘
```

---

## 2. 硬件层 / Hardware Layer

### 2.1 RP2350 芯片特性

| 特性 | 详情 |
|------|------|
| CPU | 2x ARM Cortex-M33 @ 150MHz |
| ISA 可选 | ARM Cortex-M33 或 RISC-V Hazard3 |
| FPU | 单精度 + 双精度浮点 |
| SRAM | 520KB（两核完全共享） |
| Flash | 外部 QSPI（最大 16MB，XIP） |
| 核间通信 | SIO FIFO（32 位，4 深度）+ Doorbell |
| 时钟 | XOSC 12MHz → PLL → 150MHz |

### 2.2 CYW43439 无线芯片

| 特性 | 详情 |
|------|------|
| WiFi | 802.11 b/g/n 2.4GHz |
| 蓝牙 | Bluetooth 5.2 + BLE |
| 接口 | SPI（通过 PIO 模拟） |
| 固件 | 需加载 WiFi/BT 固件 |

---

## 3. BSP/HAL 层 / Board Support Layer

### 3.1 文件结构

```
target/rp2350/
├── rp2350.h                # 寄存器地址定义
├── rp2350_startup.s        # 启动汇编（向量表 + Reset_Handler）
├── rp2350.ld               # 链接脚本（内存布局）
├── rp2350_clock.c          # 时钟初始化（XOSC → PLL → 150MHz）
├── rp2350_uart.c           # UART0 驱动（PL011，115200 8N1）
├── rp2350_gpio.c           # GPIO 驱动（SIO 直接寄存器访问）
├── rp2350_sio.c/.h         # SIO FIFO 核间通信
├── target_config.h         # LiteOS-M 内核配置
└── main.c                  # 系统入口
```

### 3.2 启动流程

```
上电 / Power On
    │
    ▼
BootROM 执行
    │ 选择 ISA（ARM 或 RISC-V）
    │ 跳转到 0x10000000（Flash XIP）
    │
    ▼
Reset_Handler（rp2350_startup.s）
    │ 1. 禁用中断
    │ 2. 判断核心 ID（Core 0 / Core 1）
    │ 3. 使能 FPU
    │ 4. 拷贝 .data 段
    │ 5. 清零 .bss 段
    │ 6. 调用 SystemInit()
    │ 7. 调用 main()
    │
    ▼
SystemInit（rp2350_clock.c）
    │ 1. 初始化 XOSC (12MHz)
    │ 2. 配置 PLL_SYS (150MHz)
    │ 3. 切换时钟源
    │ 4. 关闭看门狗
    │
    ▼
main()
    │ 1. UART 初始化
    │ 2. LOS_KernelInit()
    │ 3. 创建应用任务
    │ 4. LOS_Start()（启动调度器）
    │
    ▼
调度器运行
    │ 任务调度、中断处理、IPC...
```

---

## 4. 内核层 / Kernel Layer

### 4.1 LiteOS-M 内核组件

```
LiteOS-M 内核
├── 调度器（priority-based preemptive）
│   ├── 32 级优先级
│   ├── 时间片轮转
│   └── 优先级继承（互斥锁）
├── IPC 机制
│   ├── 信号量（Counting Semaphore）
│   ├── 互斥锁（Mutex with Priority Inheritance）
│   ├── 消息队列（Message Queue）
│   └── 事件（Event Flags）
├── 内存管理
│   ├── 动态内存分配（Best-fit）
│   └── 固定大小内存池（Membox）
├── 软件定时器
└── 看门狗（可选）
```

### 4.2 内存模型

PicoOS 采用**扁平物理内存模型**：

- 所有任务共享同一个物理地址空间
- 无虚拟地址映射（无 MMU）
- 内核、任务栈、外设寄存器直接映射到物理地址
- IPC 对象（信号量、队列等）在物理堆上分配

```
物理内存布局（520KB SRAM）：

0x20000000 ┌──────────────────────────┐
           │ .isr_vector（中断向量表）   │
           ├──────────────────────────┤
           │ .data（已初始化数据）      │
           ├──────────────────────────┤
           │ .bss（未初始化数据）       │
           ├──────────────────────────┤
           │ heap（动态内存堆）         │
           │ ┌──────────────────────┐ │
           │ │ LiteOS-M 内核数据     │ │
           │ │ 任务控制块（TCB）     │ │
           │ │ 任务栈               │ │
           │ │ IPC 对象             │ │
           │ │ 用户动态分配          │ │
           │ └──────────────────────┘ │
           ├──────────────────────────┤
           │ stack（栈空间 4KB）       │
0x20082000 └──────────────────────────┘
```

---

## 5. 中间件层 / Middleware Layer

### 5.1 USB CDC（虚拟串口）

- 使用 TinyUSB 协议栈（由 Pico SDK 提供）
- 枚举为 CDC ACM 设备（通过 CYW43 芯片）
- **Pico 2W 的 USB 不直接连接 RP2350**，而是经过 CYW43 芯片
- 电脑端显示为 `/dev/ttyACM0`（Linux）或 COM 口（Windows）
- 需要 `pico_enable_stdio_usb()` 显式启用
- CYW43 事件通过 `threadsafe_background` 异步上下文处理（中断驱动，不需要手动 poll）

### 5.2 lwIP 网络栈

- lwIP 2.1 移植层已有（`sys_arch.c`）
- 使用 LiteOS-M 的 IPC 原语（信号量、互斥锁、消息队列）
- 支持 TCP/UDP/HTTP/MQTT 等协议
- 当前版本通过 `CYW43_LWIP=0` 禁用以减小固件体积

### 5.3 CYW43 WiFi 驱动

- 通过 PIO 模拟 SPI 与 CYW43 通信
- 使用 `pico_cyw43_arch_threadsafe_background` 提供异步上下文
- 需要加载 WiFi 固件（~200KB，嵌入在固件中）
- 支持 Station 和 AP 模式

---

## 6. 应用层 / Application Layer

### 6.1 任务优先级规划

| 优先级 | 任务 | 说明 |
|--------|------|------|
| 5 | Shell | 命令行交互 |
| 10 | 传感器采集 | 硬实时 |
| 11 | 数据处理 | 中等实时 |
| 12 | LED 控制 | 低实时 |
| 13 | 状态监控 | 低实时 |
| 31 | 空闲任务 | 内核自动创建 |

### 6.2 任务间通信

```
传感器任务 ──消息队列──► 数据处理任务
    │                        │
    │                    事件通知
    │                        │
    ▼                        ▼
LED 任务 ◄────信号量──── WiFi 任务
```

---

## 7. 双核架构 / Dual-Core Architecture

### 7.1 AMP 模式（异构多处理）

```
┌─────────────────┐    SIO FIFO    ┌─────────────────┐
│    Core 0       │ ◄────────────► │    Core 1       │
│   (Master)      │   共享内存      │   (Remote)      │
│                 │                │                 │
│ LiteOS-M 实例 1 │                │ LiteOS-M 实例 2 │
│ - 网络栈        │                │ - 实时任务       │
│ - WiFi 驱动     │                │ - 传感器采集     │
│ - Shell         │                │ - GPIO 控制      │
└─────────────────┘                └─────────────────┘
```

### 7.2 核间通信

- **SIO FIFO**：32 位消息传递，4 深度
- **Doorbell**：触发对方核心中断
- **共享 SRAM**：直接读写同一物理地址

---

## 8. 安全考虑 / Security Considerations

- 无 MMU 保护，任务间无地址隔离
- 可选 MPU 配置（Cortex-M33 支持）
- 建议在关键区域使用内存屏障
- 看门狗防止系统死锁
