#!/usr/bin/env bash
# glm_check.sh -- builds glm_check.cpp against Quake VR's GLM fork (Quake/vr/external/glm) with the engine's compiler
# and Release optimisation, runs it and compares its output with glm_check_upstream.txt (the same program built against
# upstream GLM 1.0.1). Prints "glm_check: N passed, M failed" and exits non-zero on any difference.
#
#   Misc/quakevr/glm_check/glm_check.sh [--glm <folder holding glm/>] [--out <file>] [--all-headers]
#
# --glm: build against another GLM copy (e.g. upstream, to regenerate the reference with --out); --all-headers: also
# compile every gtc/gtx header (GLM_CHECK_ALL_HEADERS). Windows: VS 2026's clang-cl (F:/VS2026, else CLANG_CL);
# elsewhere: clang++ (CXX).
set -euo pipefail
# (pwd -W: Windows paths for clang-cl, which reads /c/... as its /c option)
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && (pwd -W 2> /dev/null || pwd))"
repo="$(cd "$here/../../.." && (pwd -W 2> /dev/null || pwd))"
glm="$repo/Quake/vr/external"
out=""
extra=()
while [ $# -gt 0 ]; do
    case "$1" in
        --glm) glm="$2"; shift 2 ;;
        --out) out="$2"; shift 2 ;;
        --all-headers) extra+=(-DGLM_CHECK_ALL_HEADERS -DGLM_ENABLE_EXPERIMENTAL); shift ;;
        *) echo "glm_check: unknown option $1"; exit 2 ;;
    esac
done
tmp="${TMPDIR:-${TEMP:-/tmp}}/qvr_glm_check_$$"
mkdir -p "$tmp"
zancle="$repo/Quake/vr/external/zancle/include"
if [ -n "${WINDIR:-}" ]; then
    cl="${CLANG_CL:-F:/VS2026/VC/Tools/Llvm/x64/bin/clang-cl.exe}"
    # (dash options: Git Bash rewrites arguments that start with / as paths)
    "$cl" -nologo -O2 -fp:precise -EHs-c- -DNDEBUG -clang:-std=c++23 -I "$glm" -I "$zancle" -I "$here" \
        "${extra[@]+"${extra[@]}"}" "$here/glm_check.cpp" "-Fo$tmp/glm_check.obj" "-Fe$tmp/glm_check.exe" > "$tmp/build.log" 2>&1 \
        || { cat "$tmp/build.log"; echo "glm_check: 0 passed, 1 failed (build)"; exit 1; }
    exe="$tmp/glm_check.exe"
else
    "${CXX:-clang++}" -O2 -std=c++23 -fno-exceptions -DNDEBUG -I "$glm" -I "$zancle" -I "$here" \
        "${extra[@]+"${extra[@]}"}" "$here/glm_check.cpp" -o "$tmp/glm_check" \
        || { echo "glm_check: 0 passed, 1 failed (build)"; exit 1; }
    exe="$tmp/glm_check"
fi
"$exe" | tr -d '\r' > "$tmp/out.txt"
if [ -n "$out" ]; then
    cp "$tmp/out.txt" "$out"
    echo "glm_check: wrote $out ($(wc -l < "$out") functions)"
    exit 0
fi
ref="$here/glm_check_upstream.txt"
pass=0; fail=0
while read -r name hash; do
    want="$(grep -E "^$name " "$ref" | awk '{print $2}' || true)"
    if [ "$want" = "$hash" ]; then pass=$((pass + 1)); else fail=$((fail + 1)); echo "glm_check: DIFF $name: $hash, upstream ${want:-missing}"; fi
done < "$tmp/out.txt"
[ "$(wc -l < "$ref")" -eq "$(wc -l < "$tmp/out.txt")" ] || { fail=$((fail + 1)); echo "glm_check: function count differs from the reference"; }
echo "glm_check: $pass passed, $fail failed"
[ "$fail" -eq 0 ]
