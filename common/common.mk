# Shared build rules. Each example sets TARGET and MODULES, then includes this file.

COMMON   := ../common
CC        = arm-none-eabi-gcc
OBJCOPY   = arm-none-eabi-objcopy
SIZE      = arm-none-eabi-size

# The Cortex-M3 only executes Thumb instructions, hence -mthumb.
CPUFLAGS  = -mcpu=cortex-m3 -mthumb
CFLAGS    = $(CPUFLAGS) -std=gnu11 -O0 -g -ffreestanding -Wall -Wextra -I$(COMMON)
# -nostdlib: no C library or default startup files; startup code comes from common/.
LDFLAGS   = $(CPUFLAGS) -nostdlib -T $(COMMON)/lpc1768.ld -Wl,-Map=$(TARGET).map

VPATH     = $(COMMON)
OBJS      = main.o startup_lpc1768.o $(MODULES:.c=.o)

all: $(TARGET).bin

%.o: %.c
	$(CC) -c $(CFLAGS) $< -o $@

$(TARGET).elf: $(OBJS) $(COMMON)/lpc1768.ld
	$(CC) $(LDFLAGS) $(OBJS) -o $@
	$(SIZE) $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

clean:
	$(RM) *.o *.elf *.map *.bin

.PHONY: all clean
