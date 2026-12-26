#!/bin/bash
# vk_selftest.sh [work folder] [test...] -- the Vulkan core's self-tests (Quake/vk/vk_selftest.c) on lavapipe, without a game, a window, a
# graphics card or Quake's files: the shader pack made on this machine (pack.py), Quake/vk compiled with selftest_main.c, each test run.
# CI does it in the Flatpak's own SDK (.github/workflows/flatpak.yml), the same as from a checkout:
#   flatpak run --devel --command=bash --unshare=network --filesystem="$PWD" org.freedesktop.Sdk//25.08 "$PWD/Misc/linux/vk_selftest.sh" "$PWD/selftest"
# Wants clang, python3, glslc or glslangValidator, SDL2's headers, lavapipe. VKDEBUG=1: under the validation layer, where there is one.
# Ends with "vk_selftest: PASS", or names what failed.
set -u
src="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
work="${1:-/var/tmp/qvr-vkselftest}"
[ $# -gt 0 ] && shift
[ $# -gt 0 ] || set -- objects draws copies queries
mkdir -p "$work"
cd "$work" || exit 2
[ -d /usr/lib/sdk/llvm22/bin ] && export PATH="/usr/lib/sdk/llvm22/bin:$PATH" LD_LIBRARY_PATH="/usr/lib/sdk/llvm22/lib"

python3 "$src/Misc/quakevr/vulkan/pack.py" --platform pc --out "$work/pack" --stamp "$work/pack/pack.stamp" || { echo "vk_selftest: FAIL: the shader pack"; exit 1; }

# As vr.cmake tells the stub: which files of the core are there.
have=()
for f in "$src"/Quake/vk/*.c; do
    name="$(basename "$f" .c)"
    have+=("-DQVK_HAVE_${name^^}")
done
sdl="$(pkg-config --cflags sdl2 2>/dev/null || echo -I/usr/include/SDL2)"
# shellcheck disable=SC2086 # ($sdl is several words)
"${CC:-clang}" -std=gnu17 -O2 -g1 -Wall -Wextra -Wno-missing-field-initializers -Wno-sign-compare -Wno-unused-parameter -Wno-pragma-pack -DVK_NO_PROTOTYPES \
    "${have[@]}" -I"$src/Quake" -I"$src/Quake/vk" -I"$src/Quake/vr/external" -I"$work/pack" $sdl "$src"/Quake/vk/*.c "$src/Misc/quakevr/vulkan/selftest_main.c" \
    -ldl -lm -lpthread -o vkselftest || { echo "vk_selftest: FAIL: it doesn't compile"; exit 1; }

icd="$(ls /usr/share/vulkan/icd.d/lvp_icd*.json /usr/lib/*/GL/vulkan/icd.d/lvp_icd*.json 2>/dev/null | head -1)"
[ -n "$icd" ] || { echo "vk_selftest: FAIL: no lavapipe here (lvp_icd*.json)"; exit 1; }
export VK_DRIVER_FILES="$icd" VK_ICD_FILENAMES="$icd"
[ "${VKDEBUG:-0}" = 1 ] && export VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation VK_LAYER_VALIDATE_SYNC=1 VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC=1
failed=""
for t in "$@"; do
    log="$work/$t.log"
    words=(-vkselftest "$t")
    [ "${VKDEBUG:-0}" = 1 ] && words+=(-vkdebug)
    timeout 900 ./vkselftest "${words[@]}" > "$log" 2>&1
    code=$?
    grep -E "^VK_DEVICE|VKSELFTEST|vk validation:" "$log" | tail -12 | cut -c1-240
    if [ $code -ne 0 ] || ! grep -q "^VKSELFTEST $t: PASS" "$log" || ! grep -q "llvmpipe" "$log"; then
        failed="$failed $t"
        echo "$t: exit $code, its last lines:"
        tail -5 "$log" | cut -c1-240
    fi
done
[ -z "$failed" ] && { echo "vk_selftest: PASS: $*"; exit 0; }
echo "vk_selftest: FAIL:$failed (logs: $work)"
exit 1
