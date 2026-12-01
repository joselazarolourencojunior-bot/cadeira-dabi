TARGET = teste_placa
CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
CFLAGS = -mcpu=cortex-m3 -mthumb -Os -Wall -Wextra -ffunction-sections -fdata-sections -ffreestanding -fno-tree-loop-distribute-patterns
LDFLAGS = -T stm32f103c8.ld -nostdlib -Wl,--gc-sections

all: $(TARGET).hex $(TARGET).bin

$(TARGET).elf: main.c startup.c stm32f103c8.ld
	$(CC) $(CFLAGS) main.c startup.c $(LDFLAGS) -o $@
	arm-none-eabi-size $@

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex --strip-all $< $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -f $(TARGET).elf $(TARGET).hex $(TARGET).bin
