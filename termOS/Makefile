AS      = nasm
CC      = i686-elf-gcc
LD      = i686-elf-ld

ASFLAGS = -f elf32
CFLAGS  = -std=gnu11 -ffreestanding -O2 -Wall -Wextra -m32 \
          -fno-pic -fno-stack-protector -fno-builtin -nostdlib -nostartfiles
LDFLAGS = -T linker.ld -nostdlib

BUILD   := build
ISO     := termos.iso

SRCS_C  := kernel/kernel.c kernel/vga.c kernel/keyboard.c kernel/shell.c kernel/ports.c kernel/quit.c
SRCS_S  := kernel/boot.s
OBJS    := $(patsubst %.c,$(BUILD)/%.o,$(SRCS_C)) $(patsubst %.s,$(BUILD)/%.o,$(SRCS_S))
KERNEL  := $(BUILD)/kernel.elf

.PHONY: all clean run iso

all: $(KERNEL)

$(BUILD):
	mkdir -p $(BUILD)/kernel
	mkdir -p $(BUILD)/boot

$(BUILD)/%.o: %.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: %.s | $(BUILD)
	$(AS) $(ASFLAGS) $< -o $@

$(KERNEL): $(OBJS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

iso: all
	mkdir -p $(BUILD)/isodir/boot/grub
	cp $(KERNEL) $(BUILD)/isodir/boot/kernel.elf
	cp boot/grub.cfg $(BUILD)/isodir/boot/grub/grub.cfg
	grub-mkrescue -o $(ISO) $(BUILD)/isodir

run: iso
	qemu-system-i386 -cdrom $(ISO)

# quick-run without ISO (QEMU can boot ELF directly)
run-elf: all
	qemu-system-i386 -kernel $(KERNEL)

clean:
	rm -rf $(BUILD) $(ISO)
