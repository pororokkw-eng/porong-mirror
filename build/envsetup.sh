#!/bin/sh

alias m='make'

alias gitstat='git status'
alias gitadd='git add .'
alias gitcom='git commit'
alias git2main='git switch main'
alias git2tinyllm='git switch tinyllm'

alias tree='tree -F'
alias dirtree='tree -d'
alias dir='ls -l'

alias cl='clear'

alias cchk='gcc -fsyntax-only -Wall -Wextra -Iinclude -Imodules'

arch=$(uname -m)
libdir=out/$arch/lib
bindir=out/$arch/bin

export LD_LIBRARY_PATH="$libdir:$LD_LIBRARY_PATH"
export PATH="$bindir:$PATH"
