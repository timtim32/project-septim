#!/bin/sh
# Static SDL2, OpenAL Soft and glslang for a release build (cmake -DVIBLIVION_STATIC_DEPS=<dest>), with their licence
# texts in <dest>/licenses. Linux: SDL2 and OpenAL Soft dlopen their X11, Wayland and audio backends, so the binary
# links only the base system. macOS: built for macOS 13.3 (std::format in OBSE).
# Usage: build_deps.sh <linux|macos> [dest]
set -e

SDL_VER=2.30.12
SDL_SHA=ac356ea55e8b9dd0b2d1fa27da40ef7e238267ccf9324704850d5d47375b48ea
OAL_VER=1.24.3
OAL_SHA=7e1fecdeb45e7f78722b776c5cf30bd33934b961d7fd2a11e0494e064cc631ce
GLSLANG_VER=16.6.0
GLSLANG_SHA=9c09b901149c729df745057dafa815278aaa101b84d2b6e14f16a42de52f97f2
TARGET="${1:?usage: build_deps.sh <linux|macos> [dest]}"
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT=$(CDPATH= cd -- "$HERE/../.." && pwd)
DEST="${2:-$ROOT/build/$TARGET-deps}"
W=$(mktemp -d)
trap 'rm -rf "$W"' EXIT INT TERM
export CC=clang CXX=clang++

case $TARGET in
linux)
    PLATFORM=
    OAL_BACKENDS="-DALSOFT_DLOPEN=ON -DALSOFT_REQUIRE_ALSA=ON -DALSOFT_REQUIRE_PULSEAUDIO=ON"
    OAL_BACKENDS="$OAL_BACKENDS -DALSOFT_REQUIRE_PIPEWIRE=ON" ;;
macos)
    PLATFORM="-DCMAKE_OSX_DEPLOYMENT_TARGET=13.3 -DCMAKE_OSX_ARCHITECTURES=arm64"
    OAL_BACKENDS="-DALSOFT_REQUIRE_COREAUDIO=ON" ;;
*)
    echo "build_deps.sh: unknown target $TARGET" >&2; exit 2 ;;
esac

fetch() {
    curl -sSfL -o "$W/$3.tar.gz" "$1"
    if command -v sha256sum >/dev/null; then sum=$(sha256sum "$W/$3.tar.gz")
    else sum=$(shasum -a 256 "$W/$3.tar.gz"); fi
    [ "${sum%% *}" = "$2" ] || { echo "build_deps.sh: $3 checksum mismatch" >&2; exit 1; }
    tar -xzf "$W/$3.tar.gz" -C "$W"
}
build() {
    src=$1 name=$2
    shift 2
    # shellcheck disable=SC2086
    cmake -G Ninja -S "$src" -B "$W/build-$name" -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$W/install" \
        -DCMAKE_POSITION_INDEPENDENT_CODE=ON $PLATFORM "$@" >"$W/$name.log" 2>&1 || { tail -30 "$W/$name.log"; exit 1; }
    cmake --build "$W/build-$name" >>"$W/$name.log" 2>&1 || { grep -m20 'error:' "$W/$name.log" | cut -c1-300; exit 1; }
    cmake --install "$W/build-$name" >/dev/null
}

fetch "https://github.com/libsdl-org/SDL/releases/download/release-$SDL_VER/SDL2-$SDL_VER.tar.gz" $SDL_SHA sdl2
build "$W/SDL2-$SDL_VER" sdl2 -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TEST=OFF

fetch "https://github.com/kcat/openal-soft/archive/refs/tags/$OAL_VER.tar.gz" $OAL_SHA openal
# 1.24: 1.25 needs C++20 modules. No HRTF data (the game turns HRTF off) and no rtkit (D-Bus).
# shellcheck disable=SC2086
build "$W/openal-soft-$OAL_VER" openal -DLIBTYPE=STATIC -DALSOFT_UTILS=OFF -DALSOFT_EXAMPLES=OFF -DALSOFT_TESTS=OFF \
    -DALSOFT_INSTALL_CONFIG=OFF -DALSOFT_INSTALL_HRTF_DATA=OFF -DALSOFT_INSTALL_AMBDEC_PRESETS=OFF \
    -DALSOFT_INSTALL_UTILS=OFF -DALSOFT_EMBED_HRTF_DATA=OFF -DALSOFT_RTKIT=OFF -DALSOFT_BACKEND_SDL2=OFF $OAL_BACKENDS
grep -E 'Building backends' "$W/openal.log" || true

fetch "https://github.com/KhronosGroup/glslang/archive/refs/tags/$GLSLANG_VER.tar.gz" $GLSLANG_SHA glslang
build "$W/glslang-$GLSLANG_VER" glslang -DBUILD_SHARED_LIBS=OFF -DENABLE_OPT=OFF -DENABLE_HLSL=OFF \
    -DENABLE_GLSLANG_BINARIES=OFF -DENABLE_SPVREMAPPER=OFF -DGLSLANG_TESTS=OFF -DGLSLANG_ENABLE_INSTALL=ON \
    -DENABLE_PCH=OFF

rm -rf "$DEST"
mkdir -p "$DEST/lib" "$DEST/licenses"
cp -R "$W/install/include" "$DEST/include"
cp "$W/install/lib/libSDL2.a" "$W/install/lib/libopenal.a" "$DEST/lib/"
"$W/install/bin/sdl2-config" --static-libs > "$DEST/lib/sdl2-static-libs.txt"   # what libSDL2.a links against
set --
for a in "$W"/install/lib/libglslang*.a "$W"/install/lib/libSPIRV*.a "$W"/install/lib/libGenericCodeGen.a \
    "$W"/install/lib/libMachineIndependent.a "$W"/install/lib/libOSDependent.a; do
    [ -f "$a" ] && set -- "$@" "$a"
done
if [ "$TARGET" = macos ]; then
    libtool -static -o "$DEST/lib/libglslang-all.a" "$@" 2>/dev/null
else
    { echo "CREATE $DEST/lib/libglslang-all.a"; for a in "$@"; do echo "ADDLIB $a"; done; echo SAVE; echo END; } | ar -M
fi
cp "$W/SDL2-$SDL_VER/LICENSE.txt" "$DEST/licenses/SDL2-LICENSE.txt"
cp "$W/openal-soft-$OAL_VER/COPYING" "$DEST/licenses/openal-soft-COPYING.txt"
cp "$W/glslang-$GLSLANG_VER/LICENSE.txt" "$DEST/licenses/glslang-LICENSE.txt"
ls -l "$DEST/lib"
