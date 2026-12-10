#!/bin/sh

commit() {
	git add .
	git commit -m "${1:-Nothing Special...}"
	git push
}

alias m='make'

alias gitstat='git status'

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
