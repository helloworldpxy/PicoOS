/**
 * PicoOS - LiteOS-M 内核配置 / LiteOS-M Kernel Configuration
 *
 * 版本/Version: v0.1
 * 开发者/Developer: helloworldpxy
 * 许可证/License: MIT
 *
 * 本文件定义了 LiteOS-M 内核在 RP2350 平台上的配置参数。
 * This file defines LiteOS-M kernel configuration parameters for RP2350 platform.
 */

#ifndef _TARGET_CONFIG_H
#define _TARGET_CONFIG_H

/* ========================================================================
 *  系统时钟配置 / System Clock Configuration
 * ======================================================================== */

/** 系统时钟频率 (Hz)：150MHz / System clock frequency: 150MHz */
#define OS_SYS_CLOCK                    150000000UL

/** 每秒 Tick 数 / Ticks per second */
#define LOSCFG_BASE_CORE_TICK_PER_SECOND    (100UL)

/** 最小 Tick 精度 / Minimum tick precision */
#define LOSCFG_BASE_CORE_TICK_PER_SECOND_MINI (1000UL)

/** Tick 响应最大值（SysTick 24 位计数器）/ Tick response max (SysTick 24-bit counter) */
#define LOSCFG_BASE_CORE_TICK_RESPONSE_MAX  (0x00FFFFFFUL)

/* ========================================================================
 *  任务配置 / Task Configuration
 * ======================================================================== */

/** 最大任务数 / Maximum number of tasks */
#define LOSCFG_BASE_CORE_TSK_LIMIT          32

/** 任务 ID 大小 / Task ID size */
#define LOSCFG_BASE_CORE_TSK_ID_SIZE        (4U)

/** 任务名最大长度 / Maximum task name length */
#define LOSCFG_BASE_CORE_TSK_NAME_SIZE      (16U)

/** 默认任务栈大小 / Default task stack size */
#define LOSCFG_BASE_CORE_TSK_STACK_SIZE     (0x400U)    /* 1KB */

/** 最小任务栈大小 / Minimum task stack size */
#define LOSCFG_BASE_CORE_TSK_MIN_STACK_SIZE (0x100U)    /* 256B */

/** 默认任务优先级 / Default task priority */
#define LOSCFG_BASE_CORE_TSKPRI_DFT         (10U)

/** 最高优先级（数值越小优先级越高）/ Highest priority (lower number = higher priority) */
#define LOSCFG_BASE_CORE_TSKPRI_MAX         (31U)

/** 最低优先级 / Lowest priority */
#define LOSCFG_BASE_CORE_TSKPRI_MIN         (0U)

/* ========================================================================
 *  IPC 配置 / IPC Configuration
 * ======================================================================== */

/** 最大信号量数 / Maximum semaphores */
#define LOSCFG_BASE_IPC_SEM_LIMIT           32

/** 最大互斥锁数 / Maximum mutexes */
#define LOSCFG_BASE_IPC_MUX_LIMIT           32

/** 最大消息队列数 / Maximum message queues */
#define LOSCFG_BASE_IPC_QUEUE_LIMIT         32

/* ========================================================================
 *  软件定时器 / Software Timer
 * ======================================================================== */

/** 使能软件定时器 / Enable software timer */
#define LOSCFG_BASE_CORE_SWTMR              1

/** 最大软件定时器数 / Maximum software timers */
#define LOSCFG_BASE_CORE_SWTMR_LIMIT        16

/* ========================================================================
 *  内存配置 / Memory Configuration
 * ======================================================================== */

/* 链接脚本定义的堆符号 / Heap symbols defined by linker script */
extern char __heap_start__;
extern char __heap_end__;

/** 系统堆起始地址（由链接脚本定义）/ System heap start (defined by linker script) */
#define LOSCFG_SYS_HEAP_ADDR                ((VOID *)(UINTPTR)&__heap_start__)

/** 系统堆大小（固定 32KB）/ System heap size (fixed 32KB) */
#define LOSCFG_SYS_HEAP_SIZE                (32 * 1024)

/* ========================================================================
 *  调试配置 / Debug Configuration
 * ======================================================================== */

/** 使能内核打印输出 / Enable kernel printf output */
#define LOSCFG_KERNEL_PRINTF                1

/** 使用系统定义的中断（NVIC 向量表）/ Use system-defined interrupts (NVIC vector table) */
#define LOSCFG_USE_SYSTEM_DEFINED_INTERRUPT  1

/** 中断向量数：16 系统 + 496 外部 = 512 / Vector count: 16 system + 496 external = 512 */
#define OS_VECTOR_CNT                       512

/** 系统异常向量数 / System exception vector count */
#define OS_SYS_VECTOR_CNT                   16

/** 平台 HWI 无参数（标准 NVIC）/ Platform HWI without arg (standard NVIC) */
#define LOSCFG_PLATFORM_HWI_WITH_ARG        0

/* ========================================================================
 *  回溯配置 / Backtrace Configuration
 * ======================================================================== */

/** 回溯类型：1 = ARM 栈扫描 / Backtrace type: 1 = ARM stack scan */
#define LOSCFG_BACKTRACE_TYPE               1

/** 回溯深度 / Backtrace depth */
#define LOSCFG_BACKTRACE_DEPTH              15

/* ========================================================================
 *  固件版本信息 / Firmware Version Information
 * ======================================================================== */

#define PICO_OS_VERSION_MAJOR               0
#define PICO_OS_VERSION_MINOR               1
#define PICO_OS_VERSION_PATCH               0
#define PICO_OS_VERSION_STRING              "0.1.0"

#endif /* _TARGET_CONFIG_H */
