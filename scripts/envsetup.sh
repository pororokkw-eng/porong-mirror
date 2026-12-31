#!/bin/sh

alias tree='tree -I src/linux -I src/linux-post-cpp-v -I src/linux-post-cpp-l -C -F'

export PATH="$PWD/out/linux/$(uname -m)/bin:$PATH"

# Disable wine's debug outputs.
export WINEDEBUG=-all
