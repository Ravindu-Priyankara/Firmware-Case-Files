CC      = arm-none-eabi-gcc
OBJDUMP = arm-none-eabi-objdump
SIZE    = arm-none-eabi-size

BUILD   = build
TARGET  = $(BUILD)/firmware.elf

FREERTOS_DIR = FreeRTOS-Kernel
TCP_DIR      = FreeRTOS-Plus-TCP
MG_DIR       = mongoose

MG_REF              ?= 3322a119eb924ef7f6ee602053039853ed112174
FREERTOS_KERNEL_REF ?= main
FREERTOS_TCP_REF    ?= main

CFLAGS  = -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=softfp -mthumb -O0 -g3 \
          -ffunction-sections -fdata-sections \
          -Wall -Wextra \
          -I. \
          -I$(FREERTOS_DIR)/include \
          -I$(FREERTOS_DIR)/portable/GCC/ARM_CM4F \
          -I$(TCP_DIR)/source/include \
          -I$(TCP_DIR)/source/portable/Compiler/GCC \
          -I$(MG_DIR)

LDFLAGS = -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=softfp -mthumb \
          -T linker.ld \
          -nostartfiles -specs=nosys.specs \
          -Wl,--gc-sections,-Map=$(BUILD)/firmware.map

TCP_SRCS = $(wildcard $(TCP_DIR)/source/*.c)

SRCS = \
    startup.s \
    main.c \
    netif_renode.c \
    $(MG_DIR)/mongoose.c \
    $(FREERTOS_DIR)/tasks.c \
    $(FREERTOS_DIR)/queue.c \
    $(FREERTOS_DIR)/list.c \
    $(FREERTOS_DIR)/timers.c \
    $(FREERTOS_DIR)/event_groups.c \
    $(FREERTOS_DIR)/portable/GCC/ARM_CM4F/port.c \
    $(FREERTOS_DIR)/portable/MemMang/heap_4.c \
    $(TCP_SRCS) \
    $(TCP_DIR)/source/portable/BufferManagement/BufferAllocation_2.c

OBJS = $(patsubst %,$(BUILD)/%.o,$(SRCS))

all: $(TARGET)

deps:
	@if [ ! -d $(MG_DIR)/.git ]; then \
		git clone https://github.com/cesanta/mongoose.git $(MG_DIR) && \
		git -C $(MG_DIR) checkout $(MG_REF); \
	fi
	@if [ ! -d $(FREERTOS_DIR)/.git ]; then \
		git clone https://github.com/FreeRTOS/FreeRTOS-Kernel.git $(FREERTOS_DIR) && \
		git -C $(FREERTOS_DIR) checkout $(FREERTOS_KERNEL_REF); \
	fi
	@if [ ! -d $(TCP_DIR)/.git ]; then \
		git clone https://github.com/FreeRTOS/FreeRTOS-Plus-TCP.git $(TCP_DIR) && \
		git -C $(TCP_DIR) checkout $(FREERTOS_TCP_REF); \
	fi

$(TARGET):
	@$(MAKE) --no-print-directory _build

_build: $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -o $(TARGET)
	$(SIZE) $(TARGET)

$(BUILD)/%.c.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.s.o: %.s
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD)

.PHONY: all deps _build clean