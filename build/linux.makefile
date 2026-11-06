CC = gcc
CXX = g++

DEBUG = yes

CFLAGS_COMMON = -Wall -Wextra -Iinclude -Imodules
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

INCSRCS = $(wildcard include/Porong/*.c)
INCOBJS = $(patsubst include/Porong/%.c, $(OBJDIR)/%.o, $(INCSRCS))

MODSRCS = $(wildcard modules/*.c)
MODOBJS = $(patsubst modules/%.c, $(OBJDIR)/%.o, $(MODSRCS))

.PHONY: all clean

all: libporong.so tests

tests: libporong.so
	mkdir -p $(BINDIR)
	$(CC) -o $(BINDIR)/hello-object $(CFLAGS) -L$(LIBDIR) -lporong src/test/object.c

libporong.so: $(INCOBJS) $(MODOBJS)
	mkdir -p $(LIBDIR)
	$(CC) -o $(LIBDIR)/$@ $(CFLAGS) -shared $(INCOBJS) $(MODOBJS) -lm

$(OBJDIR)/%.o: include/Porong/%.c
	mkdir -p $(OBJDIR)
	$(CC) -o $@ $< $(CFLAGS) -c -fPIC

$(OBJDIR)/%.o: modules/%.c
	mkdir -p $(OBJDIR)
	$(CC) -o $@ $< $(CFLAGS) -c -fPIC

clean:
	rm -rf $(OUTDIR)
