/**
 * PicoOS - 缺失函数桩实现 / Missing Function Stubs
 *
 * 版本/Version: v0.1
 * 开发者/Developer: helloworldpxy
 * 许可证/License: MIT
 *
 * 提供 LiteOS-M 内核所需但未编译的组件函数的最小实现。
 * Provides minimal implementations for kernel component functions not yet compiled.
 */

#include "los_config.h"
#include "los_task.h"
#include "los_interrupt.h"
#include "los_debug.h"

/* 中断计数器 / Interrupt counter */
volatile UINT32 g_intCount = 0;

/* ========================================================================
 *  调试和日志 / Debug and Logging
 * ======================================================================== */

/**
 * 日志级别检查 / Log level check
 * 简化实现：总是返回真 / Simplified: always returns true
 */
INT32 OsLogLevelCheck(INT32 level) {
    (void)level;
    return 1;  /* 总是允许日志 / Always allow logging */
}

/* ========================================================================
 *  异常处理 / Exception Handling
 * ======================================================================== */

/**
 * 异常钩子回调 / Exception hook callback
 * 简化实现：不做任何处理 / Simplified: no-op
 */
VOID OsDoExcHook(EXC_TYPE excType) {
    (void)excType;
}

/* ========================================================================
 *  回溯 / Backtrace
 * ======================================================================== */

/**
 * 回溯初始化 / Backtrace initialization
 */
VOID OsBackTraceInit(void) {
    /* 暂未实现 / Not yet implemented */
}

/**
 * 获取回溯 / Get backtrace
 */
VOID LOS_BackTrace(void) {
    /* 暂未实现 / Not yet implemented */
}

/* ========================================================================
 *  中断管理 / Interrupt Management
 * ======================================================================== */

/**
 * 获取中断状态 / Get interrupt active status
 */
UINT32 ArchIsIntActive(void) {
    uint32_t primask;
    __asm volatile ("MRS %0, primask" : "=r" (primask));
    return (primask & 1) ? 0 : 1;  /* PRIMASK=0 表示中断使能 / PRIMASK=0 means interrupts enabled */
}

/**
 * 设置中断向量 / Set interrupt vector
 */
VOID OsSetVector(UINT32 num, HWI_PROC_FUNC handler) {
    /* 在 NVIC 模式下，向量表在 HalHwiInit 中设置 */
    /* In NVIC mode, vector table is set in HalHwiInit */
    (void)num;
    (void)handler;
}

/**
 * 获取 HWI 向量表基地址 / Get HWI vector table base address
 */
HWI_PROC_FUNC *ArchGetHwiFrom(void) {
    return (HWI_PROC_FUNC *)(*(UINT32 *)0xE000ED08);  /* SCB->VTOR */
}

/**
 * 默认 HWI 处理函数 / Default HWI handler
 */
VOID HalHwiDefaultHandler(void) {
    /* 默认中断处理：死循环 / Default interrupt handler: spin */
    while (1) {}
}

/* ========================================================================
 *  信号处理 / Signal Handling
 * ======================================================================== */

/**
 * 信号任务上下文恢复 / Signal task context restore
 * 简化实现：返回 0（无信号待恢复）/ Simplified: returns 0 (no signal to restore)
 */
VOID *OsSignalTaskContextRestore(VOID *context) {
    (void)context;
    return NULL;
}

/* ========================================================================
 *  堆管理 / Heap Management
 * ======================================================================== */

/**
 * sbrk 实现（用于 newlib）/ sbrk implementation (for newlib)
 */
extern char __heap_start__;
extern char __heap_end__;

static char *heap_ptr = NULL;

void *_sbrk(int incr) {
    char *prev_heap;

    if (heap_ptr == NULL) {
        heap_ptr = &__heap_start__;
    }

    prev_heap = heap_ptr;

    if (heap_ptr + incr > &__heap_end__) {
        return NULL;  /* 堆溢出 / Heap overflow */
    }

    heap_ptr += incr;
    return prev_heap;
}
