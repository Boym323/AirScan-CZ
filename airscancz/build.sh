#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
CC=arm-none-eabi-gcc
OBJCOPY=arm-none-eabi-objcopy
if ! command -v "$CC" >/dev/null; then
  CC=/opt/toolchain/bin/arm-none-eabi-gcc
  OBJCOPY=/opt/toolchain/bin/arm-none-eabi-objcopy
fi
rm -f AirScanCZ.app airscancz.elf airscancz.bin
"$CC" -mcpu=cortex-m0plus -mthumb -Os -std=gnu11 -ffreestanding -fno-builtin -fno-common -ffunction-sections -fdata-sections -Wall -Wextra -Werror -nostdlib -nostartfiles -T app.ld -Wl,--gc-sections,--build-id=none,-Map=airscancz.map airscancz_app.c -lgcc -o airscancz.elf
"$OBJCOPY" -O binary airscancz.elf airscancz.bin
bytes=$(wc -c < airscancz.bin)
(( bytes > 0 && bytes <= 4096 ))
python3 ../pack_app.py airscancz.bin AirScanCZ.app --name 'AirScan CZ' --ver '1.0.0-rc.1' --api-min 4 --vma 0x20000280 --shortcut none --require beam2
printf 'Overlay binary: %s bytes\n' "$bytes"
