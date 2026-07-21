/**
 * PicoOS - RP2350 启动汇编 / RP2350 Startup Assembly
 *
 * 版本/Version: v0.1
 * 开发者/Developer: helloworldpxy
 * 许可证/License: MIT
 *
 * 功能/Functions:
 *   - Cortex-M33 中断向量表（496+ 外部中断）
 *   - Reset_Handler: 拷贝 .data、清零 .bss、初始化时钟、跳转 main
 *   - Core 1 启动支持（通过 SIO FIFO 接收入口地址和栈指针）
 *   - 默认异常处理函数
 */

    .syntax unified
    .arch armv7e-m
    .thumb

/* ========================================================================
 *                    中断向量表 / Interrupt Vector Table
 * ======================================================================== */
    .section .isr_vector, "ax"
    .align 10
    .global __isr_vector

__isr_vector:
    /* Cortex-M33 系统异常 / Cortex-M33 System Exceptions */
    .word _estack              /* 0x000: 初始栈指针 / Initial SP */
    .word Reset_Handler        /* 0x004: 复位 / Reset */
    .word NMI_Handler          /* 0x008: NMI */
    .word HardFault_Handler    /* 0x00C: 硬件故障 / HardFault */
    .word MemManage_Handler    /* 0x010: 内存管理 / MemManage */
    .word BusFault_Handler     /* 0x014: 总线故障 / BusFault */
    .word UsageFault_Handler   /* 0x018: 用法故障 / UsageFault */
    .word 0                    /* 0x01C: 保留 / Reserved */
    .word 0                    /* 0x020: 保留 / Reserved */
    .word 0                    /* 0x024: 保留 / Reserved */
    .word 0                    /* 0x028: 保留 / Reserved */
    .word SVC_Handler          /* 0x02C: SVCall */
    .word DebugMon_Handler     /* 0x030: 调试监控 / DebugMon */
    .word 0                    /* 0x034: 保留 / Reserved */
    .word PendSV_Handler       /* 0x038: PendSV */
    .word SysTick_Handler      /* 0x03C: SysTick */

    /* RP2350 外部中断（IRQ 0..495）/ RP2350 External IRQs (IRQ 0..495) */
    .rept 496
    .word Default_Handler
    .endr

/* ========================================================================
 *                    复位处理程序 / Reset Handler
 * ======================================================================== */
    .section .text.Reset_Handler
    .align 2
    .global Reset_Handler
    .type Reset_Handler, %function
Reset_Handler:
    /* 全局禁用中断 / Disable all interrupts globally */
    cpsid   i
    cpsid   f

    /* 读取 SIO CPUID 判断当前核心 / Read SIO CPUID to determine current core */
    ldr     r0, =0xD0000000
    ldr     r1, [r0]                /* CPUID: 0 = Core 0, 1 = Core 1 */
    cbz     r1, .Lcore0_init

    /* ----- Core 1 路径 / Core 1 Path ----- */
    /* Core 1 通过 SIO FIFO 等待 Core 0 发送入口地址和栈指针 */
    /* Core 1 waits via SIO FIFO for entry address and stack pointer from Core 0 */
    ldr     r4, =0xD0000000
.Lc1_wait_entry:
    ldr     r5, [r4, #0x50]        /* FIFO_ST */
    tst     r5, #1                  /* VLD bit */
    beq     .Lc1_wait_entry
    ldr     r6, [r4, #0x58]        /* 读取入口地址 / Pop entry point */

.Lc1_wait_sp:
    ldr     r5, [r4, #0x50]
    tst     r5, #1
    beq     .Lc1_wait_sp
    ldr     r7, [r4, #0x58]        /* 读取栈指针 / Pop stack pointer */

    /* 设置 SP 并跳转 / Set SP and jump */
    msr     msp, r7
    dsb
    isb
    bx      r6

    /* ----- Core 0 路径 / Core 0 Path ----- */
.Lcore0_init:
    /* 设置 MSP / Set MSP */
    ldr     r0, =_estack
    msr     msp, r0

    /* 使能 FPU (CP10/CP11 完全访问) / Enable FPU (CP10/CP11 full access) */
    ldr     r0, =0xE000ED88
    ldr     r1, [r0]
    orr     r1, r1, #0x00F00000
    str     r1, [r0]
    dsb
    isb

    /* 拷贝 .data 段从 Flash 到 SRAM / Copy .data section from Flash to SRAM */
    ldr     r0, =_sdata
    ldr     r1, =_edata
    ldr     r2, =_sidata
    b       .Ldata_cmp
.Ldata_loop:
    ldr     r3, [r2], #4
    str     r3, [r0], #4
.Ldata_cmp:
    cmp     r0, r1
    blt     .Ldata_loop

    /* 清零 .bss 段 / Zero .bss section */
    ldr     r0, =_sbss
    ldr     r1, =_ebss
    movs    r2, #0
    b       .Lbss_cmp
.Lbss_loop:
    str     r2, [r0], #4
.Lbss_cmp:
    cmp     r0, r1
    blt     .Lbss_loop

    /* 调用系统初始化（时钟等）/ Call SystemInit (clocks, etc.) */
    bl      SystemInit

    /* 跳转到 main / Jump to main */
    bl      main

    /* main 返回则死循环 / If main returns, spin forever */
.Lhalt:
    wfi
    b       .Lhalt

    .size Reset_Handler, . - Reset_Handler

/* ========================================================================
 *                    默认处理程序 / Default Handler
 * ======================================================================== */
    .section .text.Default_Handler, "ax"
    .align 2
    .global Default_Handler
    .type Default_Handler, %function
Default_Handler:
    b       Default_Handler
    .size Default_Handler, . - Default_Handler

/* ========================================================================
 *                    弱别名（可被应用覆盖）/ Weak Aliases (overridable)
 * ======================================================================== */
    .weak   NMI_Handler
    .thumb_set NMI_Handler, Default_Handler

    .weak   HardFault_Handler
    .thumb_set HardFault_Handler, Default_Handler

    .weak   MemManage_Handler
    .thumb_set MemManage_Handler, Default_Handler

    .weak   BusFault_Handler
    .thumb_set BusFault_Handler, Default_Handler

    .weak   UsageFault_Handler
    .thumb_set UsageFault_Handler, Default_Handler

    .weak   DebugMon_Handler
    .thumb_set DebugMon_Handler, Default_Handler

    .weak   SVC_Handler
    .thumb_set SVC_Handler, Default_Handler

    .weak   PendSV_Handler
    .thumb_set PendSV_Handler, Default_Handler

    .weak   SysTick_Handler
    .thumb_set SysTick_Handler, Default_Handler

/* ========================================================================
 *                    Core 1 启动函数 / Core 1 Launch Function
 * ======================================================================== */
    .section .text, "ax"
    .align 2
    .global rp2350_launch_core1
    .type rp2350_launch_core1, %function
    /**
     * void rp2350_launch_core1(void (*entry)(void), uint32_t sp)
     * Core 0 调用此函数启动 Core 1
     * Core 0 calls this function to launch Core 1
     *
     * 参数/Parameters:
     *   r0 = entry: Core 1 入口函数地址 / Core 1 entry function address
     *   r1 = sp:    Core 1 栈指针 / Core 1 stack pointer
     */
rp2350_launch_core1:
    push    {r4-r6, lr}

    ldr     r4, =0xD0000000

    /* 复位 Core 1 / Reset Core 1 */
    movs    r5, #0x100              /* CORE1_RESET bit */
    str     r5, [r4, #0x04]

    /* 通过 FIFO 发送入口地址 / Send entry point via FIFO */
.Lfifo_wr_entry:
    ldr     r5, [r4, #0x50]        /* FIFO_ST */
    tst     r5, #2                  /* RDY bit */
    beq     .Lfifo_wr_entry
    str     r0, [r4, #0x54]        /* push entry */

    /* 通过 FIFO 发送栈指针 / Send stack pointer via FIFO */
.Lfifo_wr_sp:
    ldr     r5, [r4, #0x50]
    tst     r5, #2
    beq     .Lfifo_wr_sp
    str     r1, [r4, #0x54]        /* push sp */

    /* 发送 SEV 唤醒 Core 1 / Send SEV to wake Core 1 */
    sev

    pop     {r4-r6, pc}
    .size rp2350_launch_core1, . - rp2350_launch_core1
