CC = gcc
CXX = g++
NVCC = nvcc

DEBUG = yes

CFLAGS_COMMON = -Wall -Wextra -Iinclude
CFLAGS_DEBUG = -g3 -O0
CFLAGS_SANITIZER = -fsanitize=address,undefined
CFLAGS_DEP = -MMD -MP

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

NVCSRCS = $(wildcard include/Porong/*.cu)
NVCOBJS = $(patsubst include/Porong/%.cu, $(OBJDIR)/cuda_%.o, $(NVCSRCS))

MODSRCS = $(wildcard modules/*.c)
MODOBJS = $(patsubst modules/%.c, $(OBJDIR)/%.o, $(MODSRCS))

.PHONY: all clean

all: prepare libporong.so tests

prepare:
	mkdir -p $(OBJDIR)
	mkdir -p $(LIBDIR)
	mkdir -p $(BINDIR)

tests: libporong.so
	$(CC) -o $(BINDIR)/hello-node -Iinclude $(CFLAGS) -L$(LIBDIR) -lporong src/tests/hello-node.c
	$(CC) -o $(BINDIR)/hello-graph -Iinclude $(CFLAGS) -L$(LIBDIR) -lporong src/tests/hello-graph.c

libporong.so: $(INCOBJS) $(MODOBJS) $(NVCOBJS)
	$(CC) -o $(LIBDIR)/$@ -Iinclude -shared $(INCOBJS) $(MODOBJS) $(NVCOBJS) -lm

$(OBJDIR)/%.o: include/Porong/%.c
	$(CC) -o $@ $< $(CFLAGS) -c -fPIC

$(OBJDIR)/cuda_%.o: include/Porong/%.cu
	$(NVCC) -o $@ $< -c -Xcompiler -fPIC -Iinclude

$(OBJDIR)/%.o: modules/%.c
	$(CC) -o $@ $< $(CFLAGS) -c -fPIC

clean:
	rm -rf $(OUTDIR)
