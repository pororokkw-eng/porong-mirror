CC = gcc
CXX = g++

DEBUG = yes

CFLAGS_COMMON = -Wall -Wextra -Werror -Iinclude
CFLAGS_DEBUG = -g3 -O0
CFLAGS_SANITIZER = -fsanitize=address,undefined

ifneq ($(CC), gcc)
	CFLAGS_SANITIZER =
endif

ifneq ($(DEBUG), yes)
	CFLAGS_DEBUG =
	CFLAGS_SANITIZER =
endif

CFLAGS = $(CFLAGS_COMMON) $(CFLAGS_DEBUG) $(CFLAGS_SANITIZER)

OUTDIR = out
ARCH = $(shell uname -m)

SRCS = $(wildcard include/*.c)
OBJS = $(patsubst include/%.c, $(OUTDIR)/$(ARCH)/objs/%.o, $(SRCS))

.PHONY: all clean

all: libpotypes.so

libpotypes.so: $(OBJS)
	mkdir -p $(OUTDIR)/$(ARCH)/lib
	$(CC) -o $(OUTDIR)/$(ARCH)/lib/$@ $(CFLAGS) -shared $(OBJS) -lm

$(OUTDIR)/$(ARCH)/objs/%.o: include/%.c
	mkdir -p $(OUTDIR)/$(ARCH)/objs
	$(CC) -o $@ $< $(CFLAGS) -c -fPIC

clean:
	rm -rf $(OUTDIR)
