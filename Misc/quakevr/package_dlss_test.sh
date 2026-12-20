#!/usr/bin/env bash
# package_dlss_test.sh [<checkout>] -- the package's DLSS files (Windows/package-quakevr.ps1 -DryRun; his decision
# 2026-12-01, TEMPORAL.md section 12 question 9: "Fetched by the installer, optionally"):
#  1. with a build folder holding the DLSS SDK's outputs (qvr_dlss.dll/.lib/.pdb and NVIDIA's nvngx_dlss.dll, as a
#     build machine with the SDK has): qvr_dlss.dll and licenses/nvidia-dlss.txt listed; nvngx_*.dll, qvr_dlss.lib,
#     .pdb and .exp never, and no DLL the script does not name (libcurl.dll, libmad-0.dll: left there by an older build);
#  2. -NoDlssModule: no qvr_dlss.dll, no notice;
#  3. a build folder without the module: no notice either;
#  4. the module this tree built imports nothing of NVIDIA's and carries no NGX SDK library (when it is built).
# The build folders are made-up stand-ins under scratch/ (files of a few bytes). Ends on "package_dlss_test: N passed, M failed".
ROOT="${1:-$(cd "$(dirname "$0")/../.." && pwd)}"
S="$ROOT/scratch/package_dlss_test"
mkdir -p "$S/with" "$S/without"
for f in ironwail.exe ironwail.pdb ironwail.pak SDL2.dll libmad-0.dll libcurl.dll libz.dll qvr_dlss.dll qvr_dlss.lib qvr_dlss.pdb qvr_dlss.exp nvngx_dlss.dll nvngx_dlssd.dll nvngx_dlssg.dll; do
    echo stand-in > "$S/with/$f"
done
for f in ironwail.exe ironwail.pdb ironwail.pak SDL2.dll; do
    echo stand-in > "$S/without/$f"
done
PS="$ROOT/Windows/package-quakevr.ps1"
powershell -NoProfile -ExecutionPolicy Bypass -File "$PS" -DryRun -Root "$ROOT" -Bin "$S/with" | tr -d '\r' > "$S/with.txt"
powershell -NoProfile -ExecutionPolicy Bypass -File "$PS" -DryRun -Root "$ROOT" -Bin "$S/with" -NoDlssModule | tr -d '\r' > "$S/nomodule.txt"
powershell -NoProfile -ExecutionPolicy Bypass -File "$PS" -DryRun -Root "$ROOT" -Bin "$S/without" | tr -d '\r' > "$S/without.txt"
QT_NAME=package_dlss_test
source "$(dirname "$0")/qvrtest.sh"
has() { grep -qx "$2" "$S/$1" && echo 1 || echo 0; }
lacks() { grep -qx "$2" "$S/$1" && echo 0 || echo 1; }
nonvngx() { grep -qi nvngx "$S/$1" && echo 0 || echo 1; }
check "$(has with.txt ironwail.exe)" "the list has the engine"
check "$(has with.txt qvr_dlss.dll)" "qvr_dlss.dll ships"
check "$(has with.txt licenses/nvidia-dlss.txt)" "its notice ships"
for f in nvngx_dlss.dll nvngx_dlssd.dll nvngx_dlssg.dll qvr_dlss.lib qvr_dlss.pdb qvr_dlss.exp; do
    check "$(lacks with.txt "$f")" "$f never ships"
done
check "$(nonvngx with.txt)" "no nvngx file at all"
check "$(has with.txt SDL2.dll)" "SDL2.dll ships"
for f in libmad-0.dll libcurl.dll libz.dll; do
    check "$(lacks with.txt "$f")" "$f, left in the folder by an older build, does not ship"
done
check "$(lacks nomodule.txt qvr_dlss.dll)" "-NoDlssModule: no module"
check "$(lacks nomodule.txt licenses/nvidia-dlss.txt)" "-NoDlssModule: no notice"
check "$(nonvngx nomodule.txt)" "-NoDlssModule: still no nvngx"
check "$(lacks without.txt licenses/nvidia-dlss.txt)" "no module built: no notice"
check "$(has without.txt ironwail.exe)" "no module built: the engine still listed"
# 4. the real module this tree built (every x64 build makes it): our code only, no NVIDIA import or NGX SDK object
#    (dlssgpl, TEMPORAL.md 3.3b; Misc/quakevr/dlss_module_check.py reads its PE imports)
MOD="$ROOT/build/win-release/qvr_dlss.dll"   # (the release preset: Misc/quakevr/qvr_paths.py)
if [ -f "$MOD" ]; then
    python "$ROOT/Misc/quakevr/dlss_module_check.py" "$MOD" > "$S/module.txt"
    cat "$S/module.txt"
    check "$(grep -q '^dlss_module_check: OK' "$S/module.txt" && echo 1 || echo 0)" "the built qvr_dlss.dll is only our code"
else
    echo "package_dlss_test: no Release qvr_dlss.dll built here (check 4 skipped)"
fi
verdict
exit $fail
