#!/bin/sh
set -eu

qemu-system-x86_64 \
        -machine q35 \
        -cpu qemu64 \
        -m 1G \
        -vga std \
        -drive if=pflash,format=raw,readonly=on,file=vm/BL/OVMF_CODE_4M.fd \
        -drive if=pflash,format=raw,file=vm/UserData/OVMF_VARS_4M.fd \
        -drive format=raw,file=vm/AP/AP.img \
        -debugcon file:uefi.log \
        -global isa-debugcon.iobase=0x402 
#        -serial stdio
