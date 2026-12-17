#!/bin/sh
set -eu
cd "$(dirname "$0")"
SDK_COMMIT=a955722109900952f11ebec508f15b1052498057
SDK=${ICAP_SDK_DIR:-"$PWD/vendor/icap-sdk"}
if [ ! -d "$SDK/.git" ]; then mkdir -p "$(dirname "$SDK")"; git clone https://github.com/sq6emm/icap-sdk.git "$SDK"; git -C "$SDK" checkout --detach "$SDK_COMMIT"; fi
[ "$(git -C "$SDK" rev-parse HEAD)" = "$SDK_COMMIT" ] || { echo "SDK commit mismatch" >&2; exit 1; }
[ -z "$(git -C "$SDK" status --porcelain)" ] || { echo "SDK has local changes" >&2; exit 1; }
: "${ARM_GCC:?Set ARM_GCC to the chosen arm-none-eabi-gcc executable}"
: "${ARM_GCC_VERSION:?Set ARM_GCC_VERSION to the exact approved compiler dump version}"
[ "$("$ARM_GCC" -dumpfullversion -dumpversion)" = "$ARM_GCC_VERSION" ] || { echo "Compiler version mismatch" >&2; exit 1; }
mkdir -p build
# Flags follow pinned ICAP hello example. Explicitly disable auto/background start.
compile(){ "$ARM_GCC" -mcpu=cortex-a9 -marm -mfpu=neon-vfpv3 -mfloat-abi=hard -Os -ffreestanding -nostdlib -fno-builtin -fno-pic -mword-relocations -fno-common -fno-tree-loop-distribute-patterns -fno-section-anchors -Wall -Wextra -Werror -I"$SDK" -Isrc "$@"; }
compile -c "$SDK/tools/icap_start.S" -o build/start.o
compile -c src/main.c -o build/main.o
compile -c src/probe.c -o build/probe.o
compile -T "$SDK/tools/app.ld" -Wl,--emit-relocs -Wl,--no-dynamic-linker build/start.o build/main.o build/probe.o -lgcc -o build/WTRXPROB.elf
python3 "$SDK/tools/mkapp.py" build/WTRXPROB.elf build/WTRXPROB.APP --name WTRXPROB --models 1 --stack 4096 --abi 3
