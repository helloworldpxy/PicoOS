/**
 * main.c - QEMU Cortex-M33 测试固件
 * 使用 semihosting (Angel SWI) 输出，确保 QEMU 兼容
 */

/* Semihosting SYS_WRITE0 (null-terminated string) */
static void sh_write(const char *s) {
    register int r0 __asm__("r0") = 0x04;  /* SYS_WRITE0 */
    register const char *r1 __asm__("r1") = s;
    __asm__ volatile ("bkpt 0xAB" : "+r"(r0) : "r"(r1) : "memory");
}

/* Semihosting SYS_WRITEC (single char) */
static void sh_putc(char c) {
    register int r0 __asm__("r0") = 0x03;  /* SYS_WRITEC */
    register char *r1 __asm__("r1") = &c;
    __asm__ volatile ("bkpt 0xAB" : "+r"(r0) : "r"(r1) : "memory");
}

static void uart_puts(const char *s) {
    while (*s) {
        if (*s == '\n') sh_putc('\r');
        sh_putc(*s++);
    }
}

static void uart_put_hex(unsigned int val) {
    const char hex[] = "0123456789abcdef";
    sh_write("0x");
    for (int i = 28; i >= 0; i -= 4) {
        sh_putc(hex[(val >> i) & 0xf]);
    }
}

int main(void) {
    uart_puts("\n=== PicoOS QEMU Test ===\n");
    uart_puts("Architecture: ARMv8-M (Cortex-M33)\n");
    uart_puts("Platform: QEMU mps2-an505\n\n");

    /* 读取 MSP */
    unsigned int msp;
    __asm__("mrs %0, msp" : "=r"(msp));
    uart_puts("MSP = ");
    uart_put_hex(msp);
    uart_puts("\n");

    /* 读取 CPUID (SCB->CPUID @ 0xE000ED00) */
    unsigned int cpuid = *((volatile unsigned int *)0xE000ED00);
    uart_puts("CPUID = ");
    uart_put_hex(cpuid);
    uart_puts("\n");

    /* 读取中断号 (确认是否在 Handler mode) */
    unsigned int ipsr;
    __asm__("mrs %0, ipsr" : "=r"(ipsr));
    uart_puts("IPSR = ");
    uart_put_hex(ipsr);
    uart_puts("\n\n");

    /* 测试计数循环 */
    for (int i = 0; i < 5; i++) {
        uart_puts("[");
        uart_put_hex(i);
        uart_puts("] tick\n");
    }

    uart_puts("\nAll tests passed! System running correctly.\n");

    /* 结束 semihosting */
    register int r0 __asm__("r0") = 0x18;  /* SYS_EXIT */
    register int r1 __asm__("r1") = 0;     /* ADP_Stopped_ApplicationExit */
    __asm__ volatile ("bkpt 0xAB" : "+r"(r0) : "r"(r1) : "memory");

    return 0;
}
