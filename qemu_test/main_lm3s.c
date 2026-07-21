#include <stdint.h>

/* LM3S6965 UART0 */
#define UART0_DR   (*(volatile uint32_t *)0x4000C000)
#define UART0_FR   (*(volatile uint32_t *)0x4000C018)
#define UART0_IBRD (*(volatile uint32_t *)0x4000C024)
#define UART0_FBRD (*(volatile uint32_t *)0x4000C028)
#define UART0_LCRH (*(volatile uint32_t *)0x4000C02C)
#define UART0_CTL  (*(volatile uint32_t *)0x4000C030)

static void uart_init(void) {
    UART0_CTL = 0;          /* 禁用 UART */
    UART0_IBRD = 8;         /* 16MHz / 16 / 115200 ≈ 8 */
    UART0_FBRD = 44;        /* 0.6875 * 64 = 44 */
    UART0_LCRH = (0x3 << 5) | (1 << 4);  /* 8N1, FIFO */
    UART0_CTL = (1 << 9) | (1 << 8) | (1 << 0);  /* TXE, RXE, UARTEN */
}

static void uart_putc(char c) {
    while (UART0_FR & (1 << 5));  /* 等待 TX FIFO 非满 */
    UART0_DR = c;
}

static void uart_puts(const char *s) {
    while (*s) {
        if (*s == '\n') uart_putc('\r');
        uart_putc(*s++);
    }
}

static void uart_put_hex(uint32_t val) {
    const char hex[] = "0123456789abcdef";
    uart_puts("0x");
    for (int i = 28; i >= 0; i -= 4)
        uart_putc(hex[(val >> i) & 0xf]);
}

int main(void) {
    uart_init();
    uart_puts("\n=== PicoOS QEMU Test ===\n");
    uart_puts("Platform: QEMU lm3s6965evb\n");
    uart_puts("UART0 OK\n\n");
    
    for (int i = 0; i < 5; i++) {
        uart_puts("["); uart_put_hex(i); uart_puts("] tick\n");
    }
    
    uart_puts("\nAll tests passed!\n");
    while(1) __asm__("wfi");
    return 0;
}
