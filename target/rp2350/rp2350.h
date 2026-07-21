/*
 * PicoOS - RP2350 寄存器定义 / RP2350 Register Definitions
 *
 * 版本/Version: v0.1
 * 开发者/Developer: helloworldpxy
 * 许可证/License: MIT
 *
 * 本文件定义了 RP2350 芯片的关键外设寄存器地址。
 * This file defines key peripheral register addresses for the RP2350 chip.
 */

#ifndef _RP2350_H
#define _RP2350_H

#include <stdint.h>

/* ========================================================================
 *  存储器映射 / Memory Map
 * ======================================================================== */

#define FLASH_BASE              0x10000000UL    /* 外部 QSPI Flash / External QSPI Flash */
#define SRAM_BASE               0x20000000UL    /* 片上 SRAM 起始 / On-chip SRAM start */
#define SRAM_END                0x20082000UL    /* 520KB SRAM 结束 / 520KB SRAM end */

/* ========================================================================
 *  SIO (Single-cycle I/O) - 核间通信 / Inter-core Communication
 * ======================================================================== */

#define SIO_BASE                0xD0000000UL
#define SIO_CPUID               (SIO_BASE + 0x00)   /* 核心 ID / Core ID: 0=Core0, 1=Core1 */
#define SIO_FIFO_ST             (SIO_BASE + 0x50)   /* FIFO 状态 / FIFO Status */
#define SIO_FIFO_WR             (SIO_BASE + 0x54)   /* FIFO 写入 / FIFO Write */
#define SIO_FIFO_RD             (SIO_BASE + 0x58)   /* FIFO 读取 / FIFO Read */
#define SIO_GPIO_OE             (SIO_BASE + 0x24)   /* GPIO 输出使能 / GPIO Output Enable */
#define SIO_GPIO_OE_SET         (SIO_BASE + 0x28)
#define SIO_GPIO_OE_CLR         (SIO_BASE + 0x2C)
#define SIO_GPIO_OUT            (SIO_BASE + 0x30)   /* GPIO 输出值 / GPIO Output Value */
#define SIO_GPIO_OUT_SET        (SIO_BASE + 0x34)
#define SIO_GPIO_OUT_CLR        (SIO_BASE + 0x38)
#define SIO_GPIO_IN             (SIO_BASE + 0x3C)   /* GPIO 输入值 / GPIO Input Value */

/* Doorbell 寄存器（RP2350 新增）/ Doorbell Registers (RP2350 new) */
#define SIO_DOORBELL_OUT_SET    (SIO_BASE + 0x1C0)
#define SIO_DOORBELL_OUT_CLR    (SIO_BASE + 0x1C4)
#define SIO_DOORBELL_IN_SET     (SIO_BASE + 0x1B0)
#define SIO_DOORBELL_IN_CLR     (SIO_BASE + 0x1B4)

/* SIO FIFO 状态位 / SIO FIFO Status Bits */
#define SIO_FIFO_ST_VLD         (1u << 0)   /* RX FIFO 有数据 / RX FIFO has data */
#define SIO_FIFO_ST_RDY         (1u << 1)   /* TX FIFO 可写 / TX FIFO ready to write */
#define SIO_FIFO_ST_ROE         (1u << 2)   /* RX 溢出 / RX overflow */
#define SIO_FIFO_ST_WOF         (1u << 3)   /* TX 溢出 / TX overflow */

/* ========================================================================
 *  UART0 (PL011) - 调试串口 / Debug Serial
 * ======================================================================== */

#define UART0_BASE              0x40070000UL
#define UART1_BASE              0x40078000UL

/* PL011 寄存器偏移 / PL011 Register Offsets */
#define UART_DR                 0x00    /* 数据寄存器 / Data Register */
#define UART_FR                 0x18    /* 标志寄存器 / Flag Register */
#define UART_IBRD               0x24    /* 整数波特率 / Integer Baud Rate */
#define UART_FBRD               0x28    /* 小数波特率 / Fractional Baud Rate */
#define UART_LCR_H              0x2C    /* 线控制 / Line Control */
#define UART_CR                 0x30    /* 控制寄存器 / Control Register */
#define UART_IMSC               0x38    /* 中断屏蔽 / Interrupt Mask */
#define UART_RIS                0x3C    /* 原始中断状态 / Raw Interrupt Status */
#define UART_ICR                0x44    /* 中断清除 / Interrupt Clear */

/* UART_FR 标志位 / UART_FR Flag Bits */
#define FR_BUSY                 (1u << 3)   /* UART 忙 / UART busy */
#define FR_RXFE                 (1u << 4)   /* RX FIFO 空 / RX FIFO empty */
#define FR_TXFF                 (1u << 5)   /* TX FIFO 满 / TX FIFO full */

/* ========================================================================
 *  时钟系统 / Clock System
 * ======================================================================== */

#define CLOCKS_BASE             0x40008000UL
#define CLK_SYS_CTRL            (CLOCKS_BASE + 0x00)
#define CLK_SYS_SELECTED        (CLOCKS_BASE + 0x04)
#define CLK_REF_CTRL            (CLOCKS_BASE + 0x08)
#define CLK_REF_SELECTED        (CLOCKS_BASE + 0x0C)
#define CLK_PERI_CTRL           (CLOCKS_BASE + 0x48)
#define CLK_PERI_SELECTED       (CLOCKS_BASE + 0x4C)

/* ========================================================================
 *  PLL (锁相环) / Phase-Locked Loop
 * ======================================================================== */

#define PLL_SYS_BASE            0x40028000UL
#define PLL_USB_BASE            0x4002C000UL

#define PLL_CS                  0x00    /* 控制与状态 / Control and Status */
#define PLL_PWR                 0x04    /* 电源控制 / Power Control */
#define PLL_FBDIV               0x08    /* 反馈分频 / Feedback Divider */
#define PLL_PRIM                0x0C    /* 前置分频 / Primary Divider */

/* ========================================================================
 *  XOSC (外部晶振) / External Oscillator
 * ======================================================================== */

#define XOSC_BASE               0x40024000UL
#define XOSC_CTRL               (XOSC_BASE + 0x00)
#define XOSC_STATUS             (XOSC_BASE + 0x04)
#define XOSC_DORMANT            (XOSC_BASE + 0x08)
#define XOSC_STARTUP            (XOSC_BASE + 0x0C)

/* ========================================================================
 *  IO MUX (引脚复用) / Pin Multiplexing
 * ======================================================================== */

#define IO_MUX_BASE             0x4001C000UL
#define IO_MUX_FUNC_SIO         5       /* SIO (GPIO) 功能 / SIO (GPIO) function */
#define IO_MUX_FUNC_UART        6       /* UART 功能 / UART function */
#define IO_MUX_FUNC_SPI         7       /* SPI 功能 / SPI function */

/* ========================================================================
 *  Watchdog (看门狗)
 * ======================================================================== */

#define WATCHDOG_BASE           0x40058000UL

/* ========================================================================
 *  Pico 2W 板级引脚定义 / Pico 2W Board Pin Definitions
 * ======================================================================== */

#define PICO_LED_PIN            25      /* 板载 LED（在 CYW43 上）/ On-board LED (on CYW43) */
#define PICO_UART_TX_PIN        0       /* UART0 TX */
#define PICO_UART_RX_PIN        1       /* UART0 RX */

/* CYW43 WiFi 芯片引脚 / CYW43 WiFi Chip Pins */
#define CYW43_PIN_WL_REG_ON     23      /* WiFi 使能 / WiFi enable */
#define CYW43_PIN_WL_HOST_WAKE  24      /* WiFi 中断唤醒 / WiFi interrupt wake */
#define CYW43_PIN_WL_LED        25      /* WiFi LED（同板载 LED）/ WiFi LED (same as board LED) */

/* 时钟频率 / Clock Frequencies */
#define PICO_XOSC_FREQ          12000000    /* 12MHz 外部晶振 / 12MHz crystal */
#define PICO_SYS_FREQ           150000000   /* 150MHz 系统时钟 / 150MHz system clock */

/* ========================================================================
 *  IRQ 号（RP2350 外部中断）/ IRQ Numbers (RP2350 External Interrupts)
 * ======================================================================== */

#define SIO_IRQ_FIFO_IRQn       16      /* SIO FIFO 中断 / SIO FIFO interrupt */
#define SIO_IRQ_BELL_IRQn       17      /* SIO Doorbell 中断 / SIO Doorbell interrupt */
#define UART0_IRQ_IRQn          33      /* UART0 中断 / UART0 interrupt */
#define TIMER_IRQ_0_IRQn        34      /* Timer 0 中断 / Timer 0 interrupt */
#define TIMER_IRQ_1_IRQn        35      /* Timer 1 中断 / Timer 1 interrupt */
#define PWM_IRQ_0_IRQn          36      /* PWM 中断 / PWM interrupt */

/* ========================================================================
 *  ARM Cortex-M33 系统寄存器 / ARM Cortex-M33 System Registers
 * ======================================================================== */

#define SCB_VTOR                0xE000ED08  /* 向量表偏移 / Vector Table Offset */
#define NVIC_ISPR               0xE000E200  /* 中断设置挂起 / Interrupt Set Pending */
#define SHPR3                   0xE000ED20  /* 系统优先级 / System Priority */
#define CPACR                   0xE000ED88  /* 协处理器访问控制 / Coprocessor Access Control */

/* ========================================================================
 *  板级引脚功能选择常量 / Board Pin Function Constants
 * ======================================================================== */

#define PICO_GPIO_FUNC_SIO      5
#define PICO_GPIO_FUNC_UART     6
#define PICO_GPIO_FUNC_SPI      7

#endif /* _RP2350_H */
