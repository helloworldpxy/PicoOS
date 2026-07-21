/**
 * PicoOS - SIO FIFO 核间通信实现 / SIO FIFO Inter-core Communication Implementation
 *
 * 版本/Version: v0.1
 * 开发者/Developer: helloworldpxy
 * 许可证/License: MIT
 */

#include "rp2350.h"
#include "rp2350_sio.h"

void sio_fifo_init(void) {
    /* 清空接收缓冲区 / Flush stale data from RX FIFO */
    while (*(volatile uint32_t *)SIO_FIFO_ST & SIO_FIFO_ST_VLD) {
        (void)*(volatile uint32_t *)SIO_FIFO_RD;
    }
}

int sio_get_core_id(void) {
    return *(volatile uint32_t *)SIO_CPUID & 0x1;
}

int sio_fifo_can_send(void) {
    return (*(volatile uint32_t *)SIO_FIFO_ST & SIO_FIFO_ST_RDY) != 0;
}

void sio_fifo_send(uint32_t data) {
    /* 等待 TX FIFO 有空间 / Wait until TX FIFO has space */
    while (!sio_fifo_can_send()) {}
    *(volatile uint32_t *)SIO_FIFO_WR = data;
}

int sio_fifo_can_recv(void) {
    return (*(volatile uint32_t *)SIO_FIFO_ST & SIO_FIFO_ST_VLD) != 0;
}

uint32_t sio_fifo_recv(void) {
    while (!sio_fifo_can_recv()) {}
    return *(volatile uint32_t *)SIO_FIFO_RD;
}

void sio_doorbell_set(int num) {
    *(volatile uint32_t *)SIO_DOORBELL_OUT_SET = (1u << num);
}

void sio_doorbell_clear(int num) {
    *(volatile uint32_t *)SIO_DOORBELL_OUT_CLR = (1u << num);
}
