# PicoOS 版本变更日志 / Changelog

**版本/Version: v0.1**

---

## [0.1] - 2026-07-19

### 初始版本 / Initial Release

#### 新增 / Added

**板级支持包 (BSP)**
- RP2350 启动汇编（向量表 + Reset_Handler + Core 1 启动）
- RP2350 链接脚本（520KB SRAM 布局）
- 时钟初始化（XOSC 12MHz → PLL → 150MHz）
- UART0 驱动（PL011，115200 8N1）
- GPIO 驱动（SIO 直接寄存器访问）
- SIO FIFO 核间通信驱动

**USB CDC 串口通信**
- 成功通过 CYW43 芯片实现 USB 虚拟串口
- 使用 `pico_cyw43_arch_threadsafe_background` + `CYW43_LWIP=0` 方案
- 串口输出验证：每秒 TICK 信息正常

**CYW43 驱动集成**
- CYW43 芯片初始化成功（固件 blob 200KB 嵌入）
- 板载 LED 控制正常（CYW43 GPIO0）
- PIO SPI 总线通信正常

**系统入口**
- main.c 系统入口程序
- LED 闪烁 + USB CDC 串口输出

**构建系统**
- Pico SDK CMake 构建系统
- picotool UF2 生成和烧录流程

**文档**
- 项目 README
- 快速入门指南
- 系统架构文档
- 构建指南
- 硬件参考文档
- 版本变更日志

**许可证**
- MIT 许可证

---

## 未来计划 / Future Plans

### v0.2（计划中）
- Shell 命令实现（help、task、mem、version 等）
- 输入命令解析器
- LED 控制命令
- 系统信息查询

### v0.3（计划中）
- 双核 AMP 支持
- Core 1 独立 LiteOS-M 实例
- 核间消息传递

### v0.4（计划中）
- WiFi 连接管理
- lwIP 网络栈集成
- MQTT 通信协议

### v0.5（计划中）
- 蓝牙支持
- OTA 固件升级
- 低功耗管理

### v1.0（远期目标）
- 完整的 WiFi + 蓝牙支持
- HTTP/Web 服务器
- 文件系统支持
- 完整的 Shell 命令集
