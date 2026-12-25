OUTDIR := out
ARCH   := $(shell uname -m)

include build/linux.mk
include build/msvc.mk

.PHONY: clean

clean:
	rm -rf $(OUTDIR)/
