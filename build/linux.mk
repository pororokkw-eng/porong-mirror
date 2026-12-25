CC := gcc

CFLAGS_COMMON  := -Wall -Wextra -Werror
CFLAGS_DEBUG   := -O0 -g3
CFLAGS_SANITIZ := -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all
CFLAGS_INCLUDE := -Iinclude

ARCH   ?= $(shell uname -m)
OUTDIR ?= out

LINUX_TARGET_DIR := $(OUTDIR)/linux/$(ARCH)

.PHONY: all tests tools clean-linux

all:
	mkdir -p $(LINUX_TARGET_DIR)/

tests:
	mkdir -p $(LINUX_TARGET_DIR)/

tools:
	ninja -C $(OUTDIR)/todo-suite
	ninja -C $(OUTDIR)/todo-suite install

clean-linux:
	rm -rf $(LINUX_TARGET_DIR)/
