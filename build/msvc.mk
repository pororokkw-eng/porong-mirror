CL := cl

#	$(CL) $(CLFLAGS_COMMON) $(CLFLAGS_DEBUG) $(CLFLAGS_INCLUDE) $< $(MSVC_MOD_OBJS) /Fo:$(MSVC_TARGET_DIR)/obj/ /Fd:$(MSVC_TARGET_DIR)/obj/ /Fe:$@

CLFLAGS_COMMON  := /nologo /W4 /WX /utf-8 /std:clatest
CLFLAGS_DEBUG   := /Od /Zi
CLFLAGS_INCLUDE := /Iinclude

OUTDIR ?= out
ARCH   ?= $(shell uname -m)

MSVC_TARGET_DIR := $(OUTDIR)/msvc/$(ARCH)

# MOD_SRCS := $(wildcard src/modules/*.c)
MOD_SRCS := $(call rwildcard,src/modules,*.c)
MSVC_MOD_OBJS := $(patsubst src/modules/%.c, $(MSVC_TARGET_DIR)/obj/%.obj, $(MOD_SRCS))

TEST_SRCS := $(wildcard src/tests/*.c)
MSVC_TEST_BINS := $(patsubst src/tests/%.c, $(MSVC_TARGET_DIR)/bin/%.exe, $(TEST_SRCS))

.PHONY: all-msvc tests-msvc check-msvc tools-msvc clean-msvc

all-msvc: tests-msvc tools-msvc

tests-msvc: $(MSVC_TEST_BINS)
	@mkdir -p $(MSVC_TARGET_DIR)/bin/

$(MSVC_TARGET_DIR)/obj/%.obj: src/modules/%.c
	@mkdir -p $(@D)
	@mkdir -p $(@D)/../dbg
	$(CL) $(CLFLAGS_COMMON) $(CLFLAGS_DEBUG) $(CLFLAGS_INCLUDE) /c $< /Fo:$(@D)/ /Fd:$(@D)/../dbg/

$(MSVC_TARGET_DIR)/bin/%.exe: src/tests/%.c $(MSVC_MOD_OBJS)
	@mkdir -p $(@D)
	@mkdir -p $(MSVC_TARGET_DIR)/dbg
	$(CL) $(CLFLAGS_COMMON) $(CLFLAGS_DEBUG) $(CLFLAGS_INCLUDE) $< $(MSVC_MOD_OBJS) /Fe:$@ /Fo:$(MSVC_TARGET_DIR)/obj/ /Fd:$(MSVC_TARGET_DIR)/dbg/

check-msvc: all-msvc
	@echo "Checking MSVC compatibility with $(CL)..."
	@# $(CL) $(CLFLAGS_COMMON) $(CLFLAGS_DEBUG) $(CLFLAGS_INCLUDE) /c src/modules/*.c /Fo:$(MSVC_TARGET_DIR)/ /Fd:$(MSVC_TARGET_DIR)/

tools-msvc: $(MSVC_MOD_OBJS)
	@mkdir -p $(MSVC_TARGET_DIR)/bin/

clean-msvc:
	@rm -rf $(MSVC_TARGET_DIR)/
