#!/bin/sh

alias tree='tree -I src/linux -C -F'

export PATH="$PWD/out/linux/$(uname -m)/bin:$PATH"

# Disable wine's debug outputs.
export WINEDEBUG=-all
