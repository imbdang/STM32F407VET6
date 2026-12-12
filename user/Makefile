TARGET  := app
BUILD   := build
SRCS    := startup.c main.c

PREFIX  := arm-none-eabi-
CC      := $(PREFIX)gcc
OBJCOPY := $(PREFIX)objcopy
SIZE    := $(PREFIX)size

CPU     := -mcpu=cortex-m4 -mthumb -mfloat-abi=soft
CFLAGS  := $(CPU) -std=gnu11 -Og -g3 -Wall -Wextra -ffunction-sections -fdata-sections -MMD -MP
LDFLAGS := $(CPU) -nostartfiles --specs=nano.specs -T linker.ld -Wl,--gc-sections -Wl,-Map=$(BUILD)/$(TARGET).map

OBJS    := $(SRCS:%.c=$(BUILD)/%.o)
ELF     := $(BUILD)/$(TARGET).elf
HEX     := $(BUILD)/$(TARGET).hex

.PHONY: all flash clean

all: $(HEX)

$(BUILD)/%.o: %.c Makefile | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(ELF): $(OBJS) linker.ld
	$(CC) $(LDFLAGS) $(OBJS) -o $@
	$(SIZE) $@

$(HEX): $(ELF)
	$(OBJCOPY) -O ihex $< $@

$(BUILD):
	mkdir -p $@

flash: $(HEX)
	printf 'loadfile $(HEX)\nr\ng\nq\n' > $(BUILD)/flash.jlink
	JLinkExe -device STM32F407VE -if SWD -speed 4000 -autoconnect 1 -ExitOnError 1 -NoGui 1 -CommandFile $(BUILD)/flash.jlink

clean:
	rm -rf $(BUILD)

-include $(OBJS:.o=.d)
