/*
 * startup.S - 最小化 Cortex-M33 启动代码
 * Minimal Cortex-M33 startup for QEMU mps2-an505
 *
 * 适用于测试：不依赖任何 SDK，纯裸机
 * For testing: bare metal, no SDK dependencies
 */

    .syntax unified
    .cpu cortex-m33
    .thumb

    .section .isr_vector, "a", %progbits
    .global __isr_vector
__isr_vector:
    .word _estack          /* 初始栈指针 / Initial SP */
    .word Reset_Handler    /* 复位处理 / Reset Handler */
    .word NMI_Handler
    .word HardFault_Handler
    .word MemManage_Handler
    .word BusFault_Handler
    .word UsageFault_Handler
    .word 0
    .word 0
    .word 0
    .word 0
    .word SVC_Handler
    .word 0
    .word 0
    .word PendSV_Handler
    .word SysTick_Handler
    /* 外部中断填充到 32 个 */
    .rept 16
    .word Default_Handler
    .endr

    .section .text
    .global Reset_Handler
    .thumb_func
Reset_Handler:
    /* 设置栈指针 */
    ldr r0, =_estack
    mov sp, r0

    /* 清零 BSS */
    ldr r0, =_sbss
    ldr r1, =_ebss
    movs r2, #0
bss_loop:
    cmp r0, r1
    bge bss_done
    str r2, [r0]
    adds r0, r0, #4
    b bss_loop
bss_done:

    /* 跳转到 main */
    bl main

    /* main 返回后死循环 */
hang:
    b hang

    .thumb_func
NMI_Handler:
    b hang

    .thumb_func
HardFault_Handler:
    b hang

    .thumb_func
MemManage_Handler:
    b hang

    .thumb_func
BusFault_Handler:
    b hang

    .thumb_func
UsageFault_Handler:
    b hang

    .thumb_func
SVC_Handler:
    b hang

    .thumb_func
PendSV_Handler:
    b hang

    .thumb_func
SysTick_Handler:
    b hang

    .thumb_func
Default_Handler:
    b hang
