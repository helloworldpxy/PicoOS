# Makefile - QEMU mps2-an505 最小化测试
# Makefile for QEMU mps2-an505 minimal test

CC = arm-none-eabi-gcc
AS = arm-none-eabi-as
LD = arm-none-eabi-ld
OBJCOPY = arm-none-eabi-objcopy
OBJDUMP = arm-none-eabi-objdump

# 编译参数 - Cortex-M33, Thumb 模式
# 同时兼容 QEMU mps2-an505 和 RP2350
CFLAGS = -mcpu=cortex-m33 -mthumb -Os -g \
         -Wall -Wextra -ffunction-sections -fdata-sections \
         -ffreestanding -nostdlib -std=c11

LDFLAGS = -T link.ld -nostdlib -Wl,--gc-sections -Wl,-Map=output.map

TARGET = test_qemu

SRCS = main.c startup.S
OBJS = $(SRCS:.c=.o)
OBJS += $(SRCS:.S=.o)

all: $(TARGET).elf $(TARGET).bin $(TARGET).hex

$(TARGET).elf: $(SRCS) link.ld
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ main.c startup.S

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

# QEMU 运行 (semihosting 模式用于 printf 输出)
run: $(TARGET).elf
	qemu-system-arm -M mps2-an505 -kernel $< \
		-nographic -semihosting \
		-d guest_errors 2>&1

# QEMU 运行 (无 semihosting, UART 输出到终端)
run-uart: $(TARGET).elf
	qemu-system-arm -M mps2-an505 -kernel $< \
		-serial stdio -display none

# 反汇编查看
disasm: $(TARGET).elf
	$(OBJDUMP) -d -S $< > $(TARGET).dis

# 检查 ELF 布局
info: $(TARGET).elf
	$(OBJDUMP) -h $<
	@echo "==="
	arm-none-eabi-nm $< | sort | head -20

clean:
	rm -f *.o *.elf *.bin *.hex *.map *.dis

.PHONY: all run run-uart disasm info clean
