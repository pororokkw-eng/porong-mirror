#!/bin/sh

OUTDIR=out
ARCH=$(uname -m)

export LD_LIBRARY_PATH="${OUTDIR}/${ARCH}/lib:$LD_LIBRARY_PATH"
export PATH="${OUTDIR}/${ARCH}/bin:$PATH"

alias m='make'
alias ma='make all'
alias mc='make clean'
alias gitstat='git status'
