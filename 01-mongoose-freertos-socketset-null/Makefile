CC      = arm-none-eabi-gcc
OBJDUMP = arm-none-eabi-objdump
SIZE    = arm-none-eabi-size

BUILD   = build
TARGET  = $(BUILD)/firmware.elf

FREERTOS_DIR = FreeRTOS-Kernel
TCP_DIR      = FreeRTOS-Plus-TCP
MG_DIR       = mongoose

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
    $(wildcard $(TCP_DIR)/source/*.c) \
    $(TCP_DIR)/source/portable/BufferManagement/BufferAllocation_2.c

OBJS = $(patsubst %,$(BUILD)/%.o,$(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -o $@
	$(SIZE) $@

$(BUILD)/%.c.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.s.o: %.s
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD)

.PHONY: all clean

