/**
 * PicoOS - UART0 调试驱动 / UART0 Debug Driver
 *
 * 版本/Version: v0.1
 * 开发者/Developer: helloworldpxy
 * 许可证/License: MIT
 *
 * 配置/Configuration:
 *   - UART0, 115200 baud, 8N1
 *   - TX: GPIO 0, RX: GPIO 1
 *   - 时钟源: XOSC (12MHz)
 */

#include "rp2350.h"

/**
 * 初始化 UART0 / Initialize UART0
 * @param baud 波特率 / Baud rate (建议 115200 / recommended 115200)
 */
void uart_init(uint32_t baud) {
    /* 配置 GPIO0 (TX) 和 GPIO1 (RX) 为 UART 功能 */
    /* Configure GPIO0 (TX) and GPIO1 (RX) as UART function */
    volatile uint32_t *io_mux = (volatile uint32_t *)IO_MUX_BASE;
    io_mux[PICO_UART_TX_PIN] = IO_MUX_FUNC_UART;  /* GPIO0 → UART0 TX */
    io_mux[PICO_UART_RX_PIN] = IO_MUX_FUNC_UART;  /* GPIO1 → UART0 RX */

    /* 禁用 UART 后配置 / Disable UART before configuration */
    *(volatile uint32_t *)(UART0_BASE + UART_CR) = 0;

    /* 设置波特率：BRD = UARTCLK / (16 * Baud)
     * UARTCLK = 12MHz (XOSC), Baud = 115200
     * BRD = 12000000 / (16 * 115200) = 6.51
     * IBRD = 6, FBRD = round(0.51 * 64) = 33
     */
    uint32_t brd = 12000000 / (16 * baud);
    *(volatile uint32_t *)(UART0_BASE + UART_IBRD) = brd;
    *(volatile uint32_t *)(UART0_BASE + UART_FBRD) = 33;

    /* 8N1，使能 FIFO / 8N1, enable FIFO */
    *(volatile uint32_t *)(UART0_BASE + UART_LCR_H) = (0x3 << 5) | (1u << 4);

    /* 使能 UART, TX, RX / Enable UART, TX, RX */
    *(volatile uint32_t *)(UART0_BASE + UART_CR) =
        (1u << 9) |    /* TXE: TX 使能 / TX enable */
        (1u << 8) |    /* RXE: RX 使能 / RX enable */
        (1u << 0);     /* UARTEN: UART 使能 / UART enable */
}

/**
 * 输出单个字符 / Output single character
 * @param c 字符 / Character to output
 */
void uart_putc(char c) {
    /* 等待 TX FIFO 非满 / Wait for TX FIFO not full */
    while (*(volatile uint32_t *)(UART0_BASE + UART_FR) & FR_TXFF) {}
    *(volatile uint32_t *)(UART0_BASE + UART_DR) = (uint32_t)c;
}

/**
 * 输出字符串 / Output string
 * @param s 字符串指针 / String pointer
 */
void uart_puts(const char *s) {
    while (*s) {
        if (*s == '\n') uart_putc('\r');  /* 换行前加回车 / Add CR before LF */
        uart_putc(*s++);
    }
}
