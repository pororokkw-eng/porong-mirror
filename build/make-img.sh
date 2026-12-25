#!/bin/sh
set -eu

usage() {
    cat <<'EOF'
Usage: make-img.sh [OPTIONS] [IMG_PATH] [KERNEL_PATH] [LIMINE_EFI] [CONF_PATH]

Build a GPT + FAT32 ESP raw disk image for QEMU/KVM + OVMF booting.

Arguments:
  IMG_PATH      Output disk image path        (default: boot/disks/os.img)
  KERNEL_PATH   Kernel ELF binary path        (default: out/kernel.elf)
  LIMINE_EFI    Limine BOOTX64.EFI path       (default: /usr/share/limine/BOOTX64.EFI)
  CONF_PATH     Limine config file path       (default: boot/limine.conf)

Environment variables:
  IMG_SIZE      Image size in M (MiB/MB)      (default: 64, positive integer)

Options:
  -h, --help    Show this help message and exit
EOF
}

while [ "$#" -gt 0 ]; do
    case "$1" in
        -h|--help)
            usage
            exit 0
            ;;
        --)
            shift
            break
            ;;
        -*)
            echo "unknown option: $1" >&2
            usage >&2
            exit 1
            ;;
        *)
            break
            ;;
    esac
done

IMG_PATH="${1:-boot/disks/os.img}"
KERNEL_PATH="${2:-out/kernel.elf}"
LIMINE_EFI="${3:-boot/bootloader/limine/BOOTX64.EFI}"
CONF_PATH="${4:-boot/bootloader/limine/limine.conf}"
IMG_SIZE="${IMG_SIZE:-64}" # 단위: M (MiB/MB)

case "$IMG_SIZE" in
    ''|*[!0-9]*|0)
        echo "invalid IMG_SIZE (must be positive integer in M): $IMG_SIZE" >&2
        exit 1
        ;;
esac

mkdir -p "$(dirname -- "$IMG_PATH")"
rm -f "$IMG_PATH"
truncate -s "${IMG_SIZE}M" "$IMG_PATH"

# GPT + 1번 파티션(ESP, 2048 섹터부터 끝까지)
sgdisk -Z "$IMG_PATH" >/dev/null
sgdisk -n 1:2048:0 -t 1:EF00 -c 1:"EFI System Partition" "$IMG_PATH" >/dev/null

# 파티션 시작 오프셋(바이트) 계산 후 mtools로 FAT32 포맷·복사
START_SECTOR=$(sgdisk -p "$IMG_PATH" | awk '$1 == 1 {print $2}')
SECTOR_SIZE=512
OFFSET=$((START_SECTOR * SECTOR_SIZE))

mformat -i "${IMG_PATH}@@${OFFSET}" -F -v PORONG_ESP ::
mmd     -i "${IMG_PATH}@@${OFFSET}" ::/EFI ::/EFI/BOOT ::/boot
mcopy   -i "${IMG_PATH}@@${OFFSET}" "$LIMINE_EFI" ::/EFI/BOOT/BOOTX64.EFI
mcopy   -i "${IMG_PATH}@@${OFFSET}" "$CONF_PATH" ::/boot/limine.conf
if [ -r "$KERNEL_PATH" ]; then
    mcopy -i "${IMG_PATH}@@${OFFSET}" "$KERNEL_PATH" ::/boot/kernel.elf
fi

mdir -i "${IMG_PATH}@@${OFFSET}" ::/EFI/BOOT ::/boot >/dev/null
