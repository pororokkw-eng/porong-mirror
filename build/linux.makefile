CC = gcc
CXX = g++
NVCC = nvcc

DEBUG = yes

CFLAGS_COMMON = -Wall -Wextra -Iinclude
CFLAGS_DEBUG = -g3 -O0
CFLAGS_SANITIZER = -fsanitize=address,undefined

ifneq ($(CC), gcc)
	CFLAGS_SANITIZER =
endif

ifneq ($(DEBUG), yes)
	CFLAGS_DEBUG =
	CFLAGS_SANITIZER =
endif

CFLAGS = $(CFLAGS_COMMON) $(CFLAGS_DEBUG)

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
	@mkdir -p $(OBJDIR)
	@mkdir -p $(LIBDIR)
	@mkdir -p $(BINDIR)

tests: libporong.so
	@$(CC) -o $(BINDIR)/hello-matrix $(CFLAGS) -L$(LIBDIR) src/test/hello-matrix.c -lporong -lcudart
	@$(CC) -o $(BINDIR)/hello-image $(CFLAGS) -L$(LIBDIR) src/test/hello-image.c -lporong -lcudart
	@$(CC) -o $(BINDIR)/hello-neuron $(CFLAGS) -L$(LIBDIR) src/test/hello-neuron.c -lporong -lcudart

libporong.so: $(INCOBJS) $(MODOBJS) $(NVCOBJS)
	@$(CC) -o $(LIBDIR)/$@ -Iinclude -shared $(INCOBJS) $(MODOBJS) $(NVCOBJS) -lm

$(OBJDIR)/%.o: include/Porong/%.c
	@$(CC) -o $@ $< $(CFLAGS) -c -fPIC

$(OBJDIR)/cuda_%.o: include/Porong/%.cu
	@$(NVCC) -o $@ $< -c -Xcompiler -fPIC -Iinclude

$(OBJDIR)/%.o: modules/%.c
	@$(CC) -o $@ $< $(CFLAGS) -c -fPIC

clean:
	@rm -rf $(OUTDIR)
