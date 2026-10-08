CC = gcc
CFLAGS_COMMON = -Wall -Wextra -Iinclude
CFLAGS_DEBUG = -g3 -Og
CFLAGS_GCC = -fsanitize=address,undefined

CC_CPP = g++

CFLAGS_CUDA = -L/usr/local/cuda/lib64 -lcudart

NVCC = nvcc

AS = as
LD = ld

DEBUG_BUILD = yes

ifneq ($(CC), gcc)
	CFLAGS_GCC = 
endif

ifneq ($(DEBUG_BUILD), yes)
	CFLAGS_DEBUG = 
	CFLAGS_GCC = 
endif

CFLAGS = $(CFLAGS_COMMON) $(CFLAGS_DEBUG)

ARCH = $(shell uname -m)

OUTDIR = out
LIBDIR = $(OUTDIR)/$(ARCH)/lib

all: libpomat.so test

libpomat.so: include/Porong/matrix/matrix.cpp
	mkdir -p $(OUTDIR)/$(ARCH)/lib
	$(CC_CPP) -o $(OUTDIR)/$(ARCH)/lib/$@ $^ $(CFLAGS) -fPIC -shared

test:
	mkdir -p $(OUTDIR)/$(ARCH)/bin
	$(CC_CPP) -o $(OUTDIR)/$(ARCH)/bin/matcalc src/test/matcalc.cpp $(CFLAGS) -L$(LIBDIR) -lpomat

helloworld:
	mkdir -p $(OUTDIR)/$(ARCH)/obj
	$(AS) -o $(OUTDIR)/$(ARCH)/obj/helloworld.o src/test/helloworld.s
	$(LD) -o $(OUTDIR)/$(ARCH)/bin/helloworld $(OUTDIR)/$(ARCH)/obj/helloworld.o

clean:
	rm -rf $(OUTDIR)

old:
	mkdir -p $(OUTDIR)/$(ARCH)/obj
	$(NVCC) -o $(OUTDIR)/$(ARCH)/obj/matcuda.o -c include/Porong/matrix/matrix.cu
	$(CC) -o $(OUTDIR)/$(ARCH)/bin/porong-gputest src/test/porong-gputest.c $(OUTDIR)/$(ARCH)/obj/matcuda.o $(CFLAGS) -L$(LIBDIR) -lpomat $(CFLAGS_CUDA)
