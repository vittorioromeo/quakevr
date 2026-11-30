#!/usr/bin/env bash
# package_dlss_test.sh [<checkout>] -- the package's DLSS files (Windows/package-quakevr.ps1 -DryRun; his decision
# 2026-12-01, TEMPORAL.md section 12 question 9: "Fetched by the installer, optionally"):
#  1. with a build folder holding the DLSS SDK's outputs (qvr_dlss.dll/.lib/.pdb and NVIDIA's nvngx_dlss.dll, as a
#     build machine with the SDK has): qvr_dlss.dll and licenses/nvidia-dlss.txt listed; nvngx_*.dll, qvr_dlss.lib,
#     .pdb and .exp never;
#  2. -NoDlssModule: no qvr_dlss.dll, no notice;
#  3. a build folder without the module: no notice either.
# The build folders are made-up stand-ins under scratch/ (files of a few bytes). Ends on "package_dlss_test: N passed, M failed".
ROOT="${1:-$(cd "$(dirname "$0")/../.." && pwd)}"
S="$ROOT/scratch/package_dlss_test"
mkdir -p "$S/with" "$S/without"
for f in ironwail.exe ironwail.pdb ironwail.pak SDL2.dll qvr_dlss.dll qvr_dlss.lib qvr_dlss.pdb qvr_dlss.exp nvngx_dlss.dll nvngx_dlssd.dll nvngx_dlssg.dll; do
    echo stand-in > "$S/with/$f"
done
for f in ironwail.exe ironwail.pdb ironwail.pak SDL2.dll; do
    echo stand-in > "$S/without/$f"
done
PS="$ROOT/Windows/package-quakevr.ps1"
powershell -NoProfile -ExecutionPolicy Bypass -File "$PS" -DryRun -Root "$ROOT" -Bin "$S/with" | tr -d '\r' > "$S/with.txt"
powershell -NoProfile -ExecutionPolicy Bypass -File "$PS" -DryRun -Root "$ROOT" -Bin "$S/with" -NoDlssModule | tr -d '\r' > "$S/nomodule.txt"
powershell -NoProfile -ExecutionPolicy Bypass -File "$PS" -DryRun -Root "$ROOT" -Bin "$S/without" | tr -d '\r' > "$S/without.txt"
pass=0
fail=0
check() { # <description> <command...>
    local what="$1"; shift
    if "$@"; then pass=$((pass + 1)); else fail=$((fail + 1)); echo "FAIL: $what"; fi
}
has() { grep -qx "$2" "$S/$1"; }
lacks() { ! grep -qx "$2" "$S/$1"; }
check "the list has the engine" has with.txt ironwail.exe
check "qvr_dlss.dll ships" has with.txt qvr_dlss.dll
check "its notice ships" has with.txt licenses/nvidia-dlss.txt
for f in nvngx_dlss.dll nvngx_dlssd.dll nvngx_dlssg.dll qvr_dlss.lib qvr_dlss.pdb qvr_dlss.exp; do
    check "$f never ships" lacks with.txt "$f"
done
check "no nvngx file at all" bash -c "! grep -qi nvngx '$S/with.txt'"
check "-NoDlssModule: no module" lacks nomodule.txt qvr_dlss.dll
check "-NoDlssModule: no notice" lacks nomodule.txt licenses/nvidia-dlss.txt
check "-NoDlssModule: still no nvngx" bash -c "! grep -qi nvngx '$S/nomodule.txt'"
check "no module built: no notice" lacks without.txt licenses/nvidia-dlss.txt
check "no module built: the engine still listed" has without.txt ironwail.exe
echo "package_dlss_test: $pass passed, $fail failed"
[ "$fail" -eq 0 ]
