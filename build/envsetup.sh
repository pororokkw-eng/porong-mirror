#!/bin/sh

arch=$(uname -m)
libdir=out/$arch/lib
bindir=out/$arch/bin

export LD_LIBRARY_PATH="$libdir:$LD_LIBRARY_PATH"
export PATH="$bindir:$PATH"
