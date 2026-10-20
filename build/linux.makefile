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

all: clean

clean:
	rm -rf $(OUTDIR)
