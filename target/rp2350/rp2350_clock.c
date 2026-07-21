/**
 * PicoOS - RP2350 时钟初始化 / RP2350 Clock Initialization
 *
 * 版本/Version: v0.1
 * 开发者/Developer: helloworldpxy
 * 许可证/License: MIT
 *
 * 时钟树/Clock Tree:
 *   XOSC (12MHz) → PLL_SYS (150MHz) → CLK_SYS
 *   XOSC (12MHz) → CLK_REF
 *   XOSC (12MHz) → CLK_PERI (UART 等外设)
 */

#include "rp2350.h"

/**
 * 简单延时 / Simple delay
 * @param n 循环次数 / Loop count
 */
static inline void delay_cycles(uint32_t n) {
    asm volatile (
        "1: subs %0, #1\n"
        "   bne 1b\n"
        : "+r"(n) : : "memory"
    );
}

/**
 * 初始化外部晶振 (XOSC) / Initialize external oscillator (XOSC)
 * @return 0 成功 / 0 on success
 */
static int xosc_init(void) {
    /* 启动 XOSC，设置 1-15MHz 频率范围 / Start XOSC, set 1-15MHz range */
    *(volatile uint32_t *)XOSC_CTRL =
        (0x00000AA0u << 12) |   /* 启动键 / Start key */
        (0x000000C7u);          /* 1-15MHz 范围 / 1-15MHz range */

    /* 设置启动延时：12MHz 晶振约需 1ms 稳定 / Startup delay: ~1ms for 12MHz crystal */
    *(volatile uint32_t *)XOSC_STARTUP = 47;

    /* 等待 XOSC 就绪（STATUS bit 31）/ Wait for XOSC ready (STATUS bit 31) */
    while (!(*(volatile uint32_t *)XOSC_STATUS & (1u << 31))) {}

    return 0;
}

/**
 * 初始化 PLL (锁相环) / Initialize PLL (Phase-Locked Loop)
 * 目标频率 150MHz：f_out = 12MHz * 125 / (1 * 6 * 2) = 150MHz
 *
 * @param pll_base PLL 寄存器基地址 / PLL register base address
 */
static void pll_init(volatile uint32_t *pll_base) {
    /* 关闭 PLL / Turn off PLL */
    *(volatile uint32_t *)(pll_base + PLL_PWR) = 0x0000002D;

    /* 设置反馈分频 = 125 / Set feedback divider = 125 */
    *(volatile uint32_t *)(pll_base + PLL_FBDIV) = 125;

    /* 设置前置分频：PD1=6, PD2=2 / Set primary divider: PD1=6, PD2=2 */
    *(volatile uint32_t *)(pll_base + PLL_PRIM) =
        (6u << 16) |   /* PD1 = 6 */
        (2u);           /* PD2 = 2 */

    /* 清除 PD 位启动 PLL / Clear PD bits to start PLL */
    *(volatile uint32_t *)(pll_base + PLL_PWR) = 0x00000000;

    /* 等待 PLL 锁定（CS bit 31）/ Wait for PLL lock (CS bit 31) */
    while (!(*(volatile uint32_t *)(pll_base + PLL_CS) & (1u << 31))) {}
}

/**
 * 系统初始化（由 Reset_Handler 调用）/ System initialization (called by Reset_Handler)
 * 配置时钟树：XOSC → PLL → 150MHz 系统时钟
 */
void SystemInit(void) {
    /* 1. 初始化外部晶振 / Initialize XOSC */
    xosc_init();

    /* 2. 初始化 PLL_SYS 到 150MHz / Initialize PLL_SYS to 150MHz */
    pll_init((volatile uint32_t *)PLL_SYS_BASE);

    /* 3. 切换 CLK_REF 到 XOSC / Switch CLK_REF to XOSC */
    *(volatile uint32_t *)CLK_REF_CTRL = 0x02;  /* src = XOSC */
    while (*(volatile uint32_t *)CLK_REF_SELECTED != (1u << 2)) {}

    /* 4. 切换 CLK_SYS 到 PLL_SYS / Switch CLK_SYS to PLL_SYS */
    *(volatile uint32_t *)CLK_SYS_CTRL = 0x01;  /* src = PLL_SYS */
    while (*(volatile uint32_t *)CLK_SYS_SELECTED != (1u << 1)) {}

    /* 5. 使能 CLK_PERI = XOSC (UART 等外设用) / Enable CLK_PERI = XOSC (for UART etc.) */
    *(volatile uint32_t *)CLK_PERI_CTRL = (1u << 11) | 0x02;  /* en=1, src=XOSC */
    while (*(volatile uint32_t *)CLK_PERI_SELECTED != (1u << 2)) {}

    /* 6. 关闭看门狗（允许启动完成）/ Disable watchdog (allow boot to complete) */
    *(volatile uint32_t *)WATCHDOG_BASE = 0x00000000;
}
