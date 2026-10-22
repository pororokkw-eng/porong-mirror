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

INCSRCS = $(wildcard include/*.c)
INCOBJS = $(patsubst include/%.c, $(OBJDIR)/%.o, $(INCSRCS))

MODSRCS = $(wildcard modules/*.c)
MODOBJS = $(patsubst modules/%.c, $(OBJDIR)/%.o, $(MODSRCS))

.PHONY: all clean

all: libporong.so

tests: libporong.so
	mkdir -p $(BINDIR)
	$(CC) -o $(BINDIR)/hello-dict $(CFLAGS) -L$(LIBDIR) -lporong src/test/hello-dict.c
	$(CC) -o $(BINDIR)/hello-list $(CFLAGS) -L$(LIBDIR) -lporong src/test/hello-list.c
	$(CC) -o $(BINDIR)/hello-string $(CFLAGS) -L$(LIBDIR) -lporong src/test/hello-string.c
	$(CC) -o $(BINDIR)/hello-statistics $(CFLAGS) -L$(LIBDIR) -lporong src/test/hello-statistics.c

libporong.so: $(INCOBJS) $(MODOBJS)
	mkdir -p $(LIBDIR)
	$(CC) -o $(LIBDIR)/$@ $(CFLAGS) -shared $(INCOBJS) $(MODOBJS) -lm

$(OBJDIR)/%.o: include/%.c
	mkdir -p $(OBJDIR)
	$(CC) -o $@ $< $(CFLAGS) -c -fPIC

$(OBJDIR)/%.o: modules/%.c
	mkdir -p $(OBJDIR)
	$(CC) -o $@ $< $(CFLAGS) -c -fPIC

clean:
	rm -rf $(OUTDIR)
