CC ?= gcc
CFLAGS := -m32 -ffreestanding -fno-pie -fno-stack-protector -fno-asynchronous-unwind-tables -fno-unwind-tables -O2 -Wall -Wextra -std=c11
LDFLAGS := -m32 -ffreestanding -nostdlib -no-pie -Wl,--build-id=none -T linker.ld -o

SRC_C := \
    kernel/kernel.c \
    drivers/keyboard.c \
    drivers/keymap.c \
    tty/terminal.c \
    libc/stdio.c

OBJ_C := $(SRC_C:.c=.o)
OBJ_ASM := boot/boot.o
OBJ := $(OBJ_ASM) $(OBJ_C)

KERNEL := kernel.bin
ISO_DIR := iso
ISO_IMAGE := mini_os.iso

.PHONY: all clean run iso

all: $(KERNEL)

$(KERNEL): $(OBJ) linker.ld
	$(CC) $(LDFLAGS) $@ $(OBJ)

boot/boot.o: boot/boot.S
	$(CC) -m32 -c $< -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

iso: $(KERNEL)
	mkdir -p $(ISO_DIR)/boot/grub
	cp $(KERNEL) $(ISO_DIR)/boot/kernel.bin
	grub-mkrescue -o $(ISO_IMAGE) $(ISO_DIR)

run: iso
	qemu-system-i386 -cdrom $(ISO_IMAGE)

clean:
	rm -f $(OBJ) $(KERNEL) $(ISO_IMAGE)
