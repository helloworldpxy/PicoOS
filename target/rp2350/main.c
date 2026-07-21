/**
 * PicoOS - 系统入口 / System Entry Point
 *
 * 版本/Version: v0.1
 * 开发者/Developer: helloworldpxy
 * 许可证/License: MIT
 *
 * 主函数流程/Main Function Flow:
 *   1. 硬件初始化 (UART, GPIO)
 *   2. LiteOS-M 内核初始化
 *   3. 创建应用任务
 *   4. 启动调度器 (不返回)
 */

#include "los_config.h"
#include "los_task.h"
#include "los_debug.h"
#include "rp2350.h"
#include "rp2350_sio.h"

/* Pico 二进制信息 / Pico Binary Info */
#include "pico/binary_info.h"
#include "pico/binary_info/structure.h"
#include "pico/binary_info/code.h"

/* 定义程序信息 / Define program information */
bi_decl(bi_program_description("PicoOS v0.1 - LiteOS-M on RP2350"));
bi_decl(bi_1pin_with_func(PICO_DEFAULT_LED_PIN, GPIO_FUNC_SIO));
bi_decl(bi_1pin_with_func(PICO_DEFAULT_UART_TX_PIN, GPIO_FUNC_UART));
bi_decl(bi_1pin_with_func(PICO_DEFAULT_UART_RX_PIN, GPIO_FUNC_UART));

/* 外部函数声明 / External function declarations */
extern void uart_init(uint32_t baud);
extern void uart_puts(const char *s);
extern void gpio_init_output(uint32_t pin);
extern void gpio_toggle(uint32_t pin);

/**
 * LED 闪烁任务 / LED Blink Task
 * 控制板载 LED 以 500ms 间隔闪烁
 * Blinks on-board LED at 500ms interval
 */
static VOID *task_led_entry(UINT32 arg) {
    (void)arg;

    /* 初始化 LED GPIO / Initialize LED GPIO */
    gpio_init_output(PICO_LED_PIN);

    uart_puts("[LED] Task started, blinking every 500ms\n");

    while (1) {
        gpio_toggle(PICO_LED_PIN);
        LOS_TaskDelay(500);  /* 500ms */
    }
    return NULL;
}

/**
 * 系统状态任务 / System Status Task
 * 定期输出系统运行状态
 * Periodically outputs system running status
 */
static VOID *task_status_entry(UINT32 arg) {
    (void)arg;
    uint32_t count = 0;

    uart_puts("[STATUS] Task started\n");

    while (1) {
        count++;
        uart_puts("[STATUS] Running #");
        /* 简单数字输出 / Simple number output */
        char buf[32];
        uint32_t val = count;
        int i = 0;
        char tmp[12];
        if (val == 0) {
            tmp[i++] = '0';
        } else {
            while (val > 0) {
                tmp[i++] = '0' + (val % 10);
                val /= 10;
            }
        }
        for (int j = 0; j < i; j++) buf[j] = tmp[i - 1 - j];
        buf[i] = '\n';
        buf[i + 1] = 0;
        uart_puts(buf);

        LOS_TaskDelay(2000);  /* 2秒 / 2 seconds */
    }
    return NULL;
}

/**
 * Shell 输入任务（简化版）/ Shell Input Task (simplified)
 * 从 UART0 读取用户输入并回显
 * Reads user input from UART0 and echoes back
 */
static VOID *task_shell_entry(UINT32 arg) {
    (void)arg;

    uart_puts("\n");
    uart_puts("========================================\n");
    uart_puts("  PicoOS v0.1 - LiteOS-M on RP2350\n");
    uart_puts("  Developer: helloworldpxy\n");
    uart_puts("========================================\n");
    uart_puts("Type 'help' for available commands.\n\n");
    uart_puts("picoos> ");

    while (1) {
        /* 简化版 Shell：回显 + 基本命令 / Simplified Shell: echo + basic commands */
        /* 完整 Shell 需要集成 components/shell / Full Shell requires components/shell integration */
        LOS_TaskDelay(100);
    }
    return NULL;
}

/**
 * 主函数 / Main Function
 * 系统入口点，由 Reset_Handler 调用
 * System entry point, called by Reset_Handler
 */
int main(void) {
    /* 1. 硬件初始化 / Hardware initialization */
    uart_init(115200);

    uart_puts("\n[PicoOS] Booting...\n");
    uart_puts("[PicoOS] CPU: Cortex-M33 @ 150MHz\n");
    uart_puts("[PicoOS] SRAM: 520KB\n");

    /* 检查当前核心 / Check current core */
    int core_id = sio_get_core_id();
    char core_buf[32];
    core_buf[0] = 'C';
    core_buf[1] = 'o';
    core_buf[2] = 'r';
    core_buf[3] = 'e';
    core_buf[4] = ' ';
    core_buf[5] = '0' + core_id;
    core_buf[6] = '\n';
    core_buf[7] = 0;
    uart_puts("[PicoOS] ");
    uart_puts(core_buf);

    /* 2. 初始化 LiteOS-M 内核 / Initialize LiteOS-M kernel */
    uart_puts("[PicoOS] Initializing kernel...\n");
    UINT32 ret = LOS_KernelInit();
    if (ret != LOS_OK) {
        uart_puts("[PicoOS] ERROR: LOS_KernelInit failed!\n");
        while (1) {}
    }
    uart_puts("[PicoOS] Kernel initialized OK\n");

    /* 3. 创建应用任务 / Create application tasks */
    TSK_INIT_PARAM_S task_param = {0};

    /* LED 任务 / LED task */
    task_param.pfnTaskEntry = task_led_entry;
    task_param.usTaskPrio = 12;
    task_param.pcName = "led";
    task_param.uwStackSize = 0x400;
    UINT32 tid;
    ret = LOS_TaskCreate(&tid, &task_param);
    if (ret != LOS_OK) {
        uart_puts("[PicoOS] ERROR: Failed to create LED task\n");
    } else {
        uart_puts("[PicoOS] LED task created\n");
    }

    /* 状态任务 / Status task */
    task_param.pfnTaskEntry = task_status_entry;
    task_param.usTaskPrio = 13;
    task_param.pcName = "status";
    task_param.uwStackSize = 0x400;
    ret = LOS_TaskCreate(&tid, &task_param);
    if (ret != LOS_OK) {
        uart_puts("[PicoOS] ERROR: Failed to create status task\n");
    } else {
        uart_puts("[PicoOS] Status task created\n");
    }

    /* Shell 任务 / Shell task */
    task_param.pfnTaskEntry = task_shell_entry;
    task_param.usTaskPrio = 5;
    task_param.pcName = "shell";
    task_param.uwStackSize = 0x800;
    ret = LOS_TaskCreate(&tid, &task_param);
    if (ret != LOS_OK) {
        uart_puts("[PicoOS] ERROR: Failed to create shell task\n");
    } else {
        uart_puts("[PicoOS] Shell task created\n");
    }

    uart_puts("[PicoOS] Starting scheduler...\n");

    /* 4. 启动调度器（不返回）/ Start scheduler (never returns) */
    LOS_Start();

    return 0;
}
