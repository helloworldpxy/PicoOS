/*
 * PicoOS - RP2350 链接脚本 / RP2350 Linker Script
 *
 * 版本/Version: v0.1
 * 开发者/Developer: helloworldpxy
 * 许可证/License: MIT
 *
 * RP2350 启动流程：
 *   1. BootROM 从 Flash 0x10000000 读取向量表
 *   2. 从向量表获取 Reset_Handler 地址
 *   3. 跳转到 Reset_Handler 执行
 *
 * 因此 .isr_vector 必须放在 Flash 中（VMA = 0x10000000）
 */

/* RP2350 存储器映射 / RP2350 Memory Map */
MEMORY
{
    /* Flash 起始于 0x10000100，因为前 256 字节是 boot_stage2 */
    /* Flash starts at 0x10000100 because first 256 bytes are boot_stage2 */
    FLASH (rx)  : ORIGIN = 0x10000100, LENGTH = 2048K
    SRAM0 (rwx) : ORIGIN = 0x20000000, LENGTH = 520K
}

/* 栈顶 = SRAM 末尾 / Stack top = end of SRAM */
_estack = ORIGIN(SRAM0) + LENGTH(SRAM0);

SECTIONS
{
    /* 中断向量表（必须在 Flash 起始位置）/ Interrupt Vector Table (must be at Flash start) */
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } > FLASH

    /* 代码段（从 Flash XIP 执行）/ Code (execute from Flash XIP) */
    .text :
    {
        . = ALIGN(4);
        *(.text)
        *(.text*)
        *(.rodata)
        *(.rodata*)
        *(.glue_7)
        *(.glue_7t)
        . = ALIGN(4);
        _etext = .;
    } > FLASH

    /* .data 初始值的 Flash 加载地址 / .data load address in Flash */
    _sidata = LOADADDR(.data);

    /* 已初始化数据（运行时从 Flash 拷贝到 SRAM）/ Initialized data (copied from Flash to SRAM at runtime) */
    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data)
        *(.data*)
        *(.fast)
        *(.fast*)
        . = ALIGN(4);
        _edata = .;
    } > SRAM0 AT > FLASH

    /* 未初始化数据（清零）/ Uninitialized data (zeroed) */
    .bss (NOLOAD) :
    {
        . = ALIGN(4);
        _sbss = .;
        __bss_start__ = _sbss;
        *(.bss)
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
        __bss_end__ = _ebss;
    } > SRAM0

    /* 堆（.bss 之后到栈之前）/ Heap (after .bss, before stack) */
    .heap (NOLOAD) :
    {
        . = ALIGN(8);
        __heap_start__ = .;
        /* 保留 4KB 给栈 / Reserve 4KB for stack */
        . = ORIGIN(SRAM0) + LENGTH(SRAM0) - 0x1000;
        __heap_end__ = .;
    } > SRAM0

    /* 栈（SRAM 最顶部 4KB）/ Stack (top 4KB of SRAM) */
    .stack (NOLOAD) :
    {
        . = ALIGN(8);
        _sstack = .;
        . = ORIGIN(SRAM0) + LENGTH(SRAM0);
        _estack = .;
    } > SRAM0

    /* 丢弃调试信息中的评论段 / Discard debug comment sections */
    /DISCARD/ :
    {
        libc.a ( * )
        libm.a ( * )
        libgcc.a ( * )
    }
}
