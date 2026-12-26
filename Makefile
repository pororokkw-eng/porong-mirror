OUTDIR := out
ARCH   := $(shell uname -m)

.PHONY: all clean

all: all-linux all-msvc

include build/linux.mk
include build/msvc.mk

tests: tests-linux tests-msvc

clean:
	rm -rf $(OUTDIR)/
