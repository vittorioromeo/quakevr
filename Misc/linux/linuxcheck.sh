#!/bin/bash
# linuxcheck.sh [tree] -- the Flatpak's engine build (Misc/linux/flatpak/build.sh: CMake Release, ENABLE_USERDIRS=OFF,
# QVR_OPENXR=ON, QVR_RELEASE=ON, QVR_NO_TESTS=ON, clang) of a Windows checkout, natively in WSL, so Linux-only breakage
# (a POSIX header lost in an includes round, a builtin libstdc++ hides) shows before the Flatpak CI job goes red
# (docs/vr-port/LINUX.md, "Testing from Windows (WSL)"). Keeps going on errors (ninja -k 0) and prints every one.
# Incremental: the build folder stays in WSL's /var/tmp (native, fast), nothing is written into the checkout.
#   wsl -d archlinux -- bash /mnt/c/<path to the checkout>/Misc/linux/linuxcheck.sh
# (from Git Bash: MSYS_NO_PATHCONV=1 wsl ...). Ends with "linuxcheck: OK, N warnings" or "linuxcheck: FAILED, ...".
set -u
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
src="${1:-$(cd "$here/../.." && pwd)}"
bld="/var/tmp/qvr-linuxcheck/$(basename "$src")"
log="$bld/linuxcheck.log"
mkdir -p "$bld"
export CC="${CC:-clang}" CXX="${CXX:-clang++}"
# (a folder configured without QVR_RELEASE is configured again)
if [ ! -f "$bld/build.ninja" ] || ! grep -q "^QVR_RELEASE:BOOL=ON" "$bld/CMakeCache.txt"; then
    if ! cmake -S "$src" -B "$bld" -G Ninja -DCMAKE_BUILD_TYPE=Release -DENABLE_USERDIRS=OFF -DQVR_OPENXR=ON \
        -DQVR_RELEASE=ON -DQVR_NO_TESTS=ON > "$bld/configure.log" 2>&1; then
        tail -20 "$bld/configure.log"
        echo "linuxcheck: FAILED, configure (missing packages? qvr-kit/linux/arch_setup.sh)"
        exit 2
    fi
fi
grep -q "OpenXR backend on" "$bld/CMakeCache.txt" "$bld/configure.log" 2>/dev/null \
    || echo "linuxcheck: note: the OpenXR backend is off here (no pkg-config openxr), unlike the Flatpak"
ninja -C "$bld" -k 0 -j "$(nproc)" > "$log" 2>&1
rc=$?
errors=$(grep -c ' error: ' "$log")
warnings=$(grep -c ' warning: ' "$log")
if [ $rc -ne 0 ]; then
    grep -E "error:|undefined reference" "$log" | sed "s|$src/||" | sort | uniq | head -"${TOPN:-60}"
    echo "linuxcheck: FAILED, $errors errors, $warnings warnings (log: $log)"
    exit 1
fi
echo "linuxcheck: OK, $warnings warnings (only the files rebuilt this time; log: $log)"
