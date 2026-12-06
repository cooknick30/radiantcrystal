#!/usr/bin/env bash
# Builds RadiantCrystal.bps from a clean checkout, with no ROM needed.
#
#   porting/release/build_patch.sh
#
# Needs: git, make, gcc/g++, libpng, curl, unzip, python3 with Pillow, and the
# arm-none-eabi binutils + gcc (Debian/Ubuntu: binutils-arm-none-eabi
# gcc-arm-none-eabi). Everything else is fetched at the commits pinned in
# pins.env into .deps/ (override with DEPS_DIR).
#
# Optional overrides:
#   CRYSTAL_DIR=path  use your own pokecrystal checkout instead of the pinned one
#   BASE_ROM=path     use your own Emerald (U) ROM instead of rebuilding it
#   FLIPS=path        use your own flips binary
#   JOBS=n            parallel make jobs (default: nproc)
set -euo pipefail

REPO=$(cd "$(dirname "$0")/../.." && pwd)
# shellcheck source=pins.env
source "$REPO/porting/release/pins.env"
DEPS=${DEPS_DIR:-$REPO/.deps}
JOBS=${JOBS:-$(nproc 2>/dev/null || echo 4)}
mkdir -p "$DEPS"

log() { printf '\n==> %s\n' "$*"; }

# fetch <repo url> <sha> <dir>: shallow checkout of exactly one commit.
fetch() {
    local url=$1 sha=$2 dir=$3
    if [ -d "$dir/.git" ] && [ "$(git -C "$dir" rev-parse HEAD)" = "$sha" ]; then
        return
    fi
    rm -rf "$dir"
    git init -q "$dir"
    git -C "$dir" fetch -q --depth 1 "$url" "$sha"
    git -C "$dir" -c advice.detachedHead=false checkout -q FETCH_HEAD
}

for tool in arm-none-eabi-as arm-none-eabi-cpp; do
    command -v "$tool" >/dev/null || { echo "error: $tool not found (install binutils-arm-none-eabi and gcc-arm-none-eabi)" >&2; exit 1; }
done

python3 -c "import PIL" 2>/dev/null || { echo "error: python3 Pillow not found (pip install Pillow, or apt install python3-pil)" >&2; exit 1; }

log "agbcc $AGBCC_SHA"
if [ ! -x "$DEPS/agbcc/agbcc" ] || [ "$(git -C "$DEPS/agbcc" rev-parse HEAD 2>/dev/null)" != "$AGBCC_SHA" ]; then
    fetch "$AGBCC_REPO" "$AGBCC_SHA" "$DEPS/agbcc"
    (cd "$DEPS/agbcc" && ./build.sh >/dev/null)
fi
[ -x "$REPO/tools/agbcc/bin/agbcc" ] || (cd "$DEPS/agbcc" && ./install.sh "$REPO" >/dev/null)

log "poryscript $PORYSCRIPT_VERSION"
PORY="$REPO/tools/poryscript/poryscript"
if [ ! -x "$PORY" ] || [ "$(cat "$DEPS/poryscript.version" 2>/dev/null)" != "$PORYSCRIPT_VERSION" ]; then
    case "$(uname -s)" in
        Linux)  asset=poryscript-linux ;;
        Darwin) asset=poryscript-mac ;;
        *) echo "error: put poryscript $PORYSCRIPT_VERSION at $PORY yourself" >&2; exit 1 ;;
    esac
    tmp=$(mktemp -d)
    curl -sSLf -o "$tmp/p.zip" "https://github.com/huderlem/poryscript/releases/download/$PORYSCRIPT_VERSION/$asset.zip"
    unzip -q -o "$tmp/p.zip" -d "$tmp"
    install -m 755 "$tmp/$asset/poryscript" "$PORY"
    rm -rf "$tmp"
    echo "$PORYSCRIPT_VERSION" > "$DEPS/poryscript.version"
fi

if [ -z "${CRYSTAL_DIR:-}" ]; then
    log "pokecrystal $POKECRYSTAL_SHA"
    fetch "$POKECRYSTAL_REPO" "$POKECRYSTAL_SHA" "$DEPS/pokecrystal"
    CRYSTAL_DIR="$DEPS/pokecrystal"
fi

if [ -z "${FLIPS:-}" ]; then
    log "flips $FLIPS_SHA"
    if [ ! -x "$DEPS/Flips/flips" ] || [ "$(git -C "$DEPS/Flips" rev-parse HEAD 2>/dev/null)" != "$FLIPS_SHA" ]; then
        fetch "$FLIPS_REPO" "$FLIPS_SHA" "$DEPS/Flips"
        (cd "$DEPS/Flips" && g++ -O2 -DFLIPS_CLI -o flips ./*.cpp divsufsort.c)
    fi
    FLIPS="$DEPS/Flips/flips"
fi

if [ -z "${BASE_ROM:-}" ]; then
    log "base ROM: rebuilding Emerald (U) from pokeemerald $POKEEMERALD_SHA"
    BASE_ROM="$DEPS/pokeemerald/pokeemerald.gba"
    if [ "$(git -C "$DEPS/pokeemerald" rev-parse HEAD 2>/dev/null)" != "$POKEEMERALD_SHA" ] || [ ! -f "$BASE_ROM" ]; then
        fetch "$POKEEMERALD_REPO" "$POKEEMERALD_SHA" "$DEPS/pokeemerald"
        (cd "$DEPS/agbcc" && ./install.sh "$DEPS/pokeemerald" >/dev/null)
        make -C "$DEPS/pokeemerald" tools -j"$JOBS" >/dev/null
        make -C "$DEPS/pokeemerald" -j"$JOBS" >/dev/null
    fi
fi

log "Radiant Crystal"
cd "$REPO"
make tools -j"$JOBS" >/dev/null
make -j"$JOBS" CRYSTAL_DIR="$CRYSTAL_DIR"
make patch CRYSTAL_DIR="$CRYSTAL_DIR" BASE_ROM="$BASE_ROM" FLIPS="$FLIPS"
