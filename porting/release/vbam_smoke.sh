#!/usr/bin/env bash
# Smoke-tests the built ROM on VBA-M, the emulator Delta (iOS) is built on:
# boot, title screen, new game, walk, save through the game's save dialog,
# reload and continue. Run after a build (needs CrystalDust_legacy.gba/.elf).
#
#   porting/release/vbam_smoke.sh
#
# Needs: git, cmake, g++, zlib (Debian/Ubuntu: cmake g++ zlib1g-dev), python3
# with Pillow and the arm-none-eabi binutils. VBA-M's libretro core is built
# at the commit pinned in pins.env into .deps/vbam (override with DEPS_DIR).
# Screenshots go to porting/playtest/out/smoke_*.png.
set -euo pipefail

REPO=$(cd "$(dirname "$0")/../.." && pwd)
# shellcheck source=pins.env
source "$REPO/porting/release/pins.env"
DEPS=${DEPS_DIR:-$REPO/.deps}
JOBS=${JOBS:-$(nproc 2>/dev/null || echo 4)}
CORE="$DEPS/vbam/vbam_libretro.so"

for f in CrystalDust_legacy.gba CrystalDust_legacy.elf; do
    [ -f "$REPO/$f" ] || { echo "error: $f not found; build the ROM first" >&2; exit 1; }
done

if [ ! -f "$CORE" ] || [ "$(cat "$DEPS/vbam/version" 2>/dev/null)" != "$VBAM_SHA" ]; then
    printf '\n==> VBA-M %s\n' "$VBAM_SHA"
    src="$DEPS/vbam-src"
    rm -rf "$src"
    git init -q "$src"
    git -C "$src" fetch -q --depth 1 "$VBAM_REPO" "$VBAM_SHA"
    git -C "$src" -c advice.detachedHead=false checkout -q FETCH_HEAD
    cmake -S "$src" -B "$src/build" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF \
        -DENABLE_LIBRETRO=ON -DENABLE_SDL=OFF -DENABLE_WX=OFF -DENABLE_FFMPEG=OFF \
        -DENABLE_LINK=OFF -DENABLE_LIRC=OFF >/dev/null
    cmake --build "$src/build" --target vbam_libretro -j "$JOBS" >/dev/null
    mkdir -p "$DEPS/vbam"
    cp "$(find "$src/build" -name vbam_libretro.so | head -1)" "$CORE"
    echo "$VBAM_SHA" > "$DEPS/vbam/version"
    rm -rf "$src"
fi

printf '\n==> Smoke test on VBA-M\n'
gcc -O2 -o "$REPO/porting/playtest/hr" "$REPO/porting/playtest/hr.c" -ldl
EMU_HOST=hr VBAM_CORE="$CORE" python3 "$REPO/porting/playtest/smoke.py"
