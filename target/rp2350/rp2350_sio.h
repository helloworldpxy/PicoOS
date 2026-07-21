/**
 * PicoOS - SIO FIFO 核间通信驱动 / SIO FIFO Inter-core Communication Driver
 *
 * 版本/Version: v0.1
 * 开发者/Developer: helloworldpxy
 * 许可证/License: MIT
 *
 * RP2350 的 SIO FIFO 提供 32 位宽、4 深度的核间通信通道。
 * RP2350 SIO FIFO provides 32-bit wide, 4-deep inter-core communication channels.
 *
 * 通信模型 / Communication Model:
 *   - Core 0 → Core 1: 写入 SIO_FIFO_WR，Core 1 从 SIO_FIFO_RD 读取
 *   - Core 1 → Core 0: 反向操作
 *   - 每个方向有独立的 FIFO
 */

#ifndef _RP2350_SIO_H
#define _RP2350_SIO_H

#include <stdint.h>

/**
 * 初始化 SIO FIFO / Initialize SIO FIFO
 * 清空接收缓冲区 / Flush receive buffer
 */
void sio_fifo_init(void);

/**
 * 获取当前核心 ID / Get current core ID
 * @return 0 = Core 0, 1 = Core 1
 */
int sio_get_core_id(void);

/**
 * 检查是否可以发送 / Check if can send
 * @return 1=可发送, 0=FIFO 满 / 1=can send, 0=FIFO full
 */
int sio_fifo_can_send(void);

/**
 * 发送 32 位数据（阻塞）/ Send 32-bit data (blocking)
 * @param data 要发送的数据 / Data to send
 */
void sio_fifo_send(uint32_t data);

/**
 * 检查是否可以接收 / Check if can receive
 * @return 1=有数据, 0=FIFO 空 / 1=data available, 0=FIFO empty
 */
int sio_fifo_can_recv(void);

/**
 * 接收 32 位数据（阻塞）/ Receive 32-bit data (blocking)
 * @return 接收到的数据 / Received data
 */
uint32_t sio_fifo_recv(void);

/**
 * 设置 doorbell / Set doorbell
 * @param num doorbell 编号 (0-15) / doorbell number
 */
void sio_doorbell_set(int num);

/**
 * 清除 doorbell / Clear doorbell
 * @param num doorbell 编号 / doorbell number
 */
void sio_doorbell_clear(int num);

#endif /* _RP2350_SIO_H */
