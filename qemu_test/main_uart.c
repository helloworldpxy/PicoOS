/* QEMU mps2-an505 PL011 UART */
#define UART0_DR    (*(volatile unsigned int *)0x40004000)
#define UART0_FR    (*(volatile unsigned int *)0x40004018)
#define UART0_CR    (*(volatile unsigned int *)0x40004030)
#define UART0_IBRD  (*(volatile unsigned int *)0x40004024)
#define UART0_FBRD  (*(volatile unsigned int *)0x40004028)
#define UART0_LCR_H (*(volatile unsigned int *)0x4000402C)

static void uart_init(void) {
    UART0_CR = 0;
    UART0_IBRD = 27;
    UART0_FBRD = 8;
    UART0_LCR_H = (0x3 << 5) | (1 << 4);
    UART0_CR = (1 << 9) | (1 << 8) | (1 << 0);
}

static void uart_putc(char c) {
    while (UART0_FR & (1 << 5));
    UART0_DR = c;
}

static void uart_puts(const char *s) {
    while (*s) {
        if (*s == '\n') uart_putc('\r');
        uart_putc(*s++);
    }
}

static void uart_put_hex(unsigned int val) {
    const char hex[] = "0123456789abcdef";
    uart_puts("0x");
    for (int i = 28; i >= 0; i -= 4)
        uart_putc(hex[(val >> i) & 0xf]);
}

int main(void) {
    uart_init();
    uart_puts("\n=== PicoOS QEMU Test ===\n");
    uart_puts("UART0 PL011 @ 0x40004000 OK\n");
    
    unsigned int msp;
    __asm__("mrs %0, msp" : "=r"(msp));
    uart_puts("MSP = "); uart_put_hex(msp); uart_puts("\n");
    
    for (int i = 0; i < 5; i++) {
        uart_puts("[tick] ");
        uart_put_hex(i);
        uart_puts("\n");
    }
    uart_puts("ALL PASSED\n");
    
    /* 死循环 - QEMU 用 Ctrl-A X 退出 */
    while(1) __asm__("wfi");
    return 0;
}
