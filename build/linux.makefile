CC = gcc
CXX = g++

DEBUG = yes

CFLAGS_COMMON = -Wall -Wextra -Werror -Iinclude -Imodules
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

OBJDIR = $(OUTDIR)/$(ARCH)/obj
LIBDIR = $(OUTDIR)/$(ARCH)/lib
BINDIR = $(OUTDIR)/$(ARCH)/bin

SRCS = $(wildcard include/*.c)
OBJS = $(patsubst include/%.c, $(OBJDIR)/%.o, $(SRCS))

.PHONY: all clean

all: libpotypes.so

tests: libpotypes.so
	mkdir -p $(BINDIR)
	$(CC) -o $(BINDIR)/hello-dict $(CFLAGS) -L$(LIBDIR) -lpotypes src/test/hello-dict.c
	$(CC) -o $(BINDIR)/hello-list $(CFLAGS) -L$(LIBDIR) -lpotypes src/test/hello-list.c
	$(CC) -o $(BINDIR)/hello-string $(CFLAGS) -L$(LIBDIR) -lpotypes src/test/hello-string.c

libpotypes.so: $(OBJS)
	mkdir -p $(LIBDIR)
	$(CC) -o $(LIBDIR)/$@ $(CFLAGS) -shared $(OBJS) -lm

$(OBJDIR)/%.o: include/%.c
	mkdir -p $(OBJDIR)
	$(CC) -o $@ $< $(CFLAGS) -c -fPIC

clean:
	rm -rf $(OUTDIR)
