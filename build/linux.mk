CC := gcc

CFLAGS_COMMON  := -Wall -Wextra
CFLAGS_DEBUG   := -O0 -g3
CFLAGS_SANITIZ := -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all
CFLAGS_INCLUDE := -Iinclude

ARCH   ?= $(shell uname -m)
OUTDIR ?= out

LINUX_TARGET_DIR := $(OUTDIR)/linux/$(ARCH)

rwildcard = $(foreach d,$(wildcard $(1:=/*)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))

# MOD_SRCS := $(wildcard src/modules/*.c)
MOD_SRCS := $(call rwildcard,src/modules,*.c)
LINUX_MOD_OBJS := $(patsubst src/modules/%.c, $(LINUX_TARGET_DIR)/obj/%.o, $(MOD_SRCS))

TEST_SRCS := $(wildcard src/tests/*.c)
LINUX_TEST_BINS := $(patsubst src/tests/%.c, $(LINUX_TARGET_DIR)/bin/%, $(TEST_SRCS))

.PHONY: all-linux tests-linux tools-linux todo clean-linux

all-linux: tools-linux tests-linux

tests-linux: $(LINUX_TEST_BINS)
	@mkdir -p $(LINUX_TARGET_DIR)/bin/

$(LINUX_TARGET_DIR)/obj/%.o: src/modules/%.c
	@mkdir -p $(@D)
	$(CC) -c $(CFLAGS_COMMON) $(CFLAGS_DEBUG) $(CFLAGS_SANITIZ) $(CFLAGS_INCLUDE) $< -o $@

$(LINUX_TARGET_DIR)/bin/%: src/tests/%.c $(LINUX_MOD_OBJS)
	@mkdir -p $(LINUX_TARGET_DIR)/bin/
	$(CC) $(CFLAGS_COMMON) $(CFLAGS_DEBUG) $(CFLAGS_SANITIZ) $(CFLAGS_INCLUDE) $< $(LINUX_MOD_OBJS) -o $@

tools-linux: $(LINUX_MOD_OBJS)
	@mkdir -p $(LINUX_TARGET_DIR)/bin/

todo:
	ninja -C $(OUTDIR)/todo-suite
	ninja -C $(OUTDIR)/todo-suite install

clean-linux:
	@rm -rf $(LINUX_TARGET_DIR)/
