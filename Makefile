# PicoOS Makefile
#
# 版本/Version: v0.1
# 开发者/Developer: helloworldpxy
# 许可证/License: MIT
#
# 用法/Usage:
#   make           - 完整构建 / Full build
#   make compile   - 仅编译 / Compile only
#   make clean     - 清理 / Clean
#   make info      - 显示信息 / Show info

# ========================================================================
#  工具链配置 / Toolchain Configuration
# ========================================================================

PREFIX  = arm-none-eabi-
CC      = $(PREFIX)gcc
AS      = $(PREFIX)gcc -x assembler-with-cpp
LD      = $(PREFIX)gcc
OBJCOPY = $(PREFIX)objcopy
SIZE    = $(PREFIX)size

# ========================================================================
#  项目配置 / Project Configuration
# ========================================================================

TARGET  = picosis
BUILD   = build

# 源码目录 / Source directories
BSP_DIR     = target/rp2350
KERNEL_DIR  = kernel/liteos_m
LITEOS_ARCH = $(KERNEL_DIR)/arch/arm/cortex-m33/gcc/NTZ

# ========================================================================
#  编译选项 / Compiler Options
# ========================================================================

# CPU 配置 / CPU configuration
CPU     = -mcpu=cortex-m33
FPU     = -mfpu=fpv5-d16
FLOAT   = -mfloat-abi=hard
MCU     = $(CPU) -mthumb $(FPU) $(FLOAT)

# C 编译选项 / C compiler flags
CFLAGS  = $(MCU)
CFLAGS += -Os -g -Wall -Wextra
CFLAGS += -ffunction-sections -fdata-sections
CFLAGS += -fno-common -fno-builtin
CFLAGS += -std=gnu11
CFLAGS += -include $(KERNEL_DIR)/utils/cmsis.h

# 头文件路径 / Include paths
CFLAGS += -I$(BSP_DIR)
CFLAGS += -I$(KERNEL_DIR)/kernel/include
CFLAGS += -I$(KERNEL_DIR)/arch/include
CFLAGS += -I$(KERNEL_DIR)/arch/arm/include
CFLAGS += -I$(LITEOS_ARCH)
CFLAGS += -I$(KERNEL_DIR)/utils
CFLAGS += -I$(KERNEL_DIR)/utils/internal
CFLAGS += -I$(KERNEL_DIR)/components/backtrace
CFLAGS += -I$(KERNEL_DIR)/components/cpup
CFLAGS += -I$(KERNEL_DIR)/components/lms
CFLAGS += -I$(KERNEL_DIR)/components/lmk
CFLAGS += -I$(KERNEL_DIR)/components/signal
CFLAGS += -I$(KERNEL_DIR)/components/trace
CFLAGS += -I$(KERNEL_DIR)/components/dynlink
CFLAGS += -I$(KERNEL_DIR)/components/power
CFLAGS += -I$(KERNEL_DIR)/components/exchook
CFLAGS += -I$(KERNEL_DIR)/components/shell/include
CFLAGS += -I$(KERNEL_DIR)/kal/cmsis
CFLAGS += -I$(KERNEL_DIR)/kal/posix/include
CFLAGS += -I$(KERNEL_DIR)/kal/libc
CFLAGS += -I$(KERNEL_DIR)/arch/arm/common
CFLAGS += -I/home/helloworld/下载/Pico2W/pico-sdk/src/common/pico_binary_info/include
CFLAGS += -I/home/helloworld/下载/Pico2W/pico-sdk/src/rp2_common/hardware_base/include
CFLAGS += -I/home/helloworld/下载/Pico2W/pico-sdk/src/rp2_common/hardware_gpio/include
CFLAGS += -I/home/helloworld/下载/Pico2W/pico-sdk/src/rp2_common/hardware_uart/include
CFLAGS += -I/home/helloworld/下载/Pico2W/pico-sdk/src/boards/include/boards

# 宏定义 / Macro definitions
CFLAGS += -DLOSCFG_ARCH_ARM
CFLAGS += -DLOSCFG_ARCH_ARM_CORTEX_M33
CFLAGS += -DTARGET_RP2350
CFLAGS += -DPICO_OS_VERSION=\"0.1.0\"

# ASM 编译选项 / Assembler flags
ASFLAGS = $(MCU) -Wall

# 链接选项 / Linker flags
LDFLAGS = $(MCU)
LDFLAGS += -T$(BSP_DIR)/rp2350.ld
LDFLAGS += -Wl,--gc-sections
LDFLAGS += -Wl,-Map=$(BUILD)/$(TARGET).map
LDFLAGS += --specs=nosys.specs --specs=nano.specs
LDFLAGS += -lc -lm -lnosys

# ========================================================================
#  源文件 / Source Files
# ========================================================================

# BSP 源文件 / BSP source files
BSP_C_SRCS  = $(BSP_DIR)/rp2350_clock.c
BSP_C_SRCS += $(BSP_DIR)/rp2350_uart.c
BSP_C_SRCS += $(BSP_DIR)/rp2350_gpio.c
BSP_C_SRCS += $(BSP_DIR)/rp2350_sio.c
BSP_C_SRCS += $(BSP_DIR)/main.c
BSP_C_SRCS += kernel/adapter/stubs.c

# 启动汇编 / Startup assembly
ASM_SRCS = $(BSP_DIR)/rp2350_startup.s

# LiteOS-M 内核源文件（如果存在）/ LiteOS-M kernel sources (if present)
KERNEL_C_SRCS =
KERNEL_ASM_SRCS =

# 检查内核源码是否存在 / Check if kernel source exists
ifneq ($(wildcard $(KERNEL_DIR)/kernel/src/los_init.c),)
    KERNEL_C_SRCS += $(KERNEL_DIR)/kernel/src/los_init.c
    KERNEL_C_SRCS += $(KERNEL_DIR)/kernel/src/los_task.c
    KERNEL_C_SRCS += $(KERNEL_DIR)/kernel/src/los_sched.c
    KERNEL_C_SRCS += $(KERNEL_DIR)/kernel/src/los_sem.c
    KERNEL_C_SRCS += $(KERNEL_DIR)/kernel/src/los_mux.c
    KERNEL_C_SRCS += $(KERNEL_DIR)/kernel/src/los_queue.c
    KERNEL_C_SRCS += $(KERNEL_DIR)/kernel/src/los_event.c
    KERNEL_C_SRCS += $(KERNEL_DIR)/kernel/src/los_swtmr.c
    KERNEL_C_SRCS += $(KERNEL_DIR)/kernel/src/los_tick.c
    KERNEL_C_SRCS += $(KERNEL_DIR)/kernel/src/los_sortlink.c
    KERNEL_C_SRCS += $(KERNEL_DIR)/kernel/src/mm/los_memory.c
    KERNEL_C_SRCS += $(KERNEL_DIR)/kernel/src/mm/los_membox.c
    KERNEL_C_SRCS += $(LITEOS_ARCH)/los_context.c
    KERNEL_C_SRCS += $(LITEOS_ARCH)/los_interrupt.c
    KERNEL_C_SRCS += $(LITEOS_ARCH)/los_timer.c
    KERNEL_ASM_SRCS += $(LITEOS_ARCH)/los_dispatch.S
    KERNEL_ASM_SRCS += $(LITEOS_ARCH)/los_exc.S
endif

# 所有源文件 / All source files
C_SRCS   = $(BSP_C_SRCS) $(KERNEL_C_SRCS)
ASM_SRCS += $(KERNEL_ASM_SRCS)

# 源文件搜索路径（用于 make 查找 .c/.s 文件）/ Source search paths
VPATH = $(BSP_DIR) $(LITEOS_ARCH) kernel/adapter
ifneq ($(wildcard $(KERNEL_DIR)/kernel/src/los_init.c),)
    VPATH += $(KERNEL_DIR)/kernel/src
    VPATH += $(KERNEL_DIR)/kernel/src/mm
endif

# 汇编文件搜索路径 / Assembly source search paths
VPATH_AS = $(BSP_DIR) $(LITEOS_ARCH)

# ========================================================================
#  目标文件 / Object Files
# ========================================================================

C_OBJS   = $(addprefix $(BUILD)/, $(notdir $(C_SRCS:.c=.o)))
# 处理 .s 和 .S 文件，都替换为 .o
ASM_OBJS_TMP = $(notdir $(ASM_SRCS))
ASM_OBJS_TMP := $(ASM_OBJS_TMP:.s=.o)
ASM_OBJS_TMP := $(ASM_OBJS_TMP:.S=.o)
ASM_OBJS = $(addprefix $(BUILD)/, $(ASM_OBJS_TMP))
OBJS     = $(C_OBJS) $(ASM_OBJS)

# ========================================================================
#  构建规则 / Build Rules
# ========================================================================

.PHONY: all compile clean info

all: $(BUILD)/$(TARGET).uf2
	@echo ""
	@echo "========================================"
	@echo "  Build complete! / 构建完成!"
	@echo "  Output: $(BUILD)/$(TARGET).uf2"
	@echo "========================================"
	@$(SIZE) $(BUILD)/$(TARGET).elf

compile: $(BUILD)/$(TARGET).elf

# UF2 生成（需要 picotool）/ UF2 generation (requires picotool)
$(BUILD)/$(TARGET).uf2: $(BUILD)/$(TARGET).bin
	@echo "[UF2] $@"
	@if command -v picotool >/dev/null 2>&1; then \
		picotool uf2 convert -f 0x18d242f0 $< -o $@; \
	else \
		echo "Warning: picotool not found, skipping UF2 generation"; \
		echo "  Install: https://github.com/raspberrypi/picotool"; \
	fi

# 二进制文件 / Binary file
$(BUILD)/$(TARGET).bin: $(BUILD)/$(TARGET).elf
	@echo "[BIN] $@"
	@$(OBJCOPY) -O binary $< $@

# ELF 链接 / ELF linking
$(BUILD)/$(TARGET).elf: $(OBJS)
	@echo "[LD]  $@"
	@$(LD) $(OBJS) $(LDFLAGS) -o $@

# C 文件编译 / C file compilation
$(BUILD)/%.o: %.c | $(BUILD)
	@echo "[CC]  $<"
	@$(CC) $(CFLAGS) -c $< -o $@

# ASM 文件编译 / Assembly file compilation
$(BUILD)/%.o: %.s | $(BUILD)
	@echo "[AS]  $<"
	@$(AS) $(ASFLAGS) -c $< -o $@

$(BUILD)/%.o: %.S | $(BUILD)
	@echo "[AS]  $<"
	@$(AS) $(ASFLAGS) -c $< -o $@

# 创建构建目录 / Create build directory
$(BUILD):
	@mkdir -p $@

# ========================================================================
#  清理 / Clean
# ========================================================================

clean:
	@echo "[CLEAN] Removing build directory..."
	@rm -rf $(BUILD)

# ========================================================================
#  信息 / Info
# ========================================================================

info:
	@echo "PicoOS v0.1 Build Information"
	@echo "============================="
	@echo "Target:  $(TARGET)"
	@echo "CPU:     Cortex-M33 @ 150MHz"
	@echo "Compiler: $(CC)"
	@echo "BSP:     $(BSP_DIR)"
	@echo "Kernel:  $(KERNEL_DIR)"
	@echo "Sources: $(words $(C_SRCS)) C files, $(words $(ASM_SRCS)) ASM files"
	@echo "Objects: $(words $(OBJS)) files"
