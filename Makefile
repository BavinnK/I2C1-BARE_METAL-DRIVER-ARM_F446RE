################################################################################
# Target and Sources
################################################################################
TARGET = bare_metal_blinky
SOURCES = main.c system_stm32f4xx.c startup_stm32f446retx.s

################################################################################
# Toolchain
################################################################################
CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy

################################################################################
# Compilation Flags
################################################################################
CPU = -mcpu=cortex-m4
FPU = -mfpu=fpv4-sp-d16 -mfloat-abi=hard
MCU = $(CPU) $(FPU) -mthumb
CFLAGS = $(MCU) -g -O0 -Wall -Wextra -Iinc -Icmsis_core -DSTM32F446xx -c
LDSCRIPT = STM32F446RETX_FLASH.ld
LDFLAGS = $(MCU) -T $(LDSCRIPT) -Wl,-Map=$(TARGET).map,--cref -Wl,--gc-sections

################################################################################
# Build Rules
################################################################################
OBJECTS = $(SOURCES:.c=.o)
OBJECTS := $(OBJECTS:.s=.o)

all: $(TARGET).bin

# Rule to build .o files from .c files
%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

# Rule to build .o files from .s assembly files
%.o: %.s
	$(CC) $(CFLAGS) $< -o $@

# Rule to link the .o files into a .elf file
$(TARGET).elf: $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@

# Rule to convert the .elf file to a .bin file for flashing
$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -f *.o *.elf *.bin *.map