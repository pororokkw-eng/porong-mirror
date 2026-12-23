CC := gcc

CFLAGS_COMMON  := -Wall -Wextra -Werror
CFLAGS_DEBUG   := -O0 -g3
CFLAGS_SANITIZ := -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all
CFLAGS_INCLUDE := -Iinclude

ARCH   := $(shell uname -m)
OS     := linux
OUTDIR := out

.PHONY: all tests clean

all:
	mkdir -p $(OUTDIR)/$(OS)-$(ARCH)/

tests:
	mkdir -p $(OUTDIR)/$(OS)-$(ARCH)/

clean:
	rm -rf $(OUTDIR)/
