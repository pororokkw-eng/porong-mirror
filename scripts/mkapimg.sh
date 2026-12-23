#!/usr/bin/env bash
set -euo pipefail

# 사용법:
#   ./scripts/make_ap_img.sh [BOOTX64.EFI 경로] [kernel.elf 경로(선택)] [크기(기본 64M)]
#
# 예시:
#   ./scripts/make_ap_img.sh build/BOOTX64.EFI build/kernel.elf 64M

EFI_PATH="${1:-build/BOOTX64.EFI}"
KERNEL_PATH="${2:-build/kernel.elf}"
IMG_SIZE="${3:-64M}"

OUT_DIR="vm/AP"
IMG_PATH="${OUT_DIR}/AP.img"
WORK_DIR="${OUT_DIR}/.tmp"
MTOOLSRC_PATH="${WORK_DIR}/mtoolsrc"

require_cmd() {
  if ! command -v "$1" >/dev/null 2>&1; then
    echo "오류: 필수 도구가 없습니다 -> $1" >&2
    exit 1
  fi
}

require_cmd truncate
require_cmd sgdisk
require_cmd mkfs.fat
require_cmd mmd
require_cmd mcopy
require_cmd mdir

if [ ! -f "$EFI_PATH" ]; then
  echo "오류: BOOTX64.EFI 파일을 찾을 수 없습니다 -> $EFI_PATH" >&2
  exit 1
fi

mkdir -p "$OUT_DIR" "$WORK_DIR"
trap 'rm -rf "$WORK_DIR"' EXIT

# 1. 빈 RAW 이미지 생성
truncate -s "$IMG_SIZE" "$IMG_PATH"

# 2. GPT 테이블 및 EFI System Partition(EF00, 1MiB 정렬) 생성
sgdisk -Z "$IMG_PATH" >/dev/null
sgdisk -n 1:2048:0 -t 1:EF00 -c 1:"EFI System" "$IMG_PATH" >/dev/null

# 3. 파티션 1 시작 섹터 및 바이트 오프셋 계산
START_SECTOR="$(sgdisk -p "$IMG_PATH" | awk '/^[[:space:]]*1[[:space:]]/{print $2; exit}')"
if [ -z "$START_SECTOR" ]; then
  echo "오류: 파티션 1 시작 섹터를 파싱할 수 없습니다." >&2
  exit 1
fi
OFFSET_BYTES=$((START_SECTOR * 512))

# 4. ESP 슬라이스만 FAT32로 포맷
mkfs.fat -F 32 -n "AP_ESP" --offset="$START_SECTOR" "$IMG_PATH" >/dev/null

# 5. mtools로 루트 권한 없이 파일 복사
cat >"$MTOOLSRC_PATH" <<EOF
drive u: file="${IMG_PATH}" offset=${OFFSET_BYTES}
EOF
export MTOOLSRC="$MTOOLSRC_PATH"

mmd -i "${IMG_PATH}@@${OFFSET_BYTES}" ::/EFI ::/EFI/BOOT >/dev/null 2>&1 || true
mcopy -o -i "${IMG_PATH}@@${OFFSET_BYTES}" "$EFI_PATH" ::/EFI/BOOT/BOOTX64.EFI

if [ -f "$KERNEL_PATH" ]; then
  mcopy -o -i "${IMG_PATH}@@${OFFSET_BYTES}" "$KERNEL_PATH" ::/kernel.elf
fi

echo "완료: ${IMG_PATH} (ESP offset=${OFFSET_BYTES} bytes, sector=${START_SECTOR})"
mdir -i "${IMG_PATH}@@${OFFSET_BYTES}" ::/EFI/BOOT
