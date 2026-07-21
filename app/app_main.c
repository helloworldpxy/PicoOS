/**
 * PicoOS - 应用入口 / Application Entry Point
 *
 * 版本/Version: v0.1
 * 开发者/Developer: helloworldpxy
 * 许可证/License: MIT
 *
 * 本文件是用户应用的扩展入口，可以在这里添加更多应用任务。
 * This file is the extended entry point for user applications.
 * Add more application tasks here.
 */

#include "los_config.h"
#include "los_task.h"

/**
 * 应用初始化函数 / Application initialization function
 * 在 main.c 的 LOS_Start() 之前调用
 * Called before LOS_Start() in main.c
 *
 * 可以在这里创建额外的应用任务
 * Create additional application tasks here
 */
void app_init(void) {
    /* 示例：创建自定义任务 / Example: Create custom task */
    /*
    TSK_INIT_PARAM_S param = {0};
    param.pfnTaskEntry = (TSK_ENTRY_FUNC)my_task;
    param.usTaskPrio = 14;
    param.pcName = "my_task";
    param.uwStackSize = 0x800;
    param.usResved = LOS_TASK_STATUS_DETACHED;

    UINT32 tid;
    LOS_TaskCreate(&tid, &param);
    */
}
