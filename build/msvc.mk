CL := cl

CLFLAGS_COMMON  := /nologo /W4 /WX /TC /utf-8
CLFLAGS_DEBUG   := /Od /Zi
CLFLAGS_INCLUDE := /Iinclude

OUTDIR ?= out
ARCH   ?= $(shell uname -m)

MSVC_TARGET_DIR := $(OUTDIR)/msvc/$(ARCH)

.PHONY: all-msvc tests-msvc check-msvc clean-msvc

all-msvc:
	mkdir -p $(MSVC_TARGET_DIR)/

tests-msvc:
	mkdir -p $(MSVC_TARGET_DIR)/

check-msvc: all-msvc
	@echo "Checking MSVC compatibility with $(CL)..."
	# $(CL) $(CLFLAGS_COMMON) $(CLFLAGS_DEBUG) $(CLFLAGS_INCLUDE) /c src/modules/*.c /Fo:$(MSVC_TARGET_DIR)/ /Fd:$(MSVC_TARGET_DIR)/

clean-msvc:
	rm -rf $(MSVC_TARGET_DIR)/
