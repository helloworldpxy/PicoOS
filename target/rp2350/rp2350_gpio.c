/**
 * PicoOS - GPIO 驱动 / GPIO Driver
 *
 * 版本/Version: v0.1
 * 开发者/Developer: helloworldpxy
 * 许可证/License: MIT
 *
 * RP2350 的 GPIO 通过 SIO (Single-cycle I/O) 块访问。
 * RP2350 GPIOs are accessed through the SIO (Single-cycle I/O) block.
 */

#include "rp2350.h"

/**
 * 初始化 GPIO 为输出模式 / Initialize GPIO as output
 * @param pin GPIO 编号 (0-29) / GPIO pin number (0-29)
 */
void gpio_init_output(uint32_t pin) {
    /* 设置引脚复用为 SIO (GPIO) / Set pin mux to SIO (GPIO) */
    volatile uint32_t *io_mux = (volatile uint32_t *)IO_MUX_BASE;
    io_mux[pin] = IO_MUX_FUNC_SIO;

    /* 设置为输出 / Set as output */
    *(volatile uint32_t *)SIO_GPIO_OE_SET = (1u << pin);
}

/**
 * 设置 GPIO 输出高电平 / Set GPIO output high
 * @param pin GPIO 编号 / GPIO pin number
 */
void gpio_set_high(uint32_t pin) {
    *(volatile uint32_t *)SIO_GPIO_OUT_SET = (1u << pin);
}

/**
 * 设置 GPIO 输出低电平 / Set GPIO output low
 * @param pin GPIO 编号 / GPIO pin number
 */
void gpio_set_low(uint32_t pin) {
    *(volatile uint32_t *)SIO_GPIO_OUT_CLR = (1u << pin);
}

/**
 * 翻转 GPIO 输出 / Toggle GPIO output
 * @param pin GPIO 编号 / GPIO pin number
 */
void gpio_toggle(uint32_t pin) {
    *(volatile uint32_t *)(SIO_BASE + 0x1C) = (1u << pin);
}

/**
 * 读取 GPIO 输入 / Read GPIO input
 * @param pin GPIO 编号 / GPIO pin number
 * @return 0=低电平, 1=高电平 / 0=low, 1=high
 */
uint32_t gpio_read(uint32_t pin) {
    return (*(volatile uint32_t *)SIO_GPIO_IN >> pin) & 1u;
}
