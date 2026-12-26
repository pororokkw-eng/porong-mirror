CC := gcc

CFLAGS_COMMON  := -Wall -Wextra
CFLAGS_DEBUG   := -O0 -g3
CFLAGS_SANITIZ := -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all
CFLAGS_INCLUDE := -Iinclude

ARCH   ?= $(shell uname -m)
OUTDIR ?= out

LINUX_TARGET_DIR := $(OUTDIR)/linux/$(ARCH)

.PHONY: all-linux tests-linux tools todo clean-linux

all-linux: tools tests-linux

tests-linux:
	mkdir -p $(LINUX_TARGET_DIR)/obj/

tools:
	mkdir -p $(LINUX_TARGET_DIR)/bin/
	$(CC) $(CFLAGS_COMMON) $(CFLAGS_DEBUG) $(CFLAGS_SANITIZ) $(CFLAGS_INCLUDE) src/os/disks/mkimg.c -o $(LINUX_TARGET_DIR)/bin/mkimg

todo:
	ninja -C $(OUTDIR)/todo-suite
	ninja -C $(OUTDIR)/todo-suite install

clean-linux:
	rm -rf $(LINUX_TARGET_DIR)/
