/**
 * PicoOS - lwIP 与 LiteOS-M 适配层 / lwIP ↔ LiteOS-M Adaptation Layer
 *
 * 版本/Version: v0.1
 * 开发者/Developer: helloworldpxy
 * 许可证/License: MIT
 *
 * 本文件将 lwIP 的系统抽象层映射到 LiteOS-M 的 IPC 原语。
 * This file maps lwIP's system abstraction layer to LiteOS-M IPC primitives.
 */

#include <lwip/sys.h>
#include <lwip/debug.h>
#include "los_task.h"
#include "los_queue.h"
#include "los_sem.h"
#include "los_mux.h"
#include "los_config.h"

/**
 * 创建 lwIP 线程 / Create lwIP thread
 * lwIP 调用此函数创建内部线程（如 tcpip_thread）
 */
sys_thread_t sys_thread_new(const char *name, lwip_thread_fn thread, void *arg,
                              int stackSize, int prio) {
    UINT32 taskID = LOS_ERRNO_TSK_ID_INVALID;
    UINT32 ret;
    TSK_INIT_PARAM_S task = {0};

    if (name == NULL || (strlen(name) == 0)) {
        LWIP_DEBUGF(SYS_DEBUG, ("sys_thread_new: name is null"));
        return -1;
    }

    task.pfnTaskEntry = (TSK_ENTRY_FUNC)thread;
    task.uwStackSize = stackSize;
    task.pcName = (char *)name;
    task.usTaskPrio = prio;
    task.uwArg = (UINTPTR)arg;
    task.usResved = LOS_TASK_STATUS_DETACHED;

    ret = LOS_TaskCreate(&taskID, &task);
    if (ret != LOS_OK) {
        LWIP_DEBUGF(SYS_DEBUG, ("sys_thread_new: LOS_TaskCreate error %u\n", ret));
        return -1;
    }

    return taskID;
}

/**
 * 创建互斥锁 / Create mutex
 */
sys_mutex_t sys_mutex_new(sys_mutex_val_t *val) {
    UINT32 mutex = 0;
    UINT32 ret = LOS_MuxCreate(&mutex);
    if (ret != LOS_OK) {
        *val = 0;
        return NULL;
    }
    *val = 1;
    return (sys_mutex_t)mutex;
}

/**
 * 获取互斥锁 / Lock mutex
 */
void sys_mutex_lock(sys_mutex_t mutex) {
    LOS_MuxPend((MUX_HANDLE_T)mutex, LOS_WAIT_FOREVER);
}

/**
 * 释放互斥锁 / Unlock mutex
 */
void sys_mutex_unlock(sys_mutex_t mutex) {
    LOS_MuxPost((MUX_HANDLE_T)mutex);
}

/**
 * 删除互斥锁 / Delete mutex
 */
void sys_mutex_free(sys_mutex_t mutex) {
    LOS_MuxDelete((MUX_HANDLE_T)mutex);
}

/**
 * 创建信号量 / Create semaphore
 */
sys_sem_t sys_sem_new(sys_sem_val_t count) {
    UINT32 sem = 0;
    UINT32 ret = LOS_SemCreate(count, &sem);
    if (ret != LOS_OK) {
        return NULL;
    }
    return (sys_sem_t)sem;
}

/**
 * 信号量通知（释放）/ Signal semaphore (post)
 */
void sys_sem_signal(sys_sem_t sem) {
    LOS_SemPost((SEM_HANDLE_T)sem);
}

/**
 * 等待信号量 / Wait on semaphore
 */
err_t sys_sem_wait(sys_sem_t sem, u32_t timeout) {
    UINT32 ticks;
    if (timeout == 0) {
        ticks = LOS_WAIT_FOREVER;
    } else {
        ticks = timeout / (1000 / LOSCFG_BASE_CORE_TICK_PER_SECOND);
    }
    return LOS_SemPend((SEM_HANDLE_T)sem, ticks);
}

/**
 * 删除信号量 / Delete semaphore
 */
void sys_sem_free(sys_sem_t sem) {
    LOS_SemDelete((SEM_HANDLE_T)sem);
}

/**
 * 创建消息队列 / Create message box
 */
sys_mbox_t sys_mbox_new(int size) {
    UINT32 mbox = 0;
    UINT32 ret = LOS_QueueCreate("lwip", size, &mbox, 0, 0);
    if (ret != LOS_OK) {
        return NULL;
    }
    return (sys_mbox_t)mbox;
}

/**
 * 向消息队列投递消息 / Post message to mbox
 */
err_t sys_mbox_trypost(sys_mbox_t mbox, void *msg) {
    return LOS_QueueWrite((QUEUE_HANDLE_T)mbox, msg, sizeof(void *), 0);
}

/**
 * 从消息队列取消息 / Fetch message from mbox
 */
err_t sys_mbox_fetch(sys_mbox_t mbox, void **msg, u32_t timeout) {
    UINT32 ticks;
    UINT32 readSize = sizeof(void *);

    if (timeout == 0) {
        ticks = LOS_WAIT_FOREVER;
    } else {
        ticks = timeout / (1000 / LOSCFG_BASE_CORE_TICK_PER_SECOND);
    }

    return LOS_QueueRead((QUEUE_HANDLE_T)mbox, msg, &readSize, ticks);
}

/**
 * 删除消息队列 / Delete mbox
 */
void sys_mbox_free(sys_mbox_t mbox) {
    LOS_QueueDelete((QUEUE_HANDLE_T)mbox);
}

/**
 * 获取系统时间（毫秒）/ Get system time in milliseconds
 */
u32_t sys_jiffies(void) {
    return (u32_t)LOS_TickCountGet();
}

u32_t sys_now(void) {
    return (u32_t)(LOS_TickCountGet() * (1000 / LOSCFG_BASE_CORE_TICK_PER_SECOND));
}
