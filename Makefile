SHELL := /bin/bash
.DEFAULT_GOAL := img

CC := clang
LD := lld-link

BUILD_DIR := build
EFI_SRC := src/efi_main.c
EFI_OBJ := $(BUILD_DIR)/efi_main.obj
EFI_BIN := $(BUILD_DIR)/BOOTX64.EFI
KERNEL_ELF := $(BUILD_DIR)/kernel.elf
IMG_OUT := vm/AP/AP.img
IMG_SIZE := 64M
MAKE_IMG_SCRIPT := ./scripts/mkapimg.sh

EFI_CFLAGS := \
	--target=x86_64-unknown-windows \
	-ffreestanding \
	-fno-stack-protector \
	-fshort-wchar \
	-mno-red-zone \
	-Wall \
	-Wextra

EFI_LDFLAGS := \
	-subsystem:efi_application \
	-entry:efi_main \
	-nodefaultlib

.PHONY: all efi img clean

all: img

efi: $(EFI_BIN)

$(EFI_OBJ): $(EFI_SRC) | $(BUILD_DIR)
	$(CC) $(EFI_CFLAGS) -c $< -o $@ -Iinclude/

$(EFI_BIN): $(EFI_OBJ)
	$(LD) $(EFI_LDFLAGS) -out:$@ $<

img: $(EFI_BIN) $(MAKE_IMG_SCRIPT)
	@if [ -f "$(KERNEL_ELF)" ]; then \
		$(MAKE_IMG_SCRIPT) $(EFI_BIN) $(KERNEL_ELF) $(IMG_SIZE); \
	else \
		$(MAKE_IMG_SCRIPT) $(EFI_BIN) "" $(IMG_SIZE); \
	fi

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR) $(IMG_OUT)
