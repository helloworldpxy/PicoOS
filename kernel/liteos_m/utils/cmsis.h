/**
 * PicoOS - CMSIS 最小化替代 / CMSIS Minimal Replacement
 *
 * 版本/Version: v0.1
 * 开发者/Developer: helloworldpxy
 * 许可证/License: MIT
 *
 * 提供 ARM CMSIS 核心函数的最小实现，满足 LiteOS-M 内核编译需求。
 * Provides minimal ARM CMSIS core function implementations for LiteOS-M compilation.
 */

#ifndef _CMSIS_H
#define _CMSIS_H

#include <stdint.h>

/* IRQn 类型定义 / IRQn Type Definition */
typedef enum {
    NonMaskableInt_IRQn     = -14,
    HardFault_IRQn          = -13,
    MemoryManagement_IRQn   = -12,
    BusFault_IRQn           = -11,
    UsageFault_IRQn         = -10,
    SVCall_IRQn             = -5,
    DebugMon_IRQn           = -4,
    PendSV_IRQn             = -2,
    SysTick_IRQn            = -1,
} IRQn_Type;

/* Cortex-M33 系统控制块 / Cortex-M33 System Control Block */
typedef struct {
    volatile uint32_t CPUID;
    volatile uint32_t ICSR;
    volatile uint32_t VTOR;
    volatile uint32_t AIRCR;
    volatile uint32_t SCR;
    volatile uint32_t CCR;
    volatile uint32_t SHPR[3];
    volatile uint32_t SHCSR;
    volatile uint32_t CFSR;
    volatile uint32_t HFSR;
    volatile uint32_t DFSR;
    volatile uint32_t MMFAR;
    volatile uint32_t BFAR;
    volatile uint32_t AFSR;
    volatile uint32_t PFR[2];
    volatile uint32_t DFR;
    volatile uint32_t ADR;
    volatile uint32_t MMFR[4];
    volatile uint32_t ISAR[5];
    volatile uint32_t RESERVED0[5];
    volatile uint32_t CPACR;
} SCB_Type;

/* SysTick 控制和状态寄存器 / SysTick Control and Status Register */
typedef struct {
    volatile uint32_t CTRL;
    volatile uint32_t LOAD;
    volatile uint32_t VAL;
    volatile uint32_t CALIB;
} SysTick_Type;

/* NVIC 类型定义 / NVIC Type Definition */
typedef struct {
    volatile uint32_t ISER[8];
    volatile uint32_t RESERVED0[24];
    volatile uint32_t ICER[8];
    volatile uint32_t RESERVED1[24];
    volatile uint32_t ISPR[8];
    volatile uint32_t RESERVED2[24];
    volatile uint32_t ICPR[8];
    volatile uint32_t RESERVED3[24];
    volatile uint32_t IABR[8];
    volatile uint32_t RESERVED4[56];
    volatile uint8_t  IP[240];
    volatile uint32_t RESERVED5[644];
    volatile uint32_t STIR;
} NVIC_Type;

/* 基地址 / Base Addresses */
#define SCS_BASE        (0xE000E000UL)
#define SCB_BASE        (SCS_BASE + 0x0D00UL)
#define SysTick_BASE    (SCS_BASE + 0x0010UL)
#define NVIC_BASE       (SCS_BASE + 0x0100UL)

/* 外部声明 / External Declarations */
#define SCB             ((SCB_Type *)SCB_BASE)
#define SysTick         ((SysTick_Type *)SysTick_BASE)
#define NVIC            ((NVIC_Type *)NVIC_BASE)

/* ========================================================================
 *  NVIC 函数 / NVIC Functions
 * ======================================================================== */

static inline void NVIC_EnableIRQ(IRQn_Type IRQn) {
    if ((int32_t)IRQn >= 0) {
        NVIC->ISER[(uint32_t)IRQn >> 5] = (uint32_t)(1 << ((uint32_t)IRQn & 0x1F));
    }
}

static inline void NVIC_DisableIRQ(IRQn_Type IRQn) {
    if ((int32_t)IRQn >= 0) {
        NVIC->ICER[(uint32_t)IRQn >> 5] = (uint32_t)(1 << ((uint32_t)IRQn & 0x1F));
    }
}

static inline void NVIC_SetPendingIRQ(IRQn_Type IRQn) {
    if ((int32_t)IRQn >= 0) {
        NVIC->ISPR[(uint32_t)IRQn >> 5] = (uint32_t)(1 << ((uint32_t)IRQn & 0x1F));
    }
}

static inline void NVIC_ClearPendingIRQ(IRQn_Type IRQn) {
    if ((int32_t)IRQn >= 0) {
        NVIC->ICPR[(uint32_t)IRQn >> 5] = (uint32_t)(1 << ((uint32_t)IRQn & 0x1F));
    }
}

static inline void NVIC_SetPriority(IRQn_Type IRQn, uint32_t priority) {
    if ((int32_t)IRQn >= 0) {
        NVIC->IP[(uint32_t)IRQn] = (uint8_t)((priority << (8 - 4)) & 0xFF);
    }
}

/* ========================================================================
 *  内存屏障 / Memory Barriers
 * ======================================================================== */

static inline void __DSB(void) {
    __asm volatile ("dsb 0xF":::"memory");
}

static inline void __ISB(void) {
    __asm volatile ("isb 0xF":::"memory");
}

static inline void __DMB(void) {
    __asm volatile ("dmb 0xF":::"memory");
}

/* ========================================================================
 *  寄存器读取 / Register Read Functions
 * ======================================================================== */

static inline uint32_t __get_IPSR(void) {
    uint32_t result;
    __asm volatile ("MRS %0, ipsr" : "=r" (result));
    return result;
}

static inline uint32_t __get_MSP(void) {
    uint32_t result;
    __asm volatile ("MRS %0, msp" : "=r" (result));
    return result;
}

static inline uint32_t __get_PSP(void) {
    uint32_t result;
    __asm volatile ("MRS %0, psp" : "=r" (result));
    return result;
}

static inline uint32_t __get_PRIMASK(void) {
    uint32_t result;
    __asm volatile ("MRS %0, primask" : "=r" (result));
    return result;
}

static inline void __set_PRIMASK(uint32_t primask) {
    __asm volatile ("MSR primask, %0" : : "r" (primask) : "memory");
}

/* SysTick 配置 / SysTick Configuration */
static inline uint32_t SysTick_Config(uint32_t ticks) {
    if ((ticks - 1) > 0x00FFFFFF) return 1;
    SysTick->LOAD = (uint32_t)(ticks - 1);
    SysTick->VAL  = 0;
    SysTick->CTRL = (1 << 2) | (1 << 1) | (1 << 0);  /* TICKINT, ENABLE, CLKSOURCE */
    return 0;
}

/* SysTick 控制位定义 / SysTick Control Bit Definitions */
#define SysTick_CTRL_ENABLE_Msk     (1UL << 0)
#define SysTick_CTRL_TICKINT_Msk    (1UL << 1)
#define SysTick_CTRL_CLKSOURCE_Msk  (1UL << 2)
#define SysTick_CTRL_COUNTFLAG_Msk  (1UL << 16)

/* SCB ICSR 位定义 / SCB ICSR Bit Definitions */
#define SCB_ICSR_PENDSTCLR_Msk      (1UL << 25)
#define SCB_ICSR_PENDSTSET_Msk      (1UL << 26)
#define SCB_ICSR_PENDSVSET_Msk      (1UL << 28)

/* WFI (Wait For Interrupt) / WFI 指令 */
static inline void __WFI(void) {
    __asm volatile ("wfi":::"memory");
}

/* WFE (Wait For Event) / WFE 指令 */
static inline void __WFE(void) {
    __asm volatile ("wfe":::"memory");
}

/* CPSIE/CPSID / 使能/禁用中断 */
static inline void __enable_irq(void) {
    __asm volatile ("cpsie i":::"memory");
}

static inline void __disable_irq(void) {
    __asm volatile ("cpsid i":::"memory");
}

#endif /* _CMSIS_H */
