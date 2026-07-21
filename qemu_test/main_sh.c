#include <stdint.h>

/* Semihosting operations */
#define SYS_WRITE0 0x04
#define SYS_EXIT   0x18

static void semihosting_call(int op, const void *arg) {
    register int r0 __asm__("r0") = op;
    register const void *r1 __asm__("r1") = arg;
    __asm__ volatile ("bkpt 0xAB" : "+r"(r0) : "r"(r1) : "memory");
}

static void sh_puts(const char *s) {
    semihosting_call(SYS_WRITE0, s);
}

int main(void) {
    sh_puts("Hello from QEMU!\n");
    sh_puts("PicoOS test passed.\n");
    
    /* SYS_EXIT with ADP_Stopped_ApplicationExit */
    register int r0 __asm__("r0") = SYS_EXIT;
    register int r1 __asm__("r1") = 0x20026;  /* ADP_Stopped_ApplicationExit */
    __asm__ volatile ("bkpt 0xAB" : "+r"(r0) : "r"(r1) : "memory");
    
    while(1);
    return 0;
}
